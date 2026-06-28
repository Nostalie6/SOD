#include "camera_ov5647.h"
#include "RAW_LUT.h"
#include "ImageProcessor.h"

/* PMSIS includes. */
#include "pmsis.h"
/* gaplib includes */
#include "gaplib/ImgIO.h"
/* PMSIS BSP includes. */
#include "bsp/camera.h"
#include "bsp/camera/ov5647.h"
#include "bsp/buffer.h"
#include "bsp/bsp.h"
#include "bsp/ram.h"
#include "functional.h"

/************/
pi_err_t err = PI_OK;
pi_device_t* ov5647_device;

/************/

/***************************** IMAGE FORMAT *****************************/
#ifdef  VGA
#define WIDTH   640
#define HEIGHT  480
#define CAMERA_FORMAT PI_CAMERA_VGA
#endif

/************************************************************************/
#define Channel         (3)
#define CAM_BUFFER_SIZE (WIDTH * HEIGHT * 2)    /* Raw Date Size: cameraBuffer */
/************************************************************************/

/* Local variables define:
   "pBayer" it is pointed to CameraBuffer, DON'T malloc/free it. */
unsigned char *pBayer;      /* in 8 bits */

/* Global variables define */
unsigned char *pRGB; /* in 8 bits */

/* Camera Device */
// struct pi_device camera;
#define PAD_GPIO_CAMPWR (PI_PAD_044)
#define PAD_GPIO_LEDPWR (PI_PAD_067)
uint8_t *cameraBuffer;  /* single camera buffer in 10 bits */
volatile int cam_led_status = 1;

/*********************** camera ***********************/
void cam_pwr_init(void);
void cam_pwr_set(int status);
void led_pwr_init(void);
void led_pwr_set(int status);

// void open_camera_ov5647();
void demosaic_BGGR(unsigned char *Out, unsigned char *In, int Wout, int Hout);

