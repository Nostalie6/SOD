#ifndef __IMAGE_PROCESSOR_H__
#define __IMAGE_PROCESSOR_H__
#include "pmsis.h"

extern unsigned char *cropImg, *ResizeImg;

/***********************************************************************************************************************/
void cropImg_malloc(int W, int H, int C);
void cropImg_free();
void ResizeImg_malloc(int W, int H, int C);
void ResizeImg_free();

/***********************************************************************************************************************/
typedef struct cropImage_config
{
    unsigned char *Image;   /* original image */
    int W;                  /* W of Image */
    unsigned char *cropImg; /* cropImage */
    int x;                  /* left-top coordinate 'x' for croping picture in Image */
    int y;                  /* left-top coordinate 'y' for croping picture in Image */
    int crop_w;             /* crop size 'w' */
    int crop_h;             /* crop size 'h' */
} cropImage_config;

void cropImage(unsigned char *src, int Win, unsigned char *dest, int left_x, int left_y, int crop_w, int crop_h, int isRGB);

/***********************************************************************************************************************/
typedef struct resizeImage_config
{
    unsigned char *src;
    int Win;
    int Hin;
    unsigned char *dst;
    int Wout;
    int Hout;
} resizeImage_config;

void resizeImage(unsigned char *src, int Win, int Hin, unsigned char *dest, int Wout, int Hout, int isRGB);

#endif