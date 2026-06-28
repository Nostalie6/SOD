// ############################################################################# 
// Device tree content
// Generation time : 19/12/2025 06:30:19 
//
// THIS IS A GENERATED FILE, DO NOT EDIT !
//
// This file is the static output of the device tree. It aims to define all 
// available features from the board you are using. It is generated from the 
// device tree generator python script : dtGenerator.py.
// #############################################################################

#pragma once

#include "pmsis_types.h"
#include "pmsis/pmsis_types.h"
#include "pmsis/errno.h"

// BSP includes ****************************************************************

#include "bsp/boards/bsp_gap9mod_v1_0_b.h"
#include "bsp/boards/bsp_gap9evk_v2_0.h"

// hm0360 **********************************************************************

#include "bsp/camera/hm0360.h"

#define DT_HM0360_BSP_CONF  (void*)&bsp_hm0360_conf
#define DT_HM0360_BSP_CLOSE &bsp_hm0360_close
#define DT_HM0360_BSP_OPEN  &bsp_hm0360_open
#define DT_HM0360_FORMAT    CONFIG_DRIVER_HM0360_FORMAT
#define DT_HM0360_I3C_ITF   ( 0 )
#define DT_HM0360_I2C_ITF   ( 3 )
#define DT_HM0360_CPI_ITF   ( 0 )
#define DT_HM0360_CSI2_ITF  ( 0 )

extern pi_device_t hm0360_dev;

#define PI_CAMERA_HM0360_ID 0xe680e061

// fxl6408 *********************************************************************

#include "bsp/gpio/fxl6408.h"

#define DT_FXL6408_EVK_LED3         DT_FXL6408_EVK_GPIOA_3V3CAM
#define DT_FXL6408_EVK_GPIOD_3V3CAM ( 7 )
#define DT_FXL6408_EVK_GPIOC_3V3CAM ( 6 )
#define DT_FXL6408_EVK_GPIOB_3V3CAM ( 5 )
#define DT_FXL6408_EVK_GPIOA_3V3CAM ( 4 )
#define DT_FXL6408_EVK_CAM_IO3_3V3  ( 3 )
#define DT_FXL6408_EVK_CAM_IO2_3V3  ( 2 )
#define DT_FXL6408_EVK_CAM_IO1_3V3  ( 1 )
#define DT_FXL6408_EVK_CAM_IO0_3V3  ( 0 )

#define DT_FXL6408_EVK_BSP_CONF      (void*) &fxl6408_gap9evk_v2_0_bsp_conf
#define DT_FXL6408_EVK_BSP_CLOSE     &bsp_gap9evk_v2_0_fxl6408_close
#define DT_FXL6408_EVK_BSP_OPEN      &bsp_gap9evk_v2_0_fxl6408_open
#define DT_FXL6408_EVK_INTERRUPT_PIN FXL6408_INT_UNUSED
#define DT_FXL6408_EVK_ADDR_INPUT    ( 1 )
#define DT_FXL6408_EVK_I2C_ITF       ( 3 )

extern pi_device_t fxl6408_evk_dev;

#define PI_GPIO_FXL6408_EVK_ID 0xeafa5a65

// powersupplygpio *************************************************************

#include "bsp/powersupply/powersupplygpio.h"

#define DT_CAM3V3_PAD_ID ( 0 )

extern pi_device_t cam3v3_dev;

#define PI_POWERSUPPLY_CAM3V3_ID 0x8cf2f20c

// powersupplygpio *************************************************************

#include "bsp/powersupply/powersupplygpio.h"

#define DT_PERIPH3V3_PAD_ID ( 35 )

extern pi_device_t periph3v3_dev;

#define PI_POWERSUPPLY_PERIPH3V3_ID 0xb16a4f45

// aps256xxn *******************************************************************

#include "bsp/ram/aps256xxn.h"

#define DT_APS256XXN_RAM_AES_CONF_QK_EN   ( 0 )
#define DT_APS256XXN_RAM_AES_CONF_ENABLED ( 0 )
#define DT_APS256XXN_MBA                  ( 33554432 )
#define DT_APS256XXN_RESERVE_ADDR_0       ( 1 )
#define DT_APS256XXN_XIP_EN               ( 0 )
#define DT_APS256XXN_BAUDRATE             ( 200000000 )
#define DT_APS256XXN_RAM_SIZE             ( 33554432 )
#define DT_APS256XXN_RAM_START            ( 0 )
#define DT_APS256XXN_SPI_CS               ( 1 )
#define DT_APS256XXN_SPI_ITF              ( 0 )

extern pi_device_t aps256xxn_dev;

#define PI_RAM_APS256XXN_ID 0xf4815cce

// mx25u51245g *****************************************************************

#include "bsp/flash/mx25u51245g.h"

#define DT_MX25U51245G_BAUDRATE    ( 200000000 )
#define DT_MX25U51245G_XIP_EN      ( 0 )
#define DT_MX25U51245G_SECTOR_SIZE ( 4096 )
#define DT_MX25U51245G_SIZE        ( 67108864 )
#define DT_MX25U51245G_SPI_CS      ( 0 )
#define DT_MX25U51245G_SPI_ITF     ( 0 )

extern pi_device_t mx25u51245g_dev;

#define PI_FLASH_MX25U51245G_ID 0x0853f9fe

// mram ************************************************************************

#include "bsp/flash/mram.h"

