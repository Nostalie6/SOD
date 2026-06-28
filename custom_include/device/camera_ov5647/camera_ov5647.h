#ifndef __CAMERA_OV5647_H__
#define __CAMERA_OV5647_H__

#include <stdint.h>
#include <string.h>

#include "device_controller.h"

extern unsigned char *pRGB;
extern volatile int cam_led_status;

// void cam_pwr_init(void);
void led_pwr_init(void);
// void cam_pwr_set(int status);
void led_pwr_set(int status);
// void open_camera_ov5647();
// void demosaic_BGGR(unsigned char *Out, unsigned char *In, int Wout, int Hout);


void init_camera_ov5647();

void capture_image_from_ov5647(char *RawPath, char *GrayPath);

void save_RGB(char *Path);

void capture_video(int frameNum, char *savedPath);

#endif
