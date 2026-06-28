/*
 * @Descripttion: Used to manage the L1 & L2 memory

                L1:
                    NN malloc in Kernels.c
                    stack + slave_stack
                L2:
                    C code
                    NN constant(weights bias) load from L3
                    pi_l2_malloc by user
                    
 * @gap_sdk version: v5.1.0
 * @Chip Version: GAP9
 * @version:
 * @Author: daiyuxiang 1477127478@qq.com
 * @Date: 2022-08-10 16:03:57
 * @LastEditTime: 2022-08-25 11:06:35
 */

#ifndef __MEMORY_MANAGER_H__
#define __MEMORY_MANAGER_H__

#include <stdio.h>
#include <stdint.h>
#include "pmsis.h"
    // #include "rt/rt_api.h"

    // #define ALIGN_UP(addr, size)    (((addr) + (size)-1) & ~((size)-1))
    // #define ALIGN_DOWN(addr, size)  ((addr) & ~((size)-1))

void get_cl_L1_free_block();

void get_fc_L1_free_block();

void get_L2_free_block();

void measure_C_Code_L2_memory();

#endif