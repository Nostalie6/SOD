/*
 * @Descripttion: 
 * @gap_sdk version: gap9_sdk
 * @Chip Version: GAP9
 * @version: 
 * @Author: daiyuxiang 1477127478@qq.com
 * @Date: 2022-09-23 11:00:38
 * @LastEditTime: 2023-02-20 10:03:25
 */

#ifndef __FUNCTIONAL_H__
#define __FUNCTIONAL_H__

#include <string.h>
#include <stdint.h>
#include "pmsis.h"

/******************************* time *******************************/
// extern long curTime;

void runtime_head();

/**
 * @brief print the duration time info
 * 
 */
void runtime_tail();

/******************************* data Arrange Format *******************************/
/**
 * @brief GAP8: CHW, GAP9-NE16: HWC
 */
void hwc2chw_int8(int8_t *array, int H, int W, int C);

void hwc2chw_uint8(uint8_t *array, int H, int W, int C);

int clip_int(int val, int left, int right);

#endif