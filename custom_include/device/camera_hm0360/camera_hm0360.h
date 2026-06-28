#ifndef __CAMERA_HM0360_H__
#define __CAMERA_HM0360_H__

#include <stdint.h>
#include <string.h>
#include "functional.h"
#include "sd_card.h"
#include "best.h"

extern unsigned char *pRGB;
extern volatile int cam_led_status;

extern uint8_t rx[76800];
// uint8_t *rx;
extern uint8_t index1[512];
extern uint32_t index_t;

uint32_t uint8_to_uint32(uint8_t *a);
void uint32_to_uint8(uint32_t b, uint8_t *a);

void init_camera_hm0360();

void cam_pwr_init(void);
void cam_pwr_set(int status);
void led_pwr_init(void);
void led_pwr_set(int status);

void capture_image_from_hm0360(char *RawPath, char *GrayPath);
void save_RGB(char *Path);

void demosaic_BGGR(unsigned char *Out, unsigned char *In, int Wout, int Hout);
void demosaic_RGGB(unsigned char *Out, unsigned char *In, int Wout, int Hout);

// void capture_video(int frameNum, char *savedPath);

#endif
