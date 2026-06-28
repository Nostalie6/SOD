#ifndef __DEVICE_CONTROLLER_H__
#define __DEVICE_CONTROLLER_H__

/********************** DYX : device parameters define **********************/
#define FROM_CAMERA         0
#define SAVE_PICTURE        1
#define VGA
#define ENHANCE_BRIGHTNESS  1
#define CAMERA_VERSION      2

#if (CAMERA_VERSION == 2)
#define Image_WIDTH         320     /* NN Input Image Width */
#define Image_HEIGHT        256     /* NN Input Image Height */
#define ROI_SCALE           1
#define Image_SIZE          (Image_WIDTH * Image_HEIGHT * 3)
/* Camera ROI Size  ( < QVGA ) */
#define ROI_WIDTH           ((Image_WIDTH * ROI_SCALE) > 320 ? 320 : (Image_WIDTH * ROI_SCALE))
#define ROI_HEIGHT          ((Image_HEIGHT * ROI_SCALE) > 240 ? 240 : (Image_HEIGHT * ROI_SCALE))
#define ROI_SIZE            (ROI_WIDTH * ROI_HEIGHT * 3)
#endif

#define USE_UART            0
#define USE_SD              0
#define GAP9_INDEX          1 /* Choose GAP9 Module Number to determine I2C Trigger PAD */

/* Public variables */
/* "ImageRGB" is the final "RGB Image", from CAMERA or File.
    NOTE: Should use "ImageRGB_malloc()" before using it. */
extern unsigned char *ImageRGB;

#endif
