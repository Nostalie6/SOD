/*
 * @Descripttion: The surrounding pixels of Image is set to RGB=0.
 * @gap_sdk version: gap9_v5.1.0
 * @Chip Version: GAP9
 * @version:
 * @Author: daiyuxiang 1477127478@qq.com
 * @Date: 2023-01-06 09:35:40
 * @LastEditTime: 2023-03-22 18:41:27
 */

#ifndef __BAYER2RGB_H__
#define __BAYER2RGB_H__

#include <stdint.h>

void bayer2rgb_BGGR(uint8_t *pRGB, uint8_t *pBayer, const int width, const int height);

void bayer2rgb_GBRG(uint8_t *pRGB, uint8_t *pBayer, const int width, const int height);

void white_balance(uint8_t *pRGB, const int width, const int height);

#endif