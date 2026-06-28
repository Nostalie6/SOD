/*
 * @Descripttion: 
 * @gap_sdk version: gap9_sdk_v5.1.0
 * @Chip Version: GAP9
 * @version: 
 * @Author: daiyuxiang 1477127478@qq.com
 * @Date: 2022-08-18 10:37:12
 * @LastEditTime: 2023-07-05 15:32:12
 */

#ifndef __SUPPORT_DEVICE__
#define __SUPPORT_DEVICE__

/* PMSIS includes. */
#include "pmsis.h"

/* gaplib includes */
#include "gaplib/ImgIO.h"


/* Device include */
#include "uart_support.h"
#include "sd_card.h"
#include "camera_hm0360.h"

/* !!!!!! Public variables !!!!!! */
extern char ImageName[100];

/********************** Function Declaration **********************/

/* Init device */

void conf_open_cluster(int stack_size);

void init_device();

// void close_device();

/* ImageRGB Memory Control */

void ImageRGB_malloc(int W, int H, int C);

void ImageRGB_free(int W, int H, int C);

void get_local_image(char *ImagePath, int W, int H, int C, unsigned char *InBuffer, int Transpose2CHW);

/* Cluster Control */

void cluster_execute_task(void (*entry)(void *), void *arg, uint32_t slave_stack_size);

void free_stack(struct pi_device *cluster_dev);


#endif
