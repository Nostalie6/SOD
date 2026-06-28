#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wextra"
#pragma GCC diagnostic ignored "-Wpointer-sign"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include "Expression_Kernels.h"

static int CoreCountDynamic = 1;
static int ActiveCore = gap_ncore();

static inline unsigned int __attribute__((always_inline)) ChunkSize(unsigned int X)

{
	unsigned int NCore;
	unsigned int Log2Core;
	unsigned int Chunk;

	if (CoreCountDynamic) NCore = ActiveCore; else NCore = gap_ncore();
	Log2Core = gap_fl1(NCore);
	Chunk = (X>>Log2Core) + ((X&(NCore-1))!=0);
	return Chunk;
}

#ifndef AT_NORM
#define AT_NORM(x, n)   gap_roundnorm_reg((x), (n))
#endif
#define ATLShift(x, n)  ((x) << (n))

// Output iteration space reduced to 0 internal and 2 external iteration spaces
void s166_kernel(s166_kernel_args_t * __restrict__ Args) {
    unsigned int I0 = Args->I0;
    unsigned int I1 = Args->I1;
    signed char *__restrict__  expr_0_in_0 = Args->expr_0_in_0; // (1, 1, 1, 64)   int8 4.281 Q7
    unsigned char *__restrict__  expr_0_in_1 = Args->expr_0_in_1; // (1, 32, 40, 64) (uint8-39) 27.269 Q8
    unsigned char *__restrict__  expr_0_out_0 = Args->expr_0_out_0; // (1, 32, 40, 64) (uint8-55) 25.091 Q8
    unsigned int CoreId = gap_coreid();
    unsigned int Chunk = ChunkSize(I0);
    unsigned int First = Chunk*CoreId;
    unsigned int Last = gap_min(First+Chunk, I0);
    // Max shape: (1, 32, 40, 64) var shapes:
    // expr_0_out_0: (1, 32, 40, 64) expr_0_in_0: (1, 1, 1, 64) expr_0_in_1:
    // (1, 32, 40, 64)
    // Iteration reduced to spaces ((1, 2), (3,))
    // Fixed spaces ()
    // Parameteric spaces ((1, 2), (3,))
    // Paralelized space (1, 2)
    // Interior spaces ()
    for (int i0=First; i0<Last; i0++) {
        for (int i1=0; i1<I1; i1++) {
            // inputs expr_0_in_0: int8 4.281 Q7 expr_0_in_1: (uint8-39) 27.269
            // Q8
            // expr_0_out_0 = Cast(Clip(Sub(Norm(Mul(Add(Sub(Norm(Mul(Cast(expr_0_in_0, int32), [161]), [9]), [-39]), Cast(expr_0_in_1, int32)), [139]), [7]), [30]), 0, 255), uint8)
            // Add_103 scale arg 1 (equalize zp adj) - (uint8-39) 27.269 Q8 -> (int32-39) 27.269 Q8
            int _SYMBOL_Cast25 = ((int)expr_0_in_1[(i0*I1)+i1]);
            // scale clip and cast - (int32-78) 54.538 Q9 -> (uint8-55) 25.091 Q8
            expr_0_out_0[(i0*I1)+i1] = ((unsigned char)gap_clipu(((gap_roundnorm_reg((((gap_roundnorm_reg((((int)expr_0_in_0[i1])*(161)), ((unsigned char)9))-(-39))+_SYMBOL_Cast25)*(139)), ((unsigned char)7))-(30))), (((signed char)8))));
        }
    }
    gap_waitbarrier(0);
}

