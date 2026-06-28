#include "support_device.h"

/* PMSIS includes. */
#include "pmsis.h"

#include <string.h>


/* Global variables define */
struct pi_device cluster_dev;

/* Public variables */
unsigned char *ImageRGB = NULL;
int ImageRGB_W = 0;
int ImageRGB_H = 0;

char ImageName[100];



void conf_open_cluster(int stack_size)
{
    /* Frequency Settings: defined in the Makefile */
    int cur_fc_freq = pi_freq_set(PI_FREQ_DOMAIN_FC, FREQ_FC*1000*1000);
    int cur_cl_freq = pi_freq_set(PI_FREQ_DOMAIN_CL, FREQ_CL*1000*1000);
    int cur_pe_freq = pi_freq_set(PI_FREQ_DOMAIN_PERIPH, FREQ_PE*1000*1000);
    if (cur_fc_freq == -1 || cur_cl_freq == -1 || cur_pe_freq == -1)
    {
        printf("Error changing frequency !\nTest failed...\n");
        pmsis_exit(-4);
    }
	printf("FC Frequency = %d Hz CL Frequency = %d Hz PERIPH Frequency = %d Hz\n", 
            pi_freq_get(PI_FREQ_DOMAIN_FC), pi_freq_get(PI_FREQ_DOMAIN_CL), pi_freq_get(PI_FREQ_DOMAIN_PERIPH));

	#ifdef VOLTAGE
	pi_pmu_voltage_set(PI_PMU_VOLTAGE_DOMAIN_CHIP, VOLTAGE);
	pi_pmu_voltage_set(PI_PMU_VOLTAGE_DOMAIN_CHIP, VOLTAGE);
	#endif
	printf("Voltage: %dmV\n", pi_pmu_voltage_get(PI_PMU_VOLTAGE_DOMAIN_CHIP));
    
    /* Configure And open cluster. */
    struct pi_cluster_conf cl_conf;
    pi_cluster_conf_init(&cl_conf);
    cl_conf.cc_stack_size = STACK_SIZE;

    cl_conf.id = 0; /* Set cluster ID. */
                    // Enable the special icache for the master core
    cl_conf.icache_conf = PI_CLUSTER_MASTER_CORE_ICACHE_ENABLE |
                    // Enable the prefetch for all the cores, it's a 9bits mask (from bit 2 to bit 10), each bit correspond to 1 core
                    PI_CLUSTER_ICACHE_PREFETCH_ENABLE |
                    // Enable the icache for all the cores
                    PI_CLUSTER_ICACHE_ENABLE;

    pi_open_from_conf(&cluster_dev, (void *) &cl_conf);
    if (pi_cluster_open(&cluster_dev))
    {
        printf("Cluster open failed !\n");
        pmsis_exit(-4);
    }
}

void init_device()
{
#if FROM_CAMERA
    init_camera_hm0360();
#endif

#if USE_SD
    spi_init();
#endif

#if USE_UART
    open_uart();
#endif
}

/********************** close_device **********************/
// void close_device()
// {
//     pi_cluster_close(&cluster_dev);

// #if USE_I2C
//     i2c_close();
// #endif

//     /* close camera & free memory for cam_buffers */
// #if FROM_CAMERA
//     // pi_camera_close(&camera);
// #endif
// }

/********************** ImageRGB functions **********************/

/* Allocate memory for ImageRGB */
void ImageRGB_malloc(int W, int H, int C)
{
    ImageRGB = (uint8_t *)pi_l2_malloc(W * H * C);
    ImageRGB_W = W;
    ImageRGB_H = H;
    if (ImageRGB == NULL)
    {
        printf("Failed to allocate Memory for ImageRGB\n");
        pmsis_exit(-1);
    }
}

void ImageRGB_free(int W, int H, int C)
{
    pi_l2_free(ImageRGB, W * H * C);
    ImageRGB = NULL;
}

/**
 * @brief Get the local Image File
 *
 * @param Transpose2CHW : 0 for default layout HWC(NE16), 1 for layout CHW(SW)
 */
void get_local_image(char *ImagePath, int W, int H, int C, unsigned char *InBuffer, int Transpose2CHW)
{
    int bufferSize = W * H * C * sizeof(unsigned char);
    /* read Image from File */
    if (ReadImageFromFile(ImagePath, W, H, C, InBuffer, bufferSize, IMGIO_OUTPUT_CHAR, Transpose2CHW))
    {
        printf("Failed to load image %s or dimension mismatch Expects [%dx%dx%d]\n", ImagePath, W, H, C);
        pmsis_exit(-6);
    }
}

/********************** Resize image functions **********************/

/**
 * @brief Execute the task by clusters
 *
 * @param entry task.entry
 * @param arg   entry(arg)
 * @param slave_stack_size task.slave_stack_size
 */
void cluster_execute_task(void (*entry)(void *), void *arg, uint32_t slave_stack_size)
{
    struct pi_cluster_task task;
    pi_cluster_task(&task, (void (*)(void *))entry, arg);
    pi_cluster_task_stacks(&task, NULL, slave_stack_size);
    pi_cluster_send_task_to_cl(&cluster_dev, &task);

    free_stack(&cluster_dev);
}

void empty_slave_stack()
{
    // do nothing 
}

/**
 * @brief free the stack & slave stack allocated by task
 *
 * @param cluster_dev
 */
void free_stack(struct pi_device *cluster_dev)
{
    struct pi_cluster_task task = {0};
    pi_cluster_task(&task, (void (*)(void *))empty_slave_stack, NULL);
    pi_cluster_task_stacks(&task, NULL, 1);
    pi_cluster_send_task_to_cl(cluster_dev, &task);
}