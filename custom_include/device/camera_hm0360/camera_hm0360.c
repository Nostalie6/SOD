#include "camera_hm0360.h"
#include "bayer2rgb.h"
#include "RAW_LUT.h"
#include "ImageProcessor.h"

#include "device_controller.h"

/* PMSIS includes. */
#include "pmsis.h"
/* gaplib includes */
#include "gaplib/ImgIO.h"
/* PMSIS BSP includes. */
#include "bsp/camera.h"
#include "bsp/camera/hm0360.h"
#include "bsp/buffer.h"
#include "bsp/bsp.h"
#include "bsp/ram.h"


/***************************** IMAGE FORMAT *****************************/
#ifdef  VGA
#define WIDTH   CONFIG_DRIVER_HM0360_FORMAT_WIDTH
#define HEIGHT  CONFIG_DRIVER_HM0360_FORMAT_HEIGHT
#endif
/************************************************************************/

/* Local variables define:
   "pBayer" it is pointed to CameraBuffer, DON'T malloc/free it. */
unsigned char *pBayer;  /* in 8 bits */

/* Global variables define */
unsigned char *pRGB;    /* in 8 bits */

/* Camera Device */
pi_device_t* hm0360_device;
#define PAD_GPIO_CAMPWR (PI_PAD_049)
#define PAD_GPIO_LEDPWR (PI_PAD_053)
uint8_t *cameraBuffer;  /* single camera buffer in 8 bits */
#define Channel         (3)
#define CAM_BUFFER_SIZE (WIDTH * HEIGHT * 1)    /* Raw Date Size: cameraBuffer */
#define IMAGE_SIZE      (WIDTH * HEIGHT * 3)    /* RGB Date Size: ImageRGB */
volatile int cam_led_status = 1;

uint8_t rx[76800];
// uint8_t *rx;
uint8_t index1[512] = {0};
uint32_t index_t = 0;


uint32_t uint8_to_uint32(uint8_t *a) 
{
    uint32_t b = 0;

    b |= ((uint32_t)a[0] << 24);
    b |= ((uint32_t)a[1] << 16);
    b |= ((uint32_t)a[2] << 8);
    b |= (uint32_t)a[3];

    return b;
}

void uint32_to_uint8(uint32_t b, uint8_t *a) 
{
    a[0] = (b >> 24) & 0xFF;  
    a[1] = (b >> 16) & 0xFF;  
    a[2] = (b >> 8) & 0xFF;   
    a[3] = b & 0xFF;          
}

void wait_csi2_valid_status()
{
    volatile uint32_t* MSB1_p = (uint32_t*)0x1a10D184,*MSB_p=(uint32_t*)0x1a10D188,*LSB_p =(uint32_t*)0x1a10D18C;
    volatile int MSB1, MSB, LSB;
    do {
        MSB1 = *(MSB1_p); MSB = *(MSB_p); LSB = *(LSB_p);
        //printf ("MSB1 = %x, MSB = %x, LSB = %x\n", MSB1, MSB, LSB);
        if (MSB1 == 0 && MSB == 4 && LSB == 0)
            break;
        //Debug interface settings
        else{
            PI_LOG_TRC("HM0360 Test","MSB1 = %x, MSB = %x, LSB = %x\n", MSB1, MSB, LSB);
            PI_LOG_TRC("HM0360 Test","Error CSI2 interface or camera wrong settings wrong! retrying...\n");
        }
    } while(1);

}

void init_camera_hm0360()
{
    pi_time_wait_us(2000000);   // 2s

    // pi_freq_set(PI_FREQ_DOMAIN_PERIPH, 225*1000*1000);
    // pi_freq_set(PI_FREQ_DOMAIN_FC,     370*1000*1000);

    led_pwr_init();
    led_pwr_set(0);

    /* open camera */
    if (pi_open(PI_CAMERA_HM0360, &hm0360_device))
    {
        printf("Failed to open camera\n");
        pmsis_exit(-1);
    }
    printf("Camera init done\n");

    pi_camera_control(hm0360_device, PI_CAMERA_CMD_ON, 0);
    // pi_time_wait_us(1500000);

    pi_time_wait_us(1500000);   // 1.5s
}

/*----------------------------*/
void cam_pwr_init(void)
{
    /* set pad to gpio mode */
    /* This will open the gpio automatically */
    pi_pad_function_set(PAD_GPIO_CAMPWR, PI_PAD_FUNC1);

    /* configure gpio output */
    pi_gpio_flags_e flags = PI_GPIO_OUTPUT;
    pi_gpio_pin_configure(PAD_GPIO_CAMPWR, flags);
}

void led_pwr_init(void)
{
    /* set pad to gpio mode */
    /* This will open the gpio automatically */
    pi_pad_function_set(PAD_GPIO_LEDPWR, PI_PAD_FUNC1);

    /* configure gpio output */
    pi_gpio_flags_e flags = PI_GPIO_OUTPUT;
    pi_gpio_pin_configure(PAD_GPIO_LEDPWR, flags);
}