// Output iteration space reduced to 0 internal and 2 external iteration spaces
void s174_kernel(s174_kernel_args_t * __restrict__ Args) {
    unsigned int I0 = Args->I0;
    unsigned int I1 = Args->I1;
    signed char *__restrict__  expr_1_in_0 = Args->expr_1_in_0; // (1, 1, 1, 48)   int8 4.957 Q7
    unsigned char *__restrict__  expr_1_in_1 = Args->expr_1_in_1; // (1, 16, 20, 48) (uint8-31) 25.734 Q8
    unsigned char *__restrict__  expr_1_out_0 = Args->expr_1_out_0; // (1, 16, 20, 48) (uint8-53) 27.815 Q8
    unsigned int CoreId = gap_coreid();
    unsigned int Chunk = ChunkSize(I0);
    unsigned int First = Chunk*CoreId;
    unsigned int Last = gap_min(First+Chunk, I0);
    // Max shape: (1, 16, 20, 48) var shapes:
    // expr_1_out_0: (1, 16, 20, 48) expr_1_in_0: (1, 1, 1, 48) expr_1_in_1:
    // (1, 16, 20, 48)
    // Iteration reduced to spaces ((1, 2), (3,))
    // Fixed spaces ()
    // Parameteric spaces ((1, 2), (3,))
    // Paralelized space (1, 2)
    // Interior spaces ()
    for (int i0=First; i0<Last; i0++) {
        for (int i1=0; i1<I1; i1++) {
            // inputs expr_1_in_0: int8 4.957 Q7 expr_1_in_1: (uint8-31) 25.734
            // Q8
            // expr_1_out_0 = Cast(Clip(Sub(Norm(Mul(Add(Sub(Norm(Mul(Cast(expr_1_in_0, int32), [197]), [9]), [-31]), Cast(expr_1_in_1, int32)), [237]), [8]), [4]), 0, 255), uint8)
            // Add_108 scale arg 1 (equalize zp adj) - (uint8-31) 25.734 Q8 -> (int32-31) 25.734 Q8
            int _SYMBOL_Cast22 = ((int)expr_1_in_1[(i0*I1)+i1]);
            // scale clip and cast - (int32-62) 51.468 Q9 -> (uint8-53) 27.815 Q8
            expr_1_out_0[(i0*I1)+i1] = ((unsigned char)gap_clipu(((gap_roundnorm_reg((((gap_roundnorm_reg((((int)expr_1_in_0[i1])*(197)), ((unsigned char)9))-(-31))+_SYMBOL_Cast22)*(237)), ((unsigned char)8))-(4))), (((signed char)8))));
        }
    }
    gap_waitbarrier(0);
}

// Output iteration space reduced to 0 internal and 2 external iteration spaces
void s182_kernel(s182_kernel_args_t * __restrict__ Args) {
    unsigned int I0 = Args->I0;
    unsigned int I1 = Args->I1;
    signed char *__restrict__  expr_2_in_0 = Args->expr_2_in_0; // (1, 1, 1, 24)  int8 7.676 Q7
    unsigned char *__restrict__  expr_2_in_1 = Args->expr_2_in_1; // (1, 8, 10, 24) (uint8-20) 20.111 Q8
    unsigned char *__restrict__  expr_2_out_0 = Args->expr_2_out_0; // (1, 8, 10, 24) (uint8-73) 25.093 Q8
    unsigned int CoreId = gap_coreid();
    unsigned int Chunk = ChunkSize(I0);
    unsigned int First = Chunk*CoreId;
    unsigned int Last = gap_min(First+Chunk, I0);
    // Max shape: (1, 8, 10, 24) var shapes:
    // expr_2_out_0: (1, 8, 10, 24) expr_2_in_0: (1, 1, 1, 24) expr_2_in_1: (1,
    // 8, 10, 24)
    // Iteration reduced to spaces ((1, 2), (3,))
    // Fixed spaces ()
    // Parameteric spaces ((1, 2), (3,))
    // Paralelized space (1, 2)
    // Interior spaces ()
    for (int i0=First; i0<Last; i0++) {
        for (int i1=0; i1<I1; i1++) {
            // inputs expr_2_in_0: int8 7.676 Q7 expr_2_in_1: (uint8-20) 20.111
            // Q8
            // expr_2_out_0 = Cast(Clip(Sub(Norm(Mul(Add(Sub(Norm(Mul(Cast(expr_2_in_0, int32), [195]), [8]), [-20]), Cast(expr_2_in_1, int32)), [205]), [8]), [-41]), 0, 255), uint8)
            // Add_113 scale arg 1 (equalize zp adj) - (uint8-20) 20.111 Q8 -> (int32-20) 20.111 Q8
            int _SYMBOL_Cast19 = ((int)expr_2_in_1[(i0*I1)+i1]);
            // scale clip and cast - (int32-40) 40.221 Q9 -> (uint8-73) 25.093 Q8
            expr_2_out_0[(i0*I1)+i1] = ((unsigned char)gap_clipu(((gap_roundnorm_reg((((gap_roundnorm_reg((((int)expr_2_in_0[i1])*(195)), ((unsigned char)8))-(-20))+_SYMBOL_Cast19)*(205)), ((unsigned char)8))-(-41))), (((signed char)8))));
        }
    }
    gap_waitbarrier(0);
}


#pragma GCC diagnostic pop