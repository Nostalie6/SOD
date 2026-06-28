#ifndef __CUSTOM_INCLUDE_H__
#define __CUSTOM_INCLUDE_H__

/* common include */
#include "memory_manager.h"
#include "functional.h"
#include "ImageProcessor.h"

#include "support_device.h"
#include "device_controller.h"

/* NN include */
#include "yolo_postprocess.h"

/********************** Global variables define **********************/

#define DEBUG            1  /* print Debug Info */
#define SAVE_TO_LOCAL    1

#if DEBUG
#define PRINT_DEBUG(...) ((void)0)
#else
#define PRINT_DEBUG printf
#endif

#endif