void cam_pwr_set(int status)
{
    pi_gpio_pin_write(PAD_GPIO_CAMPWR, status);
}

void led_pwr_set(int status)
{
    pi_gpio_pin_write(PAD_GPIO_LEDPWR, status);
}
/*----------------------------*/


/********************** Capture Image From Camera  **********************/
extern void cluster_execute_task(void (*entry)(void *), void *arg, uint32_t slave_stack_size);
extern void ImageRGB_malloc(int W, int H, int C);
extern void ImageRGB_free(int W, int H, int C);
extern int ImageRGB_W;
extern int ImageRGB_H;

void cluster_bayer2rgb_BGGR()
{
    bayer2rgb_BGGR(ImageRGB, pBayer, WIDTH, HEIGHT);
}

void cluster_bayer2rgb_GBRG()
{
    bayer2rgb_GBRG(ImageRGB, pBayer, WIDTH, HEIGHT);
}

void rgb_to_bayer_bggr(uint8_t *rgb, uint8_t *bayer, int width, int height) 
{
    for (int y = 0; y < height; y++) 
    {
        for (int x = 0; x < width; x++) 
        {
            int rgb_index = (y * width + x) * 3;
            int bayer_index = y * width + x;

            if ((y % 2 == 0) && (x % 2 == 0)) 
            {
                // Blue pixel (even row, even column)
                bayer[bayer_index] = rgb[rgb_index + 2];  // B channel
            } 
            else if ((y % 2 == 0) && (x % 2 == 1)) 
            {
                // Green pixel (even row, odd column)
                bayer[bayer_index] = rgb[rgb_index + 1];  // G channel
            } 
            else if ((y % 2 == 1) && (x % 2 == 0)) 
            {
                // Green pixel (odd row, even column)
                bayer[bayer_index] = rgb[rgb_index + 1];  // G channel
            } 
            else 
            {
                // Red pixel (odd row, odd column)
                bayer[bayer_index] = rgb[rgb_index];  // R channel
            }
        }
    }
}

/**
 * @brief
 *
 * @param RawPath RAW Date Saving Path
 * @param GrayPath GRAY Image Saving Path
 */
void capture_image_from_hm0360(char *RawPath, char *GrayPath)
{
    /* LED */
    cam_led_status ^= 1;
    led_pwr_set(cam_led_status);
    
    /* Allocate memory for cameraBuffer to store images */
    cameraBuffer = (uint8_t *)pi_l2_malloc(CAM_BUFFER_SIZE * sizeof(uint8_t));
    if (cameraBuffer == NULL)
    {
        printf("Failed to allocate Memory for camera cameraBuffer\n");
        pmsis_exit(-1);
    }
   
    /* Capture RAW Image */
    pi_camera_control(hm0360_device, PI_CAMERA_CMD_START, 0);
    pi_camera_capture(hm0360_device, cameraBuffer, CAM_BUFFER_SIZE);
    pi_camera_control(hm0360_device, PI_CAMERA_CMD_STOP, 0);

    /********************* Convert Bayer to RGB *********************/
    // W * H    -->    W * H * 3
    // Bayer    -->    ImageRGB

    pBayer = (uint8_t *)cameraBuffer;

    /* Step 1: Demosaic, Convert Bayer to RGB, including ROI Slice */
    unsigned char *pRGB_ROI = cameraBuffer; 
    demosaic_RGGB(pRGB_ROI, pBayer, ROI_WIDTH, ROI_HEIGHT);

    /*** 存图 ***/
    #if USE_SD
    if (idx > 0)
    {
        rgb_to_bayer_bggr(pRGB_ROI, rx, 320, 240);
        // WriteImageToFile("../rx.ppm", 320, 240, 1, rx, GRAY_SCALE_IO);

        SD_Test_RIdx(index1, 1);   // 读存图序号
        index_t = uint8_to_uint32(index1);
        // printf("index_t=%d\n", index_t);

        SD_Test_WImg(rx, (512*2 + (320*240*1) * index_t) / 512);    // test write

        index_t++;
        uint32_to_uint8(index_t, index1);  
        SD_Test_WIdx(index1, 1);    // 更新存图序号

        printf("SD card write successful!\n");
    }
    #endif
    /************/

    /* Step 2: Resize | Memcpy */
    pRGB = cameraBuffer;
    if (Image_SIZE == ROI_SIZE)
    {
        memcpy(pRGB, pRGB_ROI, Image_SIZE);
    }
    else
    {
        // resizeImage(pRGB_ROI, ROI_WIDTH, ROI_HEIGHT, pRGB, Image_WIDTH, Image_HEIGHT, 1);
        for (int i = ROI_SIZE - 1; i >= 0; --i) 
        {
            int src_index = i;
            int dest_index = i + ROI_WIDTH * 8 * 3;

            if (dest_index < CAM_BUFFER_SIZE) 
            {
                cameraBuffer[dest_index] = cameraBuffer[src_index];
                cameraBuffer[src_index] = 0; 
            }
        }
        memset(pRGB + ROI_WIDTH * (ROI_HEIGHT + 8) * 3, 0, ROI_WIDTH * 8 * 3);
    }

    /* Step 3: free pFree */
    unsigned char *pFree = cameraBuffer + Image_SIZE;
    int freeSize = (CAM_BUFFER_SIZE - Image_SIZE);
    pi_l2_free(pFree, freeSize);

    /* Step 4: Add the white balance algorithm */
    white_balance(pRGB, Image_WIDTH, Image_HEIGHT);
    
    /* Save Image */
    if (RawPath)
    {
        printf("\nSaving RAW Data to %s\n", RawPath);
        WriteImageToFile(RawPath, WIDTH, HEIGHT, 1, pBayer, BYPASS_IO);
    }

    if (GrayPath)
    {
        printf("\nSaving GRAY Data to %s\n", GrayPath);
        WriteImageToFile(GrayPath, WIDTH, HEIGHT, 1, pBayer, GRAY_SCALE_IO);
    }
}