void init_camera_ov5647()
{
#if defined VGA || defined QVGA || defined FORMAT_320_256
    // For this test to work clock must be multiple of 20 MhZ ~ 2-3%
    pi_freq_set(PI_FREQ_DOMAIN_PERIPH, 200 * 1000 * 1000);
    // pi_freq_set(PI_FREQ_DOMAIN_PERIPH, 370 * 1000 * 1000);  // 360
    // pi_freq_set(PI_FREQ_DOMAIN_FC, 336 * 1000 * 1000);      // 370
#else // Defined full resolution
    // For this test to work clock must be multiple of 42 MhZ
    // 336 or 378 max frequnecy is 370 MhZ
    pi_freq_set(PI_FREQ_DOMAIN_PERIPH, 344 * 1000 * 1000);
    pi_freq_set(PI_FREQ_DOMAIN_FC, 336 * 1000 * 1000);
#endif

    cam_pwr_init();  
    cam_pwr_set(1);

    led_pwr_init();
    led_pwr_set(0);

    err = pi_open(PI_CAMERA_OV5647, &ov5647_device);
    if(err) 
    { 
        printf("Open failed\n");
        pmsis_exit(-1);
    }
    pi_camera_control(ov5647_device, PI_CAMERA_CMD_ON, 0);
    pi_time_wait_us(1500000);

    printf("Open succeed\n");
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

/**
 * @brief
 *
 * @param RawPath RAW Date Saving Path
 * @param GrayPath GRAY Image Saving Path
 */
void capture_image_from_ov5647(char *RawPath, char *GrayPath)
{
    /* LED */
    cam_led_status ^= 1;
    led_pwr_set(cam_led_status);   

    /* Allocate memory for cameraBuffer to store images */
    cameraBuffer = (uint8_t *)pi_l2_malloc(CAM_BUFFER_SIZE * sizeof(uint8_t));  // 640x480x2
    if (cameraBuffer == NULL)
    {
        printf("Failed to allocate Memory for camera cameraBuffer\n");
        pmsis_exit(-1);
    }

    /* 1. Capture RAW Image */
    pi_camera_control(ov5647_device, PI_CAMERA_CMD_START, 0);
    pi_camera_capture(ov5647_device, cameraBuffer, CAM_BUFFER_SIZE);
    pi_camera_control(ov5647_device, PI_CAMERA_CMD_STOP, 0);

    /********************* Convert Bayer to RGB *********************/
    // W * H * 2     -->    W * H    -->    W * H * 3
    // pBayer        -->    Bayer    -->    ImageRGB

    /* Step 1: Convert 10 bit (2 bytes) to 8 bits, discarding the 2 LSB */
    uint16_t *p16 = (uint16_t *)cameraBuffer;   
    pBayer = (uint8_t *)cameraBuffer;
    for (int i = 0; i < HEIGHT * WIDTH; i++)
    { // Put pixels on 8 bits instead of 10 to go on 1 byte encoding only
      // Shifts bits to delete the 2 LSB, on the 10 useful bits
#if ENHANCE_BRIGHTNESS
        pBayer[i] = RAW_LUT[p16[i]];
#else
        pBayer[i] = (uint8_t)(p16[i] >> 2);
#endif
    }

    /* Step 2: Demosaic, Convert Bayer to RGB, including ROI Slice */
    unsigned char *pRGB_ROI = cameraBuffer + HEIGHT * WIDTH;
    demosaic_BGGR(pRGB_ROI, pBayer, ROI_WIDTH, ROI_HEIGHT);

    /* Step 3: Resize | Memcpy */
    pRGB = cameraBuffer;
    if (Image_SIZE == ROI_SIZE)
        memcpy(pRGB, pRGB_ROI, Image_SIZE);
    else
    {
        // 320 * 240 * 3 --> 320 * 256 * 3
        // resizeImage(pRGB_ROI, ROI_WIDTH, ROI_HEIGHT, pRGB, Image_WIDTH, Image_HEIGHT, 1);
        memset(pRGB, 0, Image_SIZE * sizeof(uint8_t));
        memcpy(pRGB + Image_WIDTH * 8 * 3, pRGB_ROI, ROI_WIDTH * ROI_HEIGHT * 3 * sizeof(uint8_t));
    }

    /* Step 4: free pFree */
    unsigned char *pFree = cameraBuffer + Image_SIZE;
    int freeSize = (CAM_BUFFER_SIZE - Image_SIZE);
    pi_l2_free(pFree, freeSize);
    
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

/**********************************************************************************************/

/**
 * @brief
 *
 * @param frameNum
 * @param savedPath Video saving Path, such as: "../../../Images/VIDEO"
 */
void capture_video(int frameNum, char *savedPath)
{
    /* L3 RAM */
    pi_device_t OspiRam;
    struct pi_default_ram_conf ram_conf;
    uint32_t ext_ram_buf;

    /* Init & open ram. */
    pi_default_ram_conf_init(&ram_conf);
    pi_open_from_conf(&OspiRam, &ram_conf);
    printf("open ram\n");
    if (pi_ram_open(&OspiRam))
    {
        printf("Error ram open !\n");
        pmsis_exit(-5);
    }
    printf("ram opened\n");

    /* malloc RAM */
    int video_Size = Image_SIZE * frameNum;
    if (pi_ram_alloc(&OspiRam, (uint32_t *)&ext_ram_buf, video_Size) != 0)
    {
        printf("Failed to allocate memory in external ram (%ld bytes)\n", video_Size);
        pmsis_exit(-1);
    }

    /* Save image in ram */
    for (int i = 0; i < frameNum; i++)
    {
        uint32_t startAddress = ext_ram_buf + i * Image_SIZE;  // Starting address for saving image data.
        capture_image_from_ov5647(NULL, NULL);
        pi_ram_write(&OspiRam, startAddress, pRGB, Image_SIZE);

        pi_l2_free(pRGB, Image_SIZE);
    }

    /* Write video */
    for (int i = 0; i < frameNum; i++)
    {
        uint32_t startAddress = ext_ram_buf + i * Image_SIZE;  // Starting address for reading image data from RAM. 
        char ImagePath[80];
        sprintf(ImagePath, "%s/%ld.ppm", savedPath, i);
        WriteImageToFileL3(&OspiRam, ImagePath, Image_WIDTH, Image_HEIGHT, 3, startAddress, RGB888_IO);
    }
}