#define DT_MRAM_ITF      ( 0 )
#define DT_MRAM_BAUDRATE ( 34000000 )
#define DT_MRAM_XIP_EN   ( 0 )

extern pi_device_t mram_dev;

#define PI_FLASH_MRAM_ID 0x7abf5849

// Devices pointers ************************************************************

#define DEVICE_PTR_CAMERA_HM0360 &hm0360_dev
#define DEVICE_PTR_GPIO_FXL6408_EVK &fxl6408_evk_dev
#define DEVICE_PTR_POWERSUPPLY_CAM3V3 &cam3v3_dev
#define DEVICE_PTR_POWERSUPPLY_PERIPH3V3 &periph3v3_dev
#define DEVICE_PTR_RAM_APS256XXN &aps256xxn_dev
#define DEVICE_PTR_FLASH_MX25U51245G &mx25u51245g_dev
#define DEVICE_PTR_FLASH_MRAM &mram_dev

#define DEVICE_PTR_RAM_DEFAULT DEVICE_PTR_RAM_APS256XXN
#define DEVICE_PTR_FLASH_DEFAULT DEVICE_PTR_FLASH_MX25U51245G

// Devices enum ****************************************************************

typedef enum {
	PI_CAMERA_HM0360         = PI_CAMERA_HM0360_ID,
	PI_GPIO_FXL6408_EVK      = PI_GPIO_FXL6408_EVK_ID,
	PI_POWERSUPPLY_CAM3V3    = PI_POWERSUPPLY_CAM3V3_ID,
	PI_POWERSUPPLY_PERIPH3V3 = PI_POWERSUPPLY_PERIPH3V3_ID,
	PI_RAM_APS256XXN         = PI_RAM_APS256XXN_ID,
	PI_RAM_DEFAULT,
	PI_FLASH_MX25U51245G     = PI_FLASH_MX25U51245G_ID,
	PI_FLASH_DEFAULT,
	PI_FLASH_MRAM            = PI_FLASH_MRAM_ID,
} pi_device_e;


// Devices FPV2 register *******************************************************

#if defined(CONFIG_DRIVER_FLASH_PARTITION_V2)
pi_err_t pi_register_fpv2_flashs(void);

#endif
// Devices API *****************************************************************

pi_err_t pi_open(pi_device_e device_enum, pi_device_t** device_ptr);

pi_err_t pi_close(pi_device_e device_enum);

// Padfun registers ************************************************************

#define PADFUN0_INIT ( 0x54000001 )
#define PADFUN1_INIT ( 0x55555555 )
#define PADFUN2_INIT ( 0xa5555555 )
#define PADFUN3_INIT ( 0x55555555 )
#define PADFUN4_INIT ( 0x55555555 )
#define PADFUN5_INIT ( 0x55555555 )

// Reprog registers ************************************************************

#define REPROG0_INIT ( 0x040C2040 )
#define REPROG1_INIT ( 0x0C289206 )
#define REPROG2_INIT ( 0x144D240E )
#define REPROG3_INIT ( 0x2179B616 )

// Pads define *****************************************************************

#define PAD_HM0360_I3C_SCL   ( PI_PAD_047 )
#define PAD_HM0360_I3C_SDA   ( PI_PAD_046 )
#define PAD_FXL6408_EVK_3V3  ( PI_PAD_000 )
#define PAD_FXL6408_EVK_SCL  ( PI_PAD_047 )
#define PAD_FXL6408_EVK_SDA  ( PI_PAD_046 )
#define PAD_APS256XXN_RWDS   ( PI_PAD_012 )
#define PAD_APS256XXN_CSN1   ( PI_PAD_011 )
#define PAD_APS256XXN_SN0    ( PI_PAD_010 )
#define PAD_APS256XXN_DQ7    ( PI_PAD_009 )
#define PAD_APS256XXN_DQ6    ( PI_PAD_008 )
#define PAD_APS256XXN_DQ5    ( PI_PAD_007 )
#define PAD_APS256XXN_DQ4    ( PI_PAD_006 )
#define PAD_APS256XXN_DQ3    ( PI_PAD_005 )
#define PAD_APS256XXN_DQ2    ( PI_PAD_004 )
#define PAD_APS256XXN_DQ1    ( PI_PAD_003 )
#define PAD_APS256XXN_DQ0    ( PI_PAD_002 )
#define PAD_APS256XXN_CK     ( PI_PAD_001 )
#define PAD_MX25U51245G_RWDS ( PI_PAD_012 )
#define PAD_MX25U51245G_CSN1 ( PI_PAD_011 )
#define PAD_MX25U51245G_SN0  ( PI_PAD_010 )
#define PAD_MX25U51245G_DQ7  ( PI_PAD_009 )
#define PAD_MX25U51245G_DQ6  ( PI_PAD_008 )
#define PAD_MX25U51245G_DQ5  ( PI_PAD_007 )
#define PAD_MX25U51245G_DQ4  ( PI_PAD_006 )
#define PAD_MX25U51245G_DQ3  ( PI_PAD_005 )
#define PAD_MX25U51245G_DQ2  ( PI_PAD_004 )
#define PAD_MX25U51245G_DQ1  ( PI_PAD_003 )
#define PAD_MX25U51245G_DQ0  ( PI_PAD_002 )
#define PAD_MX25U51245G_CK   ( PI_PAD_001 )