void save_RGB(char *Path)
{
    printf("\nSaving RGB Image to %s\n", Path);
    WriteImageToFile(Path, Image_WIDTH, Image_HEIGHT, 3, pRGB, RGB888_IO);
    pi_l2_free(pRGB, Image_SIZE);
}

void demosaic_BGGR(unsigned char *Out, unsigned char *In, int Wout, int Hout)
{
    int Win = 640, Hin = 480;
    int x_offset = (320 - Wout) >> 1;
    int y_offset = (240 - Hout) >> 1;

    /* position：[j, i] */
    for (int j = 0; j < Hout; j++)
    {
        for (int i = 0; i < Wout; i++)
        {
            int nj = j + y_offset;
            int ni = i + x_offset;
            // R
            Out[(j * Wout + i) * 3] = In[nj* 2 * Win + ni * 2 + Win + 1];
            // G
            Out[(j * Wout + i) * 3 + 1] = (In[nj * 2 * Win + ni * 2 + 1] >> 1) + (In[nj * 2 * Win + ni * 2 + Win] >> 1);
            // B
            Out[(j * Wout + i) * 3 + 2] = In[nj * 2 * Win + ni * 2];
        }
    }
}

void demosaic_RGGB(unsigned char *Out, unsigned char *In, int Wout, int Hout)
{
    int Win = 640, Hin = 480;
    int x_offset = (320 - Wout) >> 1;
    int y_offset = (240 - Hout) >> 1;

    /* position：[j, i] */
    for (int j = 0; j < Hout; j++)
    {
        for (int i = 0; i < Wout; i++)
        {
            int nj = j + y_offset;
            int ni = i + x_offset;

            Out[(j * Wout + i) * 3 + 2] = In[nj* 2 * Win + ni * 2 + Win + 1];
            // G
            Out[(j * Wout + i) * 3 + 1] = (In[nj * 2 * Win + ni * 2 + 1] >> 1) + (In[nj * 2 * Win + ni * 2 + Win] >> 1);
            // B
            Out[(j * Wout + i) * 3 + 0] = In[nj * 2 * Win + ni * 2];
        }
    }
}

/**********************************************************************************************/

// /**
//  * @brief
//  *
//  * @param frameNum
//  * @param savedPath Video saving Path, such as: "../../../Images/VIDEO"
//  */
// void capture_video(int frameNum, char *savedPath)
// {
//     /* L3 RAM */
//     pi_device_t OspiRam;
//     struct pi_default_ram_conf ram_conf;
//     uint32_t ext_ram_buf;

//     /* Init & open ram. */
//     pi_default_ram_conf_init(&ram_conf);
//     pi_open_from_conf(&OspiRam, &ram_conf);
//     printf("open ram\n");
//     if (pi_ram_open(&OspiRam))
//     {
//         printf("Error ram open !\n");
//         pmsis_exit(-5);
//     }
//     printf("ram opened\n");

//     /* malloc RAM */
//     int video_Size = Image_SIZE * frameNum;
//     if (pi_ram_alloc(&OspiRam, (uint32_t *)&ext_ram_buf, video_Size) != 0)
//     {
//         printf("Failed to allocate memory in external ram (%ld bytes)\n", video_Size);
//         pmsis_exit(-1);
//     }

//     /* Save image in ram */
//     for (int i = 0; i < frameNum; i++)
//     {
//         uint32_t startAddress = ext_ram_buf + i * Image_SIZE; /* Starting address for saving image data */

//         capture_image_from_hm0360(NULL, NULL);

//         pi_ram_write(&OspiRam, startAddress, pRGB, Image_SIZE);

//         pi_l2_free(pRGB, Image_SIZE);
//     }

//     /* Write video */
//     for (int i = 0; i < frameNum; i++)
//     {
//         uint32_t startAddress = ext_ram_buf + i * Image_SIZE; /* Starting address for reading image data from RAM */

//         char ImagePath[80];
//         sprintf(ImagePath, "%s/%ld.ppm", savedPath, i);
//         WriteImageToFileL3(&OspiRam, ImagePath, Image_WIDTH, Image_HEIGHT, 3, startAddress, RGB888_IO);
//     }
// }