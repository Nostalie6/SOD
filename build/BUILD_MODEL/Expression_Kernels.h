#ifndef BEST_BASIC_KERNELS_H
#define BEST_BASIC_KERNELS_H
#include "at_api.h"
#include "DspLib.h"
#include "at_api.h"

typedef struct {
    unsigned int I0;
    unsigned int I1;
    signed char *__restrict__  expr_0_in_0;
    unsigned char *__restrict__  expr_0_in_1;
    unsigned char *__restrict__  expr_0_out_0;
} s166_kernel_args_t;

typedef struct {
    unsigned int I0;
    unsigned int I1;
    signed char *__restrict__  expr_1_in_0;
    unsigned char *__restrict__  expr_1_in_1;
    unsigned char *__restrict__  expr_1_out_0;
} s174_kernel_args_t;

typedef struct {
    unsigned int I0;
    unsigned int I1;
    signed char *__restrict__  expr_2_in_0;
    unsigned char *__restrict__  expr_2_in_1;
    unsigned char *__restrict__  expr_2_out_0;
} s182_kernel_args_t;


void s166_kernel(s166_kernel_args_t *Args);

void s174_kernel(s174_kernel_args_t *Args);

void s182_kernel(s182_kernel_args_t *Args);


#endif // BEST_BASIC_KERNELS_H