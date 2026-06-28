#include <stdint.h>
#include <stdio.h>
#include "AutoTilerLib.h"
#include "CNN_Generators_SQ8.h"
#include "CNN_Generators.h"
#include "CNN_Generators_NE16.h"
#include "ResizeGenerator.h"

#include "CNN_Copy_Generators.h"

void load_expressions_kernels() {
    LibKernelTemplate(
        "s166_kernel_args_t",
        CArgs(5,
            TCArg("unsigned int", "I0"),
            TCArg("unsigned int", "I1"),
            TCArg("signed char *__restrict__ ", "expr_0_in_0"),
            TCArg("unsigned char *__restrict__ ", "expr_0_in_1"),
            TCArg("unsigned char *__restrict__ ", "expr_0_out_0")
        )
    );
    
    LibKernel(
        "s166_kernel",
        CALL_PARALLEL,
        0,
        "s166_kernel_args_t",
        0
    );
    LibKernelTemplate(
        "s174_kernel_args_t",
        CArgs(5,
            TCArg("unsigned int", "I0"),
            TCArg("unsigned int", "I1"),
            TCArg("signed char *__restrict__ ", "expr_1_in_0"),
            TCArg("unsigned char *__restrict__ ", "expr_1_in_1"),
            TCArg("unsigned char *__restrict__ ", "expr_1_out_0")
        )
    );
    
    LibKernel(
        "s174_kernel",
        CALL_PARALLEL,
        0,
        "s174_kernel_args_t",
        0
    );
    LibKernelTemplate(
        "s182_kernel_args_t",
        CArgs(5,
            TCArg("unsigned int", "I0"),
            TCArg("unsigned int", "I1"),
            TCArg("signed char *__restrict__ ", "expr_2_in_0"),
            TCArg("unsigned char *__restrict__ ", "expr_2_in_1"),
            TCArg("unsigned char *__restrict__ ", "expr_2_out_0")
        )
    );
    
    LibKernel(
        "s182_kernel",
        CALL_PARALLEL,
        0,
        "s182_kernel_args_t",
        0
    );
}



int s166_kernel_gen(char *Name) {
    Kernel_T *Kernel = UserKernel(
        Name,
        // shape: (1, 32, 40, 64) spaces: ((1, 2), (3,)) 
        // parametric_spaces: ((1, 2), (3,)) 
        // exterior_shape: (1280, 64.0) 
        KernelIterSpace(3, IterParSpace(KER_ITER_D0, 1280, 8), IterParSpace(KER_ITER_D1, 64, 1), IterTiledSpace(KER_ITER_TILE0)),
        TILE_VER,
        CArgs(3,
            TCArg(CNN_ArgDataTypeExplicit(1, 1, 1, ARG_INT), "expr_0_in_0"),
            TCArg(CNN_ArgDataTypeExplicit(-1, 1, 1, ARG_INT), "expr_0_in_1"),
            TCArg(CNN_ArgDataTypeExplicit(-1, 1, 1, ARG_INT), "expr_0_out_0")
        ),
        Calls(1,
            Call("s166_kernel", LOC_D1,
                Bindings(5,
                    K_ArgPar("expr_0_out_0", KER_ARG_PARTILE_SIZE, KER_ITER_D0),
                    K_ArgPar("expr_0_out_0", KER_ARG_PARTILE_SIZE, KER_ITER_D1),
                    K_Arg("expr_0_in_0", KER_ARG_TILE),
                    K_Arg("expr_0_in_1", KER_ARG_TILE),
                    K_Arg("expr_0_out_0", KER_ARG_TILE)
                )
            )
        ),
        // var: expr_0_out_0 axes: (0, 1)
        // var: expr_0_in_0 axes: (1,)
        // var: expr_0_in_1 axes: (0, 1)
        KerArgs(3,
            KerArg("expr_0_out_0", KerArgSpace(2, KER_ITER_D0, KER_ITER_D1), O_OUT|O_DB, 1, 1, 1, 0, 0, 0, "expr_0_out_0"),
            KerArg("expr_0_in_0",  KerArgSpace(1, KER_ITER_D1),              O_IN|O_DB,  1, 1, 1, 0, 0, 0, "expr_0_in_0"),
            KerArg("expr_0_in_1",  KerArgSpace(2, KER_ITER_D0, KER_ITER_D1), O_IN|O_DB,  1, 1, 1, 0, 0, 0, "expr_0_in_1")
        )
    );
    if (Kernel) {
        AddKernelInfos(Name, AT_KERINFO_OPER, 81920, 0);
        AddKernelInfos(Name, AT_KERINFO_BANDWIDTH, 163904, 0);
        AddKernelArgDimExplicit(Name, "expr_0_in_0", ARG_INT,  2, 64,         1);
        AddKernelArgDimExplicit(Name, "expr_0_in_1", ARG_INT,  4, 32, 40, 64, 1);
        AddKernelArgDimExplicit(Name, "expr_0_out_0", ARG_INT, 4, 32, 40, 64, 1);
    }
    return (Kernel!=0);
}
int s174_kernel_gen(char *Name) {
    Kernel_T *Kernel = UserKernel(
        Name,
        // shape: (1, 16, 20, 48) spaces: ((1, 2), (3,)) 
        // parametric_spaces: ((1, 2), (3,)) 
        // exterior_shape: (320, 48.0) 
        KernelIterSpace(3, IterParSpace(KER_ITER_D0, 320, 8), IterParSpace(KER_ITER_D1, 48, 1), IterTiledSpace(KER_ITER_TILE0)),
        TILE_VER,
        CArgs(3,
            TCArg(CNN_ArgDataTypeExplicit(1, 1, 1, ARG_INT), "expr_1_in_0"),
            TCArg(CNN_ArgDataTypeExplicit(-1, 1, 1, ARG_INT), "expr_1_in_1"),
            TCArg(CNN_ArgDataTypeExplicit(-1, 1, 1, ARG_INT), "expr_1_out_0")
        ),
        Calls(1,
            Call("s174_kernel", LOC_D1,
                Bindings(5,
                    K_ArgPar("expr_1_out_0", KER_ARG_PARTILE_SIZE, KER_ITER_D0),
                    K_ArgPar("expr_1_out_0", KER_ARG_PARTILE_SIZE, KER_ITER_D1),
                    K_Arg("expr_1_in_0", KER_ARG_TILE),
                    K_Arg("expr_1_in_1", KER_ARG_TILE),
                    K_Arg("expr_1_out_0", KER_ARG_TILE)
                )
            )
        ),
        // var: expr_1_out_0 axes: (0, 1)
        // var: expr_1_in_0 axes: (1,)
        // var: expr_1_in_1 axes: (0, 1)
        KerArgs(3,
            KerArg("expr_1_out_0", KerArgSpace(2, KER_ITER_D0, KER_ITER_D1), O_OUT|O_DB, 1, 1, 1, 0, 0, 0, "expr_1_out_0"),
            KerArg("expr_1_in_0",  KerArgSpace(1, KER_ITER_D1),              O_IN|O_DB,  1, 1, 1, 0, 0, 0, "expr_1_in_0"),
            KerArg("expr_1_in_1",  KerArgSpace(2, KER_ITER_D0, KER_ITER_D1), O_IN|O_DB,  1, 1, 1, 0, 0, 0, "expr_1_in_1")
        )
    );
    if (Kernel) {
        AddKernelInfos(Name, AT_KERINFO_OPER, 15360, 0);
        AddKernelInfos(Name, AT_KERINFO_BANDWIDTH, 30768, 0);
        AddKernelArgDimExplicit(Name, "expr_1_in_0", ARG_INT,  2, 48,         1);
        AddKernelArgDimExplicit(Name, "expr_1_in_1", ARG_INT,  4, 16, 20, 48, 1);
        AddKernelArgDimExplicit(Name, "expr_1_out_0", ARG_INT, 4, 16, 20, 48, 1);
    }
    return (Kernel!=0);
}
int s182_kernel_gen(char *Name) {
    Kernel_T *Kernel = UserKernel(
        Name,
        // shape: (1, 8, 10, 24) spaces: ((1, 2), (3,)) 
        // parametric_spaces: ((1, 2), (3,)) 
        // exterior_shape: (80, 24.0) 
        KernelIterSpace(3, IterParSpace(KER_ITER_D0, 80, 8), IterParSpace(KER_ITER_D1, 24, 1), IterTiledSpace(KER_ITER_TILE0)),
        TILE_VER,
        CArgs(3,
            TCArg(CNN_ArgDataTypeExplicit(1, 1, 1, ARG_INT), "expr_2_in_0"),
            TCArg(CNN_ArgDataTypeExplicit(-1, 1, 1, ARG_INT), "expr_2_in_1"),
            TCArg(CNN_ArgDataTypeExplicit(-1, 1, 1, ARG_INT), "expr_2_out_0")
        ),
        Calls(1,
            Call("s182_kernel", LOC_D1,
                Bindings(5,
                    K_ArgPar("expr_2_out_0", KER_ARG_PARTILE_SIZE, KER_ITER_D0),
                    K_ArgPar("expr_2_out_0", KER_ARG_PARTILE_SIZE, KER_ITER_D1),
                    K_Arg("expr_2_in_0", KER_ARG_TILE),
                    K_Arg("expr_2_in_1", KER_ARG_TILE),
                    K_Arg("expr_2_out_0", KER_ARG_TILE)
                )
            )
        ),
        // var: expr_2_out_0 axes: (0, 1)
        // var: expr_2_in_0 axes: (1,)
        // var: expr_2_in_1 axes: (0, 1)
        KerArgs(3,
            KerArg("expr_2_out_0", KerArgSpace(2, KER_ITER_D0, KER_ITER_D1), O_OUT|O_DB, 1, 1, 1, 0, 0, 0, "expr_2_out_0"),
            KerArg("expr_2_in_0",  KerArgSpace(1, KER_ITER_D1),              O_IN|O_DB,  1, 1, 1, 0, 0, 0, "expr_2_in_0"),
            KerArg("expr_2_in_1",  KerArgSpace(2, KER_ITER_D0, KER_ITER_D1), O_IN|O_DB,  1, 1, 1, 0, 0, 0, "expr_2_in_1")
        )
    );
    if (Kernel) {
        AddKernelInfos(Name, AT_KERINFO_OPER, 1920, 0);
        AddKernelInfos(Name, AT_KERINFO_BANDWIDTH, 3864, 0);
        AddKernelArgDimExplicit(Name, "expr_2_in_0", ARG_INT,  2, 24,        1);
        AddKernelArgDimExplicit(Name, "expr_2_in_1", ARG_INT,  4, 8, 10, 24, 1);
        AddKernelArgDimExplicit(Name, "expr_2_out_0", ARG_INT, 4, 8, 10, 24, 1);
    }
    return (Kernel!=0);
}

void bestModel(unsigned int L1Memory, unsigned int L2Memory, unsigned int L3Memory, unsigned int L3Flash)
{
    KernelOper_T Cop = KOP_CONV;

    // SetKernelOpts(KER_OPT_NONE, KER_OPT_BUFFER_PROMOTE);
    SetSymbolDynamics();

    SetUsedFilesNames(0, 8, "at_api.h", "best.h", "CNN_BasicKernels_SQ8.h", "CNN_BasicKernels.h", "CNN_BasicKernels_NE16.h", "ResizeBasicKernels.h", "CNN_BasicKernels_SQ8.h", "Expression_Kernels.h");
    SetGeneratedFilesNames("bestKernels.c", "bestKernels.h");
    AT_SetGraphCtrl(AT_GRAPH_MONITOR_CYCLES, AT_OPT_ON);
    AT_SetGraphCtrl(AT_GRAPH_PRODUCE_NODE_NAMES, AT_OPT_ON);
    AT_SetGraphCtrl(AT_GRAPH_PRODUCE_OPERINFOS, AT_OPT_ON);

    SetMemoryDeviceInfos(4,
        AT_MEM_L1, L1Memory, "best_L1_Memory", 0, 0,
        AT_MEM_L2, L2Memory, "best_L2_Memory", 0, 1,
        AT_MEM_L3_DEFAULTRAM, L3Memory, "best_L3_Memory", 0, 0,
        AT_MEM_L3_DEFAULTFLASH, L3Flash, "best_L3_Flash", "best_L3_Flash_Const.dat", 0
    );

    LoadCNN_SQ8_Library();
    LoadCNNLibrary();
    LoadCNN_NE16_SQ8_Library();
    LoadResizeLibrary();
    LoadCNN_Copy_Library();
    load_expressions_kernels();

    CNN_GenControl_T gen_ctrl_S3_Conv_0_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S3_Conv_0_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S3_Conv_0_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S3_Conv_0_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_0_fusion
    CNN_ConvolutionNE16("S3_Conv_0_fusion", &gen_ctrl_S3_Conv_0_fusion,
                        -1, -1, 4, 1, 8,
                        3, 24, 320, 256,
                        KOP_CONV, 3, 3, 1, 1, 2, 2, 1, 0,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S6_Conv_2_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S6_Conv_2_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S6_Conv_2_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S6_Conv_2_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_2_fusion
    CNN_ConvolutionNE16("S6_Conv_2_fusion", &gen_ctrl_S6_Conv_2_fusion,
                        -1, -1, 4, 1, 8,
                        24, 48, 160, 128,
                        KOP_CONV, 3, 3, 1, 1, 2, 2, 1, 24,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S9_Conv_4_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S9_Conv_4_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S9_Conv_4_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S9_Conv_4_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_4_fusion
    CNN_ConvolutionNE16("S9_Conv_4_fusion", &gen_ctrl_S9_Conv_4_fusion,
                        -1, -1, 4, 1, 8,
                        48, 24, 80, 64,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 23,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S12_Conv_6_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S12_Conv_6_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S12_Conv_6_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S12_Conv_6_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_6_fusion
    CNN_ConvolutionNE16("S12_Conv_6_fusion", &gen_ctrl_S12_Conv_6_fusion,
                        -1, -1, 4, 1, 8,
                        48, 24, 80, 64,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 23,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_6_fusion_qout0
    CNN_Convert("S13_Conv_6_fusion_qout0", -1, -1, 122880, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S16_Conv_8_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S16_Conv_8_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S16_Conv_8_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S16_Conv_8_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_8_fusion
    CNN_ConvolutionNE16("S16_Conv_8_fusion", &gen_ctrl_S16_Conv_8_fusion,
                        -1, -1, 4, 1, 8,
                        24, 24, 80, 64,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 88,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_8_fusion_qout0
    CNN_Convert("S17_Conv_8_fusion_qout0", -1, -1, 122880, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S20_Conv_10_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S20_Conv_10_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S20_Conv_10_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S20_Conv_10_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_10_fusion
    CNN_ConvolutionNE16("S20_Conv_10_fusion", &gen_ctrl_S20_Conv_10_fusion,
                        -1, -1, 4, 1, 8,
                        24, 24, 80, 64,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 33,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S21_Concat_12;
    CNN_InitGenCtrl(&gen_ctrl_S21_Concat_12);
    CNN_SetGenCtrl(&gen_ctrl_S21_Concat_12, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S21_Concat_12", &gen_ctrl_S21_Concat_12, -1, 5120, 4, KOP_CONCAT, 24,24,24,24);
    
    CNN_GenControl_T gen_ctrl_S24_Conv_13_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S24_Conv_13_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S24_Conv_13_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S24_Conv_13_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_13_fusion
    CNN_ConvolutionNE16("S24_Conv_13_fusion", &gen_ctrl_S24_Conv_13_fusion,
                        -1, -1, 4, 1, 8,
                        96, 32, 80, 64,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 70,
                        KOP_MAXPOOL, 2, 2, 1, 1, 2, 2, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S27_Conv_16_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S27_Conv_16_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S27_Conv_16_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S27_Conv_16_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_16_fusion
    CNN_ConvolutionNE16("S27_Conv_16_fusion", &gen_ctrl_S27_Conv_16_fusion,
                        -1, -1, 4, 1, 8,
                        32, 32, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 49,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S30_Conv_18_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S30_Conv_18_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S30_Conv_18_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S30_Conv_18_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_18_fusion
    CNN_ConvolutionNE16("S30_Conv_18_fusion", &gen_ctrl_S30_Conv_18_fusion,
                        -1, -1, 4, 1, 8,
                        32, 32, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 49,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_18_fusion_qout0
    CNN_Convert("S31_Conv_18_fusion_qout0", -1, -1, 40960, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S34_Conv_20_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S34_Conv_20_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S34_Conv_20_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S34_Conv_20_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_20_fusion
    CNN_ConvolutionNE16("S34_Conv_20_fusion", &gen_ctrl_S34_Conv_20_fusion,
                        -1, -1, 4, 1, 8,
                        32, 32, 40, 32,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 28,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_20_fusion_qout0
    CNN_Convert("S35_Conv_20_fusion_qout0", -1, -1, 40960, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S38_Conv_22_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S38_Conv_22_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S38_Conv_22_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S38_Conv_22_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_22_fusion
    CNN_ConvolutionNE16("S38_Conv_22_fusion", &gen_ctrl_S38_Conv_22_fusion,
                        -1, -1, 4, 1, 8,
                        32, 32, 40, 32,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 26,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S39_Concat_24;
    CNN_InitGenCtrl(&gen_ctrl_S39_Concat_24);
    CNN_SetGenCtrl(&gen_ctrl_S39_Concat_24, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S39_Concat_24", &gen_ctrl_S39_Concat_24, -1, 1280, 4, KOP_CONCAT, 32,32,32,32);
    
    CNN_GenControl_T gen_ctrl_S42_Conv_25_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S42_Conv_25_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S42_Conv_25_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S42_Conv_25_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_25_fusion
    CNN_ConvolutionNE16("S42_Conv_25_fusion", &gen_ctrl_S42_Conv_25_fusion,
                        -1, -1, 4, 1, 8,
                        128, 40, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 21,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S43_MaxPool_27;
    CNN_InitGenCtrl(&gen_ctrl_S43_MaxPool_27);
    CNN_SetGenCtrl(&gen_ctrl_S43_MaxPool_27, "HWC", AT_OPT_VAL(1));
    CNN_SetGenCtrl(&gen_ctrl_S43_MaxPool_27, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S43_MaxPool_27, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for MaxPool_27
    CNN_PoolAct_SQ8("S43_MaxPool_27", &gen_ctrl_S43_MaxPool_27,
                    40, 40, 32,
                    KOP_MAXPOOL, 2, 2, 1, 1, 2, 2, 0,
                    KOP_NONE);
    
    CNN_GenControl_T gen_ctrl_S46_Conv_28_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S46_Conv_28_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S46_Conv_28_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S46_Conv_28_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_28_fusion
    CNN_ConvolutionNE16("S46_Conv_28_fusion", &gen_ctrl_S46_Conv_28_fusion,
                        -1, -1, 4, 1, 8,
                        40, 40, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 26,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S49_Conv_30_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S49_Conv_30_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S49_Conv_30_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S49_Conv_30_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_30_fusion
    CNN_ConvolutionNE16("S49_Conv_30_fusion", &gen_ctrl_S49_Conv_30_fusion,
                        -1, -1, 4, 1, 8,
                        40, 40, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 26,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_30_fusion_qout0
    CNN_Convert("S50_Conv_30_fusion_qout0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S53_Conv_32_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S53_Conv_32_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S53_Conv_32_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S53_Conv_32_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_32_fusion
    CNN_ConvolutionNE16("S53_Conv_32_fusion", &gen_ctrl_S53_Conv_32_fusion,
                        -1, -1, 4, 1, 8,
                        40, 40, 20, 16,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 20,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_32_fusion_qout0
    CNN_Convert("S54_Conv_32_fusion_qout0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S57_Conv_34_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S57_Conv_34_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S57_Conv_34_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S57_Conv_34_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_34_fusion
    CNN_ConvolutionNE16("S57_Conv_34_fusion", &gen_ctrl_S57_Conv_34_fusion,
                        -1, -1, 4, 1, 8,
                        40, 40, 20, 16,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 28,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S58_Concat_36;
    CNN_InitGenCtrl(&gen_ctrl_S58_Concat_36);
    CNN_SetGenCtrl(&gen_ctrl_S58_Concat_36, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S58_Concat_36", &gen_ctrl_S58_Concat_36, -1, 320, 4, KOP_CONCAT, 40,40,40,40);
    
    CNN_GenControl_T gen_ctrl_S61_Conv_37_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S61_Conv_37_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S61_Conv_37_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S61_Conv_37_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_37_fusion
    CNN_ConvolutionNE16("S61_Conv_37_fusion", &gen_ctrl_S61_Conv_37_fusion,
                        -1, -1, 4, 1, 8,
                        160, 40, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 25,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S64_Conv_39_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S64_Conv_39_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S64_Conv_39_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S64_Conv_39_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_39_fusion
    CNN_ConvolutionNE16("S64_Conv_39_fusion", &gen_ctrl_S64_Conv_39_fusion,
                        -1, -1, 4, 1, 8,
                        40, 40, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 15,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S67_Conv_41_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S67_Conv_41_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S67_Conv_41_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S67_Conv_41_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_41_fusion
    CNN_ConvolutionNE16("S67_Conv_41_fusion", &gen_ctrl_S67_Conv_41_fusion,
                        -1, -1, 4, 1, 8,
                        40, 40, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 15,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_41_fusion_qout0
    CNN_Convert("S68_Conv_41_fusion_qout0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S69_MaxPool_43;
    CNN_InitGenCtrl(&gen_ctrl_S69_MaxPool_43);
    CNN_SetGenCtrl(&gen_ctrl_S69_MaxPool_43, "HWC", AT_OPT_VAL(1));
    CNN_SetGenCtrl(&gen_ctrl_S69_MaxPool_43, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S69_MaxPool_43, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for MaxPool_43
    CNN_PoolAct_SQ8("S69_MaxPool_43", &gen_ctrl_S69_MaxPool_43,
                    40, 20, 16,
                    KOP_MAXPOOL, 5, 5, 1, 1, 1, 1, 1,
                    KOP_NONE);
    
    
    // generator for MaxPool_43_qout0
    CNN_Convert("S70_MaxPool_43_qout0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S71_MaxPool_44;
    CNN_InitGenCtrl(&gen_ctrl_S71_MaxPool_44);
    CNN_SetGenCtrl(&gen_ctrl_S71_MaxPool_44, "HWC", AT_OPT_VAL(1));
    CNN_SetGenCtrl(&gen_ctrl_S71_MaxPool_44, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S71_MaxPool_44, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for MaxPool_44
    CNN_PoolAct_SQ8("S71_MaxPool_44", &gen_ctrl_S71_MaxPool_44,
                    40, 20, 16,
                    KOP_MAXPOOL, 9, 9, 1, 1, 1, 1, 1,
                    KOP_NONE);
    
    
    // generator for MaxPool_44_qout0
    CNN_Convert("S72_MaxPool_44_qout0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S73_MaxPool_45;
    CNN_InitGenCtrl(&gen_ctrl_S73_MaxPool_45);
    CNN_SetGenCtrl(&gen_ctrl_S73_MaxPool_45, "HWC", AT_OPT_VAL(1));
    CNN_SetGenCtrl(&gen_ctrl_S73_MaxPool_45, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S73_MaxPool_45, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for MaxPool_45
    CNN_PoolAct_SQ8("S73_MaxPool_45", &gen_ctrl_S73_MaxPool_45,
                    40, 20, 16,
                    KOP_MAXPOOL, 13, 13, 1, 1, 1, 1, 1,
                    KOP_NONE);
    
    
    // generator for MaxPool_45_qout0
    CNN_Convert("S74_MaxPool_45_qout0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    
    // generator for Conv_41_fusion_qout0_0
    CNN_Convert("S75_Conv_41_fusion_qout0_0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S76_Concat_46;
    CNN_InitGenCtrl(&gen_ctrl_S76_Concat_46);
    CNN_SetGenCtrl(&gen_ctrl_S76_Concat_46, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S76_Concat_46", &gen_ctrl_S76_Concat_46, -1, 320, 4, KOP_CONCAT, 40,40,40,40);
    
    CNN_GenControl_T gen_ctrl_S79_Conv_47_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S79_Conv_47_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S79_Conv_47_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S79_Conv_47_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_47_fusion
    CNN_ConvolutionNE16("S79_Conv_47_fusion", &gen_ctrl_S79_Conv_47_fusion,
                        -1, -1, 4, 1, 8,
                        160, 40, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 128,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S80_Concat_49;
    CNN_InitGenCtrl(&gen_ctrl_S80_Concat_49);
    CNN_SetGenCtrl(&gen_ctrl_S80_Concat_49, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S80_Concat_49", &gen_ctrl_S80_Concat_49, -1, 320, 2, KOP_CONCAT, 40,40);
    
    CNN_GenControl_T gen_ctrl_S83_Conv_50_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S83_Conv_50_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S83_Conv_50_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S83_Conv_50_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_50_fusion
    CNN_ConvolutionNE16("S83_Conv_50_fusion", &gen_ctrl_S83_Conv_50_fusion,
                        -1, -1, 4, 1, 8,
                        80, 40, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 26,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_50_fusion_qout0
    CNN_Convert("S84_Conv_50_fusion_qout0", -1, -1, 12800, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S87_Conv_52_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S87_Conv_52_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S87_Conv_52_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S87_Conv_52_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_52_fusion
    CNN_ConvolutionNE16("S87_Conv_52_fusion", &gen_ctrl_S87_Conv_52_fusion,
                        -1, -1, 4, 1, 8,
                        40, 24, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 41,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S88_Conv_52_fusion_trans_out0;
    CNN_InitGenCtrl(&gen_ctrl_S88_Conv_52_fusion_trans_out0);
    CNN_SetGenCtrl(&gen_ctrl_S88_Conv_52_fusion_trans_out0, "ARG_DTYPE", AT_OPT_VAL(0));
    
    // generator for Conv_52_fusion_trans_out0 Transpose 16x20x24 -> 24x16x20 ((1, 0))
    CNN_MatTranspose("S88_Conv_52_fusion_trans_out0", &gen_ctrl_S88_Conv_52_fusion_trans_out0, -1,
                      1, 24, 320, KOP_MATTRANSP);
    
    CNN_GenControl_T gen_ctrl_S89_Resize_55;
    CNN_InitGenCtrl(&gen_ctrl_S89_Resize_55);
    CNN_SetGenCtrl(&gen_ctrl_S89_Resize_55, "ARG_DTYPE", AT_OPT_VAL(0));
    // generator for Resize_55
    GenerateResizeMultiChannel("S89_Resize_55", &gen_ctrl_S89_Resize_55, 20, 16, 40, 32, 24, UNSIGNED_INOUT, KOP_NEAREST_NEIGHBOR_RESIZE);
    
    CNN_GenControl_T gen_ctrl_S90_Resize_55_trans;
    CNN_InitGenCtrl(&gen_ctrl_S90_Resize_55_trans);
    CNN_SetGenCtrl(&gen_ctrl_S90_Resize_55_trans, "ARG_DTYPE", AT_OPT_VAL(0));
    
    // generator for Resize_55_trans Transpose 24x32x40 -> 32x40x24 ((1, 0))
    CNN_MatTranspose("S90_Resize_55_trans", &gen_ctrl_S90_Resize_55_trans, -1,
                      1, 1280, 24, KOP_MATTRANSP);
    
    CNN_GenControl_T gen_ctrl_S93_Conv_56_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S93_Conv_56_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S93_Conv_56_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S93_Conv_56_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_56_fusion
    CNN_ConvolutionNE16("S93_Conv_56_fusion", &gen_ctrl_S93_Conv_56_fusion,
                        -1, -1, 4, 1, 8,
                        40, 24, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 26,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S94_Concat_58;
    CNN_InitGenCtrl(&gen_ctrl_S94_Concat_58);
    CNN_SetGenCtrl(&gen_ctrl_S94_Concat_58, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S94_Concat_58", &gen_ctrl_S94_Concat_58, -1, 1280, 2, KOP_CONCAT, 24,24);
    
    CNN_GenControl_T gen_ctrl_S97_Conv_59_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S97_Conv_59_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S97_Conv_59_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S97_Conv_59_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_59_fusion
    CNN_ConvolutionNE16("S97_Conv_59_fusion", &gen_ctrl_S97_Conv_59_fusion,
                        -1, -1, 4, 1, 8,
                        48, 48, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 13,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S100_Conv_61_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S100_Conv_61_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S100_Conv_61_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S100_Conv_61_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_61_fusion
    CNN_ConvolutionNE16("S100_Conv_61_fusion", &gen_ctrl_S100_Conv_61_fusion,
                        -1, -1, 4, 1, 8,
                        48, 48, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 13,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_61_fusion_qout0
    CNN_Convert("S101_Conv_61_fusion_qout0", -1, -1, 61440, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S104_Conv_63_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S104_Conv_63_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S104_Conv_63_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S104_Conv_63_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_63_fusion
    CNN_ConvolutionNE16("S104_Conv_63_fusion", &gen_ctrl_S104_Conv_63_fusion,
                        -1, -1, 4, 1, 8,
                        48, 48, 40, 32,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 22,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_63_fusion_qout0
    CNN_Convert("S105_Conv_63_fusion_qout0", -1, -1, 61440, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S108_Conv_65_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S108_Conv_65_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S108_Conv_65_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S108_Conv_65_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_65_fusion
    CNN_ConvolutionNE16("S108_Conv_65_fusion", &gen_ctrl_S108_Conv_65_fusion,
                        -1, -1, 4, 1, 8,
                        48, 48, 40, 32,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 28,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S109_Concat_67;
    CNN_InitGenCtrl(&gen_ctrl_S109_Concat_67);
    CNN_SetGenCtrl(&gen_ctrl_S109_Concat_67, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S109_Concat_67", &gen_ctrl_S109_Concat_67, -1, 1280, 4, KOP_CONCAT, 48,48,48,48);
    
    CNN_GenControl_T gen_ctrl_S112_Conv_68_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S112_Conv_68_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S112_Conv_68_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S112_Conv_68_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_68_fusion
    CNN_ConvolutionNE16("S112_Conv_68_fusion", &gen_ctrl_S112_Conv_68_fusion,
                        -1, -1, 4, 1, 8,
                        192, 48, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 30,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S115_Conv_70_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S115_Conv_70_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S115_Conv_70_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S115_Conv_70_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_70_fusion
    CNN_ConvolutionNE16("S115_Conv_70_fusion", &gen_ctrl_S115_Conv_70_fusion,
                        -1, -1, 4, 1, 8,
                        48, 40, 40, 32,
                        KOP_CONV, 3, 3, 1, 1, 2, 2, 1, 26,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S116_Concat_72;
    CNN_InitGenCtrl(&gen_ctrl_S116_Concat_72);
    CNN_SetGenCtrl(&gen_ctrl_S116_Concat_72, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S116_Concat_72", &gen_ctrl_S116_Concat_72, -1, 320, 2, KOP_CONCAT, 40,40);
    
    CNN_GenControl_T gen_ctrl_S119_Conv_73_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S119_Conv_73_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S119_Conv_73_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S119_Conv_73_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_73_fusion
    CNN_ConvolutionNE16("S119_Conv_73_fusion", &gen_ctrl_S119_Conv_73_fusion,
                        -1, -1, 4, 1, 8,
                        80, 32, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 44,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S122_Conv_75_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S122_Conv_75_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S122_Conv_75_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S122_Conv_75_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_75_fusion
    CNN_ConvolutionNE16("S122_Conv_75_fusion", &gen_ctrl_S122_Conv_75_fusion,
                        -1, -1, 4, 1, 8,
                        80, 32, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 44,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_75_fusion_qout0
    CNN_Convert("S123_Conv_75_fusion_qout0", -1, -1, 10240, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S126_Conv_77_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S126_Conv_77_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S126_Conv_77_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S126_Conv_77_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_77_fusion
    CNN_ConvolutionNE16("S126_Conv_77_fusion", &gen_ctrl_S126_Conv_77_fusion,
                        -1, -1, 4, 1, 8,
                        32, 32, 20, 16,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 33,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_77_fusion_qout0
    CNN_Convert("S127_Conv_77_fusion_qout0", -1, -1, 10240, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S130_Conv_79_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S130_Conv_79_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S130_Conv_79_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S130_Conv_79_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_79_fusion
    CNN_ConvolutionNE16("S130_Conv_79_fusion", &gen_ctrl_S130_Conv_79_fusion,
                        -1, -1, 4, 1, 8,
                        32, 32, 20, 16,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 20,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S131_Concat_81;
    CNN_InitGenCtrl(&gen_ctrl_S131_Concat_81);
    CNN_SetGenCtrl(&gen_ctrl_S131_Concat_81, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S131_Concat_81", &gen_ctrl_S131_Concat_81, -1, 320, 4, KOP_CONCAT, 32,32,32,32);
    
    CNN_GenControl_T gen_ctrl_S134_Conv_82_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S134_Conv_82_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S134_Conv_82_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S134_Conv_82_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_82_fusion
    CNN_ConvolutionNE16("S134_Conv_82_fusion", &gen_ctrl_S134_Conv_82_fusion,
                        -1, -1, 4, 1, 8,
                        128, 32, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 22,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S137_Conv_84_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S137_Conv_84_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S137_Conv_84_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S137_Conv_84_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_84_fusion
    CNN_ConvolutionNE16("S137_Conv_84_fusion", &gen_ctrl_S137_Conv_84_fusion,
                        -1, -1, 4, 1, 8,
                        32, 24, 20, 16,
                        KOP_CONV, 3, 3, 1, 1, 2, 2, 1, 27,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S140_Conv_86_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S140_Conv_86_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S140_Conv_86_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S140_Conv_86_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_86_fusion
    CNN_ConvolutionNE16("S140_Conv_86_fusion", &gen_ctrl_S140_Conv_86_fusion,
                        -1, -1, 4, 1, 8,
                        24, 16, 10, 8,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 25,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S143_Conv_88_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S143_Conv_88_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S143_Conv_88_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S143_Conv_88_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_88_fusion
    CNN_ConvolutionNE16("S143_Conv_88_fusion", &gen_ctrl_S143_Conv_88_fusion,
                        -1, -1, 4, 1, 8,
                        24, 16, 10, 8,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 25,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_88_fusion_qout0
    CNN_Convert("S144_Conv_88_fusion_qout0", -1, -1, 1280, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S147_Conv_90_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S147_Conv_90_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S147_Conv_90_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S147_Conv_90_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_90_fusion
    CNN_ConvolutionNE16("S147_Conv_90_fusion", &gen_ctrl_S147_Conv_90_fusion,
                        -1, -1, 4, 1, 8,
                        16, 16, 10, 8,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 35,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for Conv_90_fusion_qout0
    CNN_Convert("S148_Conv_90_fusion_qout0", -1, -1, 1280, KOP_CONVERT_FP_FP_SCALE);
    
    CNN_GenControl_T gen_ctrl_S151_Conv_92_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S151_Conv_92_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S151_Conv_92_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S151_Conv_92_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_92_fusion
    CNN_ConvolutionNE16("S151_Conv_92_fusion", &gen_ctrl_S151_Conv_92_fusion,
                        -1, -1, 4, 1, 8,
                        16, 16, 10, 8,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 24,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S152_Concat_94;
    CNN_InitGenCtrl(&gen_ctrl_S152_Concat_94);
    CNN_SetGenCtrl(&gen_ctrl_S152_Concat_94, "ARG_DTYPE", AT_OPT_VAL(0));
    
    CNN_ConcatLastAxis_Generator2("S152_Concat_94", &gen_ctrl_S152_Concat_94, -1, 80, 4, KOP_CONCAT, 16,16,16,16);
    
    CNN_GenControl_T gen_ctrl_S155_Conv_95_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S155_Conv_95_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S155_Conv_95_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S155_Conv_95_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_95_fusion
    CNN_ConvolutionNE16("S155_Conv_95_fusion", &gen_ctrl_S155_Conv_95_fusion,
                        -1, -1, 4, 1, 8,
                        64, 16, 10, 8,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 45,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S158_Conv_97_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S158_Conv_97_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S158_Conv_97_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S158_Conv_97_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_97_fusion
    CNN_ConvolutionNE16("S158_Conv_97_fusion", &gen_ctrl_S158_Conv_97_fusion,
                        -1, -1, 4, 1, 8,
                        48, 64, 40, 32,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 26,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S161_Conv_99_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S161_Conv_99_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S161_Conv_99_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S161_Conv_99_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_99_fusion
    CNN_ConvolutionNE16("S161_Conv_99_fusion", &gen_ctrl_S161_Conv_99_fusion,
                        -1, -1, 4, 1, 8,
                        32, 48, 20, 16,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 27,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    CNN_GenControl_T gen_ctrl_S164_Conv_101_fusion;
    CNN_InitGenCtrl(&gen_ctrl_S164_Conv_101_fusion);
    CNN_SetGenCtrl(&gen_ctrl_S164_Conv_101_fusion, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S164_Conv_101_fusion, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_101_fusion
    CNN_ConvolutionNE16("S164_Conv_101_fusion", &gen_ctrl_S164_Conv_101_fusion,
                        -1, -1, 4, 1, 8,
                        16, 24, 10, 8,
                        KOP_CONV, 3, 3, 1, 1, 1, 1, 1, 25,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_LEAKYRELU);
    
    
    // generator for expr_0
    s166_kernel_gen("S166_expr_0");
    
    CNN_GenControl_T gen_ctrl_S170_Conv_104;
    CNN_InitGenCtrl(&gen_ctrl_S170_Conv_104);
    CNN_SetGenCtrl(&gen_ctrl_S170_Conv_104, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S170_Conv_104, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_104
    CNN_ConvolutionNE16("S170_Conv_104", &gen_ctrl_S170_Conv_104,
                        -1, -1, 4, 1, 8,
                        64, 18, 40, 32,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 55,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_NONE);
    
    
    // generator for expr_1
    s174_kernel_gen("S174_expr_1");
    
    CNN_GenControl_T gen_ctrl_S178_Conv_109;
    CNN_InitGenCtrl(&gen_ctrl_S178_Conv_109);
    CNN_SetGenCtrl(&gen_ctrl_S178_Conv_109, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S178_Conv_109, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_109
    CNN_ConvolutionNE16("S178_Conv_109", &gen_ctrl_S178_Conv_109,
                        -1, -1, 4, 1, 8,
                        48, 18, 20, 16,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 53,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_NONE);
    
    
    // generator for expr_2
    s182_kernel_gen("S182_expr_2");
    
    CNN_GenControl_T gen_ctrl_S186_Conv_114;
    CNN_InitGenCtrl(&gen_ctrl_S186_Conv_114);
    CNN_SetGenCtrl(&gen_ctrl_S186_Conv_114, "INPUT_DATASIZE", AT_OPT_VAL(-1));
    CNN_SetGenCtrl(&gen_ctrl_S186_Conv_114, "OUTPUT_DATASIZE", AT_OPT_VAL(-1));
    // generator for Conv_114
    CNN_ConvolutionNE16("S186_Conv_114", &gen_ctrl_S186_Conv_114,
                        -1, -1, 4, 1, 8,
                        24, 18, 10, 8,
                        KOP_CONV, 1, 1, 1, 1, 1, 1, 0, 73,
                        KOP_NONE, 0, 0, 0, 0, 0, 0, 0,
                        KOP_NONE);
    

#define GRAPH
#ifdef GRAPH
    CreateGraph("bestCNN",
        /* Arguments either passed or globals */
            CArgs(259,
                TCArgInfo("unsigned char * __restrict__", "Input_1", ARG_SCOPE_ARG, ARG_DIR_IN, AT_MEM_L2, AT_MEM_L2, 0),
                TCArgInfo("unsigned char * __restrict__", "Conv_0_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_0_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_0_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_0_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S3_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S3_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S3_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S3_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.11898 out: 0.11898  actscale: [1] actscalen: [0] a0: 13 b0: [24] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [0] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S3_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S3_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_2_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_2_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_1_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_1_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S6_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S6_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S6_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S6_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.38373 out: 0.38373  actscale: [1] actscalen: [0] a0: 13 b0: [23] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [24] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S6_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S6_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_4_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_4_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_2_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_2_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S9_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S9_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S9_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S9_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.11812 out: 0.11812  actscale: [1] actscalen: [0] a0: 13 b0: [70] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [23] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S9_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S9_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_6_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_6_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_3_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_3_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S12_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S12_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S12_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S12_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.09398 out: 0.09398  actscale: [1] actscalen: [0] a0: 13 b0: [88] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [23] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S12_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S12_Infos.tensor", 1, 1, 8, 0)),
                // in q: -8.27<(u8-88.00)*0.09397980<15.69 out_q: -8.27<(u8-70.00)*0.11812468<21.85
                TCArgInfo("signed char * __restrict__", "S13_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S13_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_8_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_8_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_4_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_4_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S16_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S16_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S16_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S16_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.06839 out: 0.06839  actscale: [1] actscalen: [0] a0: 13 b0: [33] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [88] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S16_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S16_Infos.tensor", 1, 1, 8, 0)),
                // in q: -2.26<(u8-33.00)*0.06838620<15.18 out_q: -8.27<(u8-70.00)*0.11812468<21.85
                TCArgInfo("signed char * __restrict__", "S17_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S17_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_10_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_10_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_5_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_5_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S20_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S20_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S20_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S20_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.11812 out: 0.11812  actscale: [1] actscalen: [0] a0: 13 b0: [70] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [33] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S20_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S20_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_13_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_13_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_7_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_7_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S24_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S24_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S24_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S24_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.06207 out: 0.06207  actscale: [1] actscalen: [0] a0: 13 b0: [49] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [70] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S24_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S24_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_16_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_16_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_9_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_9_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S27_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S27_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S27_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S27_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.06395 out: 0.06395  actscale: [1] actscalen: [0] a0: 13 b0: [21] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [49] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S27_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S27_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_18_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_18_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_10_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_10_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S30_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S30_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S30_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S30_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03854 out: 0.03854  actscale: [1] actscalen: [0] a0: 13 b0: [28] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [49] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S30_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S30_Infos.tensor", 1, 1, 8, 0)),
                // in q: -1.08<(u8-28.00)*0.03853612<8.75 out_q: -1.34<(u8-21.00)*0.06394553<14.96
                TCArgInfo("signed char * __restrict__", "S31_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S31_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_20_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_20_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_11_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_11_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S34_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S34_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S34_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S34_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04363 out: 0.04363  actscale: [1] actscalen: [0] a0: 13 b0: [26] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [28] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S34_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S34_Infos.tensor", 1, 1, 8, 0)),
                // in q: -1.13<(u8-26.00)*0.04363307<9.99 out_q: -1.34<(u8-21.00)*0.06394553<14.96
                TCArgInfo("signed char * __restrict__", "S35_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S35_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_22_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_22_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_12_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_12_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S38_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S38_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S38_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S38_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.06395 out: 0.06395  actscale: [1] actscalen: [0] a0: 13 b0: [21] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [26] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S38_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S38_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_25_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_25_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_14_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_14_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S42_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S42_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S42_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S42_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04904 out: 0.04904  actscale: [1] actscalen: [0] a0: 13 b0: [26] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [21] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S42_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S42_Infos.tensor", 1, 1, 8, 0)),
                // no activation ACTSCALE: [1] ACTSCALEN: [0]
                TCArgInfo("signed char * __restrict__", "S43_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S43_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_28_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_28_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_16_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_16_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S46_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S46_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S46_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S46_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04938 out: 0.04938  actscale: [1] actscalen: [0] a0: 13 b0: [25] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [26] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S46_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S46_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_30_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_30_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_17_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_17_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S49_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S49_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S49_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S49_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04738 out: 0.04738  actscale: [1] actscalen: [0] a0: 13 b0: [20] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [26] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S49_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S49_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.95<(u8-20.00)*0.04738500<11.14 out_q: -1.23<(u8-25.00)*0.04937875<11.36
                TCArgInfo("signed char * __restrict__", "S50_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S50_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_32_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_32_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_18_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_18_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S53_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S53_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S53_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S53_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03412 out: 0.03412  actscale: [1] actscalen: [0] a0: 13 b0: [28] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [20] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S53_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S53_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.96<(u8-28.00)*0.03412035<7.75 out_q: -1.23<(u8-25.00)*0.04937875<11.36
                TCArgInfo("signed char * __restrict__", "S54_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S54_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_34_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_34_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_19_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_19_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S57_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S57_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S57_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S57_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04938 out: 0.04938  actscale: [1] actscalen: [0] a0: 13 b0: [25] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [28] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S57_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S57_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_37_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_37_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_21_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_21_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S61_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S61_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S61_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S61_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04293 out: 0.04293  actscale: [1] actscalen: [0] a0: 13 b0: [15] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [25] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S61_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S61_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_39_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_39_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_22_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_22_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S64_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S64_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S64_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S64_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03105 out: 0.03105  actscale: [1] actscalen: [0] a0: 13 b0: [26] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [15] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S64_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S64_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_41_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_41_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_23_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_23_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S67_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S67_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S67_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S67_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02631 out: 0.02631  actscale: [1] actscalen: [0] a0: 13 b0: [35] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [15] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S67_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S67_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.92<(u8-35.00)*0.02630997<5.79 out_q: -5.83<(u8-128.00)*0.04551879<5.78 forced
                TCArgInfo("signed char * __restrict__", "S68_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S68_Infos.tensor", 1, 1, 8, 0)),
                // no activation ACTSCALE: [1] ACTSCALEN: [0]
                TCArgInfo("signed char * __restrict__", "S69_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S69_Infos.tensor", 1, 1, 8, 0)),
                // in q: -5.83<(u8-128.00)*0.04551879<5.78 forced out_q: -5.83<(u8-128.00)*0.04554744<5.78
                TCArgInfo("signed char * __restrict__", "S70_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S70_Infos.tensor", 1, 1, 8, 0)),
                // no activation ACTSCALE: [1] ACTSCALEN: [0]
                TCArgInfo("signed char * __restrict__", "S71_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S71_Infos.tensor", 1, 1, 8, 0)),
                // in q: -5.83<(u8-128.00)*0.04551879<5.78 forced out_q: -5.83<(u8-128.00)*0.04554744<5.78
                TCArgInfo("signed char * __restrict__", "S72_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S72_Infos.tensor", 1, 1, 8, 0)),
                // no activation ACTSCALE: [1] ACTSCALEN: [0]
                TCArgInfo("signed char * __restrict__", "S73_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S73_Infos.tensor", 1, 1, 8, 0)),
                // in q: -5.83<(u8-128.00)*0.04551879<5.78 forced out_q: -5.83<(u8-128.00)*0.04554744<5.78
                TCArgInfo("signed char * __restrict__", "S74_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S74_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.92<(u8-35.00)*0.02630997<5.79 out_q: -5.83<(u8-128.00)*0.04554744<5.78
                TCArgInfo("signed char * __restrict__", "S75_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S75_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_47_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_47_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_28_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_28_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S79_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S79_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S79_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S79_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03105 out: 0.03105  actscale: [1] actscalen: [0] a0: 13 b0: [26] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [128] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S79_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S79_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_50_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_50_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_30_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_30_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S83_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S83_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S83_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S83_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02187 out: 0.02187  actscale: [1] actscalen: [0] a0: 13 b0: [41] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [26] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S83_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S83_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.90<(u8-41.00)*0.02187241<4.68 out_q: -1.74<(u8-44.00)*0.03957178<8.35
                TCArgInfo("signed char * __restrict__", "S84_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S84_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_52_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_52_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_31_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_31_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S87_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S87_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S87_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S87_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03382 out: 0.03382  actscale: [1] actscalen: [0] a0: 13 b0: [13] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [41] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S87_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S87_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_56_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_56_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_33_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_33_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S93_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S93_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S93_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S93_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03382 out: 0.03382  actscale: [1] actscalen: [0] a0: 13 b0: [13] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [26] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S93_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S93_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_59_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_59_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_35_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_35_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S97_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S97_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S97_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S97_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04083 out: 0.04083  actscale: [1] actscalen: [0] a0: 13 b0: [30] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [13] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S97_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S97_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_61_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_61_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_36_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_36_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S100_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S100_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S100_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S100_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02179 out: 0.02179  actscale: [1] actscalen: [0] a0: 13 b0: [22] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [13] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S100_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S100_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.48<(u8-22.00)*0.02179341<5.08 out_q: -1.23<(u8-30.00)*0.04083362<9.19
                TCArgInfo("signed char * __restrict__", "S101_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S101_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_63_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_63_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_37_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_37_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S104_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S104_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S104_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S104_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03116 out: 0.03116  actscale: [1] actscalen: [0] a0: 13 b0: [28] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [22] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S104_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S104_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.87<(u8-28.00)*0.03115593<7.07 out_q: -1.23<(u8-30.00)*0.04083362<9.19
                TCArgInfo("signed char * __restrict__", "S105_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S105_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_65_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_65_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_38_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_38_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S108_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S108_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S108_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S108_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04083 out: 0.04083  actscale: [1] actscalen: [0] a0: 13 b0: [30] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [28] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S108_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S108_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_68_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_68_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_40_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_40_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S112_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S112_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S112_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S112_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04576 out: 0.04576  actscale: [1] actscalen: [0] a0: 13 b0: [26] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [30] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S112_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S112_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_70_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_70_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_41_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_41_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S115_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S115_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S115_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S115_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03957 out: 0.03957  actscale: [1] actscalen: [0] a0: 13 b0: [44] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [26] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S115_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S115_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_73_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_73_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_43_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_43_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S119_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S119_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S119_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S119_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04144 out: 0.04144  actscale: [1] actscalen: [0] a0: 13 b0: [22] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [44] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S119_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S119_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_75_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_75_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_44_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_44_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S122_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S122_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S122_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S122_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02205 out: 0.02205  actscale: [1] actscalen: [0] a0: 13 b0: [33] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [44] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S122_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S122_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.73<(u8-33.00)*0.02204587<4.89 out_q: -0.91<(u8-22.00)*0.04143909<9.66
                TCArgInfo("signed char * __restrict__", "S123_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S123_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_77_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_77_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_45_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_45_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S126_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S126_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S126_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S126_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02395 out: 0.02395  actscale: [1] actscalen: [0] a0: 13 b0: [20] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [33] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S126_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S126_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.48<(u8-20.00)*0.02395016<5.63 out_q: -0.91<(u8-22.00)*0.04143909<9.66
                TCArgInfo("signed char * __restrict__", "S127_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S127_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_79_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_79_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_46_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_46_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S130_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S130_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S130_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S130_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.04144 out: 0.04144  actscale: [1] actscalen: [0] a0: 13 b0: [22] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [20] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S130_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S130_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_82_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_82_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_48_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_48_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S134_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S134_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S134_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S134_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.03619 out: 0.03619  actscale: [1] actscalen: [0] a0: 13 b0: [27] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [22] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S134_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S134_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_84_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_84_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_49_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_49_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S137_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S137_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S137_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S137_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02699 out: 0.02699  actscale: [1] actscalen: [0] a0: 13 b0: [25] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [27] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S137_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S137_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_86_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_86_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_50_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_50_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S140_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S140_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S140_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S140_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02466 out: 0.02466  actscale: [1] actscalen: [0] a0: 13 b0: [45] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [25] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S140_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S140_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_88_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_88_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_51_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_51_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S143_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S143_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S143_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S143_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.01928 out: 0.01928  actscale: [1] actscalen: [0] a0: 13 b0: [35] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [25] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S143_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S143_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.67<(u8-35.00)*0.01927916<4.24 out_q: -1.11<(u8-45.00)*0.02465676<5.18
                TCArgInfo("signed char * __restrict__", "S144_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S144_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_90_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_90_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_52_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_52_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S147_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S147_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S147_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S147_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02237 out: 0.02237  actscale: [1] actscalen: [0] a0: 13 b0: [24] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [35] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S147_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S147_Infos.tensor", 1, 1, 8, 0)),
                // in q: -0.54<(u8-24.00)*0.02236786<5.17 out_q: -1.11<(u8-45.00)*0.02465676<5.18
                TCArgInfo("signed char * __restrict__", "S148_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S148_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_92_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_92_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_53_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_53_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S151_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S151_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S151_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S151_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02466 out: 0.02466  actscale: [1] actscalen: [0] a0: 13 b0: [45] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [24] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S151_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S151_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_95_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_95_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_55_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_55_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S155_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S155_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S155_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S155_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.02393 out: 0.02393  actscale: [1] actscalen: [0] a0: 13 b0: [25] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [45] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S155_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S155_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_97_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_97_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_56_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_56_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S158_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S158_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S158_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S158_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.10652 out: 0.10652  actscale: [1] actscalen: [0] a0: 13 b0: [39] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [26] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S158_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S158_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_99_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_99_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_57_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_57_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S161_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S161_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S161_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S161_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.10052 out: 0.10052  actscale: [1] actscalen: [0] a0: 13 b0: [31] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [27] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S161_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S161_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_101_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_101_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_58_conv_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_58_conv_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S164_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S164_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S164_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S164_Mul_shift.tensor", 1, 1, 8, 0)),
                // in: 0.07856 out: 0.07856  actscale: [1] actscalen: [0] a0: 13 b0: [20] c0: 0 BIASN: 0 PRENORM: 0 NE16_PADVAL: [25] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S164_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S164_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "Constant_model_59_ia_0_implicit", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_59_ia_0_implicit.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_104_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_104_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_59_m_0_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_59_m_0_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S170_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S170_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S170_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S170_Mul_shift.tensor", 1, 1, 8, 0)),
                // no activation BIASN: 0 PRENORM: 0 NE16_PADVAL: [55] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S170_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S170_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "Constant_model_59_ia_1_implicit", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_59_ia_1_implicit.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_109_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_109_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_59_m_1_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_59_m_1_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S178_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S178_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S178_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S178_Mul_shift.tensor", 1, 1, 8, 0)),
                // no activation BIASN: 0 PRENORM: 0 NE16_PADVAL: [53] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S178_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S178_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "Constant_model_59_ia_2_implicit", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_59_ia_2_implicit.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Conv_114_weights", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Conv_114_weights.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed int * __restrict__", "Constant_model_59_m_2_bias", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("Constant_model_59_m_2_bias.tensor", 1, 1, 32, 0)),
                TCArgInfo("unsigned char * __restrict__", "S186_Mul_scale", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S186_Mul_scale.tensor", 1, 1, 8, 0)),
                TCArgInfo("signed char * __restrict__", "S186_Mul_shift", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S186_Mul_shift.tensor", 1, 1, 8, 0)),
                // no activation BIASN: 0 PRENORM: 0 NE16_PADVAL: [73] NE16_WOFFSET: [-128]
                TCArgInfo("signed char * __restrict__", "S186_Infos", ARG_SCOPE_GLOBAL, ARG_DIR_CONSTIN, AT_MEM_L3_DEFAULTFLASH, AT_MEM_UNDEF, ConstInfo("S186_Infos.tensor", 1, 1, 8, 0)),
                TCArgInfo("unsigned char * __restrict__", "Output_1", ARG_SCOPE_ARG, ARG_DIR_OUT, AT_MEM_L2, AT_MEM_L2, 0),
                TCArgInfo("unsigned char * __restrict__", "Output_2", ARG_SCOPE_ARG, ARG_DIR_OUT, AT_MEM_L2, AT_MEM_L2, 0),
                TCArgInfo("unsigned char * __restrict__", "Output_3", ARG_SCOPE_ARG, ARG_DIR_OUT, AT_MEM_L2, AT_MEM_L2, 0)
            ),
        /* Locals, allocated dynamically */
        CArgs(81,
            TCArgInfo("unsigned char * __restrict__", "S3_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S6_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S9_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S12_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S13_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S16_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S17_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S20_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S21_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S24_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S27_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S30_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S31_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S34_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S35_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S38_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S39_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S42_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S43_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S46_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S49_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S50_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S53_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S54_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S57_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S58_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S61_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S64_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S67_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S68_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S69_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S70_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S71_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S72_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S73_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S74_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S75_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S76_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S79_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S80_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S83_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S84_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S87_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S88_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S89_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S90_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S93_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S94_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S97_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S100_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S101_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S104_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S105_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S108_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S109_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S112_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S115_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S116_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S119_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S122_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S123_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S126_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S127_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S130_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S131_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S134_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S137_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S140_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S143_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S144_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S147_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S148_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S151_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S152_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S155_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S158_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S161_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S164_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S166_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S174_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0),
            TCArgInfo("unsigned char * __restrict__", "S182_Output", ARG_SCOPE_LOCAL, ARG_DIR_INOUT, AT_MEM_UNDEF, AT_MEM_UNDEF, 0)
        )
    );



    // Node S3_Conv_0_fusion inq 0.00<(u8-0.00)*0.00390625<1.00 weightsq chan<(u8-128.00)*chan<chan outq -2.86<(u8-24.00)*0.11898318<27.49 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S3_Conv_0_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "Input_1", 0),
            GNodeArg(GNA_IN, "Conv_0_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_0_conv_bias", 0),
            GNodeArg(GNA_OUT, "S3_Output", 0),
            GNodeArg(GNA_IN, "S3_Mul_scale", 0),
            GNodeArg(GNA_IN, "S3_Mul_shift", 0),
            GNodeArg(GNA_IN, "S3_Infos", 0)
        )
    );
    // Node S6_Conv_2_fusion inq -2.86<(u8-24.00)*0.11898318<27.49 weightsq chan<(u8-128.00)*chan<chan outq -8.83<(u8-23.00)*0.38372821<89.02 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S6_Conv_2_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S3_Output", 0),
            GNodeArg(GNA_IN, "Conv_2_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_1_conv_bias", 0),
            GNodeArg(GNA_OUT, "S6_Output", 0),
            GNodeArg(GNA_IN, "S6_Mul_scale", 0),
            GNodeArg(GNA_IN, "S6_Mul_shift", 0),
            GNodeArg(GNA_IN, "S6_Infos", 0)
        )
    );
    // Node S9_Conv_4_fusion inq -8.83<(u8-23.00)*0.38372821<89.02 weightsq chan<(u8-128.00)*chan<chan outq -8.27<(u8-70.00)*0.11812468<21.85 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S9_Conv_4_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S6_Output", 0),
            GNodeArg(GNA_IN, "Conv_4_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_2_conv_bias", 0),
            GNodeArg(GNA_OUT, "S9_Output", 0),
            GNodeArg(GNA_IN, "S9_Mul_scale", 0),
            GNodeArg(GNA_IN, "S9_Mul_shift", 0),
            GNodeArg(GNA_IN, "S9_Infos", 0)
        )
    );
    // Node S12_Conv_6_fusion inq -8.83<(u8-23.00)*0.38372821<89.02 weightsq chan<(u8-128.00)*chan<chan outq -8.27<(u8-88.00)*0.09397980<15.69 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S12_Conv_6_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S6_Output", 0),
            GNodeArg(GNA_IN, "Conv_6_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_3_conv_bias", 0),
            GNodeArg(GNA_OUT, "S12_Output", 0),
            GNodeArg(GNA_IN, "S12_Mul_scale", 0),
            GNodeArg(GNA_IN, "S12_Mul_shift", 0),
            GNodeArg(GNA_IN, "S12_Infos", 0)
        )
    );
    // Node Conv_6_fusion_qout0 inq -8.27<(u8-88.00)*0.09397980<15.69 outq -8.27<(u8-70.00)*0.11812468<21.85
    AddNode("S13_Conv_6_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S12_Output", 0),
            GNodeArg(GNA_OUT, "S13_Output", 0),
            GNodeArg(GNA_IN, "S13_Infos", 0)
        )
    );
    // Node S16_Conv_8_fusion inq -8.27<(u8-88.00)*0.09397980<15.69 weightsq chan<(u8-128.00)*chan<chan outq -2.26<(u8-33.00)*0.06838620<15.18 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S16_Conv_8_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S12_Output", 0),
            GNodeArg(GNA_IN, "Conv_8_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_4_conv_bias", 0),
            GNodeArg(GNA_OUT, "S16_Output", 0),
            GNodeArg(GNA_IN, "S16_Mul_scale", 0),
            GNodeArg(GNA_IN, "S16_Mul_shift", 0),
            GNodeArg(GNA_IN, "S16_Infos", 0)
        )
    );
    // Node Conv_8_fusion_qout0 inq -2.26<(u8-33.00)*0.06838620<15.18 outq -8.27<(u8-70.00)*0.11812468<21.85
    AddNode("S17_Conv_8_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S16_Output", 0),
            GNodeArg(GNA_OUT, "S17_Output", 0),
            GNodeArg(GNA_IN, "S17_Infos", 0)
        )
    );
    // Node S20_Conv_10_fusion inq -2.26<(u8-33.00)*0.06838620<15.18 weightsq chan<(u8-128.00)*chan<chan outq -8.27<(u8-70.00)*0.11812468<21.85 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S20_Conv_10_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S16_Output", 0),
            GNodeArg(GNA_IN, "Conv_10_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_5_conv_bias", 0),
            GNodeArg(GNA_OUT, "S20_Output", 0),
            GNodeArg(GNA_IN, "S20_Mul_scale", 0),
            GNodeArg(GNA_IN, "S20_Mul_shift", 0),
            GNodeArg(GNA_IN, "S20_Infos", 0)
        )
    );
    // Node Concat_12 inq -8.27<(u8-70.00)*0.11812468<21.85 outq -8.27<(u8-70.00)*0.11812468<21.85
    AddNode("S21_Concat_12",
        Bindings(5,
            GNodeArg(GNA_IN, "S20_Output", 0),
            GNodeArg(GNA_IN, "S17_Output", 0),
            GNodeArg(GNA_IN, "S13_Output", 0),
            GNodeArg(GNA_IN, "S9_Output", 0),
            GNodeArg(GNA_OUT, "S21_Output", 0)
        )
    );
    // Node S24_Conv_13_fusion inq -8.27<(u8-70.00)*0.11812468<21.85 weightsq chan<(u8-128.00)*chan<chan outq -3.04<(u8-49.00)*0.06207416<12.79 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S24_Conv_13_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S21_Output", 0),
            GNodeArg(GNA_IN, "Conv_13_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_7_conv_bias", 0),
            GNodeArg(GNA_OUT, "S24_Output", 0),
            GNodeArg(GNA_IN, "S24_Mul_scale", 0),
            GNodeArg(GNA_IN, "S24_Mul_shift", 0),
            GNodeArg(GNA_IN, "S24_Infos", 0)
        )
    );
    // Node S27_Conv_16_fusion inq -3.04<(u8-49.00)*0.06207416<12.79 weightsq chan<(u8-128.00)*chan<chan outq -1.34<(u8-21.00)*0.06394553<14.96 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S27_Conv_16_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S24_Output", 0),
            GNodeArg(GNA_IN, "Conv_16_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_9_conv_bias", 0),
            GNodeArg(GNA_OUT, "S27_Output", 0),
            GNodeArg(GNA_IN, "S27_Mul_scale", 0),
            GNodeArg(GNA_IN, "S27_Mul_shift", 0),
            GNodeArg(GNA_IN, "S27_Infos", 0)
        )
    );
    // Node S30_Conv_18_fusion inq -3.04<(u8-49.00)*0.06207416<12.79 weightsq chan<(u8-128.00)*chan<chan outq -1.08<(u8-28.00)*0.03853612<8.75 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S30_Conv_18_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S24_Output", 0),
            GNodeArg(GNA_IN, "Conv_18_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_10_conv_bias", 0),
            GNodeArg(GNA_OUT, "S30_Output", 0),
            GNodeArg(GNA_IN, "S30_Mul_scale", 0),
            GNodeArg(GNA_IN, "S30_Mul_shift", 0),
            GNodeArg(GNA_IN, "S30_Infos", 0)
        )
    );
    // Node Conv_18_fusion_qout0 inq -1.08<(u8-28.00)*0.03853612<8.75 outq -1.34<(u8-21.00)*0.06394553<14.96
    AddNode("S31_Conv_18_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S30_Output", 0),
            GNodeArg(GNA_OUT, "S31_Output", 0),
            GNodeArg(GNA_IN, "S31_Infos", 0)
        )
    );
    // Node S34_Conv_20_fusion inq -1.08<(u8-28.00)*0.03853612<8.75 weightsq chan<(u8-128.00)*chan<chan outq -1.13<(u8-26.00)*0.04363307<9.99 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S34_Conv_20_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S30_Output", 0),
            GNodeArg(GNA_IN, "Conv_20_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_11_conv_bias", 0),
            GNodeArg(GNA_OUT, "S34_Output", 0),
            GNodeArg(GNA_IN, "S34_Mul_scale", 0),
            GNodeArg(GNA_IN, "S34_Mul_shift", 0),
            GNodeArg(GNA_IN, "S34_Infos", 0)
        )
    );
    // Node Conv_20_fusion_qout0 inq -1.13<(u8-26.00)*0.04363307<9.99 outq -1.34<(u8-21.00)*0.06394553<14.96
    AddNode("S35_Conv_20_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S34_Output", 0),
            GNodeArg(GNA_OUT, "S35_Output", 0),
            GNodeArg(GNA_IN, "S35_Infos", 0)
        )
    );
    // Node S38_Conv_22_fusion inq -1.13<(u8-26.00)*0.04363307<9.99 weightsq chan<(u8-128.00)*chan<chan outq -1.34<(u8-21.00)*0.06394553<14.96 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S38_Conv_22_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S34_Output", 0),
            GNodeArg(GNA_IN, "Conv_22_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_12_conv_bias", 0),
            GNodeArg(GNA_OUT, "S38_Output", 0),
            GNodeArg(GNA_IN, "S38_Mul_scale", 0),
            GNodeArg(GNA_IN, "S38_Mul_shift", 0),
            GNodeArg(GNA_IN, "S38_Infos", 0)
        )
    );
    // Node Concat_24 inq -1.34<(u8-21.00)*0.06394553<14.96 outq -1.34<(u8-21.00)*0.06394553<14.96
    AddNode("S39_Concat_24",
        Bindings(5,
            GNodeArg(GNA_IN, "S38_Output", 0),
            GNodeArg(GNA_IN, "S35_Output", 0),
            GNodeArg(GNA_IN, "S31_Output", 0),
            GNodeArg(GNA_IN, "S27_Output", 0),
            GNodeArg(GNA_OUT, "S39_Output", 0)
        )
    );
    // Node S42_Conv_25_fusion inq -1.34<(u8-21.00)*0.06394553<14.96 weightsq chan<(u8-128.00)*chan<chan outq -1.28<(u8-26.00)*0.04904304<11.23 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S42_Conv_25_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S39_Output", 0),
            GNodeArg(GNA_IN, "Conv_25_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_14_conv_bias", 0),
            GNodeArg(GNA_OUT, "S42_Output", 0),
            GNodeArg(GNA_IN, "S42_Mul_scale", 0),
            GNodeArg(GNA_IN, "S42_Mul_shift", 0),
            GNodeArg(GNA_IN, "S42_Infos", 0)
        )
    );
    // Node MaxPool_27 inq -1.28<(u8-26.00)*0.04904304<11.23 outq -1.28<(u8-26.00)*0.04904304<11.23
    AddNode("S43_MaxPool_27",
        Bindings(3,
            GNodeArg(GNA_IN, "S42_Output", 0),
            GNodeArg(GNA_OUT, "S43_Output", 0),
            GNodeArg(GNA_IN, "S43_Infos", 0)
        )
    );
    // Node S46_Conv_28_fusion inq -1.28<(u8-26.00)*0.04904304<11.23 weightsq chan<(u8-128.00)*chan<chan outq -1.23<(u8-25.00)*0.04937875<11.36 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S46_Conv_28_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S43_Output", 0),
            GNodeArg(GNA_IN, "Conv_28_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_16_conv_bias", 0),
            GNodeArg(GNA_OUT, "S46_Output", 0),
            GNodeArg(GNA_IN, "S46_Mul_scale", 0),
            GNodeArg(GNA_IN, "S46_Mul_shift", 0),
            GNodeArg(GNA_IN, "S46_Infos", 0)
        )
    );
    // Node S49_Conv_30_fusion inq -1.28<(u8-26.00)*0.04904304<11.23 weightsq chan<(u8-128.00)*chan<chan outq -0.95<(u8-20.00)*0.04738500<11.14 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S49_Conv_30_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S43_Output", 0),
            GNodeArg(GNA_IN, "Conv_30_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_17_conv_bias", 0),
            GNodeArg(GNA_OUT, "S49_Output", 0),
            GNodeArg(GNA_IN, "S49_Mul_scale", 0),
            GNodeArg(GNA_IN, "S49_Mul_shift", 0),
            GNodeArg(GNA_IN, "S49_Infos", 0)
        )
    );
    // Node Conv_30_fusion_qout0 inq -0.95<(u8-20.00)*0.04738500<11.14 outq -1.23<(u8-25.00)*0.04937875<11.36
    AddNode("S50_Conv_30_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S49_Output", 0),
            GNodeArg(GNA_OUT, "S50_Output", 0),
            GNodeArg(GNA_IN, "S50_Infos", 0)
        )
    );
    // Node S53_Conv_32_fusion inq -0.95<(u8-20.00)*0.04738500<11.14 weightsq chan<(u8-128.00)*chan<chan outq -0.96<(u8-28.00)*0.03412035<7.75 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S53_Conv_32_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S49_Output", 0),
            GNodeArg(GNA_IN, "Conv_32_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_18_conv_bias", 0),
            GNodeArg(GNA_OUT, "S53_Output", 0),
            GNodeArg(GNA_IN, "S53_Mul_scale", 0),
            GNodeArg(GNA_IN, "S53_Mul_shift", 0),
            GNodeArg(GNA_IN, "S53_Infos", 0)
        )
    );
    // Node Conv_32_fusion_qout0 inq -0.96<(u8-28.00)*0.03412035<7.75 outq -1.23<(u8-25.00)*0.04937875<11.36
    AddNode("S54_Conv_32_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S53_Output", 0),
            GNodeArg(GNA_OUT, "S54_Output", 0),
            GNodeArg(GNA_IN, "S54_Infos", 0)
        )
    );
    // Node S57_Conv_34_fusion inq -0.96<(u8-28.00)*0.03412035<7.75 weightsq chan<(u8-128.00)*chan<chan outq -1.23<(u8-25.00)*0.04937875<11.36 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S57_Conv_34_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S53_Output", 0),
            GNodeArg(GNA_IN, "Conv_34_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_19_conv_bias", 0),
            GNodeArg(GNA_OUT, "S57_Output", 0),
            GNodeArg(GNA_IN, "S57_Mul_scale", 0),
            GNodeArg(GNA_IN, "S57_Mul_shift", 0),
            GNodeArg(GNA_IN, "S57_Infos", 0)
        )
    );
    // Node Concat_36 inq -1.23<(u8-25.00)*0.04937875<11.36 outq -1.23<(u8-25.00)*0.04937875<11.36
    AddNode("S58_Concat_36",
        Bindings(5,
            GNodeArg(GNA_IN, "S57_Output", 0),
            GNodeArg(GNA_IN, "S54_Output", 0),
            GNodeArg(GNA_IN, "S50_Output", 0),
            GNodeArg(GNA_IN, "S46_Output", 0),
            GNodeArg(GNA_OUT, "S58_Output", 0)
        )
    );
    // Node S61_Conv_37_fusion inq -1.23<(u8-25.00)*0.04937875<11.36 weightsq chan<(u8-128.00)*chan<chan outq -0.64<(u8-15.00)*0.04292970<10.30 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S61_Conv_37_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S58_Output", 0),
            GNodeArg(GNA_IN, "Conv_37_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_21_conv_bias", 0),
            GNodeArg(GNA_OUT, "S61_Output", 0),
            GNodeArg(GNA_IN, "S61_Mul_scale", 0),
            GNodeArg(GNA_IN, "S61_Mul_shift", 0),
            GNodeArg(GNA_IN, "S61_Infos", 0)
        )
    );
    // Node S64_Conv_39_fusion inq -0.64<(u8-15.00)*0.04292970<10.30 weightsq chan<(u8-128.00)*chan<chan outq -0.81<(u8-26.00)*0.03104732<7.11 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S64_Conv_39_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S61_Output", 0),
            GNodeArg(GNA_IN, "Conv_39_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_22_conv_bias", 0),
            GNodeArg(GNA_OUT, "S64_Output", 0),
            GNodeArg(GNA_IN, "S64_Mul_scale", 0),
            GNodeArg(GNA_IN, "S64_Mul_shift", 0),
            GNodeArg(GNA_IN, "S64_Infos", 0)
        )
    );
    // Node S67_Conv_41_fusion inq -0.64<(u8-15.00)*0.04292970<10.30 weightsq chan<(u8-128.00)*chan<chan outq -0.92<(u8-35.00)*0.02630997<5.79 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S67_Conv_41_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S61_Output", 0),
            GNodeArg(GNA_IN, "Conv_41_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_23_conv_bias", 0),
            GNodeArg(GNA_OUT, "S67_Output", 0),
            GNodeArg(GNA_IN, "S67_Mul_scale", 0),
            GNodeArg(GNA_IN, "S67_Mul_shift", 0),
            GNodeArg(GNA_IN, "S67_Infos", 0)
        )
    );
    // Node Conv_41_fusion_qout0 inq -0.92<(u8-35.00)*0.02630997<5.79 outq -5.83<(u8-128.00)*0.04551879<5.78 forced
    AddNode("S68_Conv_41_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S67_Output", 0),
            GNodeArg(GNA_OUT, "S68_Output", 0),
            GNodeArg(GNA_IN, "S68_Infos", 0)
        )
    );
    // Node MaxPool_43 inq -5.83<(u8-128.00)*0.04551879<5.78 forced outq -5.83<(u8-128.00)*0.04551879<5.78 forced
    AddNode("S69_MaxPool_43",
        Bindings(3,
            GNodeArg(GNA_IN, "S68_Output", 0),
            GNodeArg(GNA_OUT, "S69_Output", 0),
            GNodeArg(GNA_IN, "S69_Infos", 0)
        )
    );
    // Node MaxPool_43_qout0 inq -5.83<(u8-128.00)*0.04551879<5.78 forced outq -5.83<(u8-128.00)*0.04554744<5.78
    AddNode("S70_MaxPool_43_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S69_Output", 0),
            GNodeArg(GNA_OUT, "S70_Output", 0),
            GNodeArg(GNA_IN, "S70_Infos", 0)
        )
    );
    // Node MaxPool_44 inq -5.83<(u8-128.00)*0.04551879<5.78 forced outq -5.83<(u8-128.00)*0.04551879<5.78 forced
    AddNode("S71_MaxPool_44",
        Bindings(3,
            GNodeArg(GNA_IN, "S68_Output", 0),
            GNodeArg(GNA_OUT, "S71_Output", 0),
            GNodeArg(GNA_IN, "S71_Infos", 0)
        )
    );
    // Node MaxPool_44_qout0 inq -5.83<(u8-128.00)*0.04551879<5.78 forced outq -5.83<(u8-128.00)*0.04554744<5.78
    AddNode("S72_MaxPool_44_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S71_Output", 0),
            GNodeArg(GNA_OUT, "S72_Output", 0),
            GNodeArg(GNA_IN, "S72_Infos", 0)
        )
    );
    // Node MaxPool_45 inq -5.83<(u8-128.00)*0.04551879<5.78 forced outq -5.83<(u8-128.00)*0.04551879<5.78 forced
    AddNode("S73_MaxPool_45",
        Bindings(3,
            GNodeArg(GNA_IN, "S68_Output", 0),
            GNodeArg(GNA_OUT, "S73_Output", 0),
            GNodeArg(GNA_IN, "S73_Infos", 0)
        )
    );
    // Node MaxPool_45_qout0 inq -5.83<(u8-128.00)*0.04551879<5.78 forced outq -5.83<(u8-128.00)*0.04554744<5.78
    AddNode("S74_MaxPool_45_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S73_Output", 0),
            GNodeArg(GNA_OUT, "S74_Output", 0),
            GNodeArg(GNA_IN, "S74_Infos", 0)
        )
    );
    // Node Conv_41_fusion_qout0_0 inq -0.92<(u8-35.00)*0.02630997<5.79 outq -5.83<(u8-128.00)*0.04554744<5.78
    AddNode("S75_Conv_41_fusion_qout0_0",
        Bindings(3,
            GNodeArg(GNA_IN, "S67_Output", 0),
            GNodeArg(GNA_OUT, "S75_Output", 0),
            GNodeArg(GNA_IN, "S75_Infos", 0)
        )
    );
    // Node Concat_46 inq -5.83<(u8-128.00)*0.04554744<5.78 outq -5.83<(u8-128.00)*0.04554744<5.78
    AddNode("S76_Concat_46",
        Bindings(5,
            GNodeArg(GNA_IN, "S74_Output", 0),
            GNodeArg(GNA_IN, "S72_Output", 0),
            GNodeArg(GNA_IN, "S70_Output", 0),
            GNodeArg(GNA_IN, "S75_Output", 0),
            GNodeArg(GNA_OUT, "S76_Output", 0)
        )
    );
    // Node S79_Conv_47_fusion inq -5.83<(u8-128.00)*0.04554744<5.78 weightsq chan<(u8-128.00)*chan<chan outq -0.81<(u8-26.00)*0.03104732<7.11 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S79_Conv_47_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S76_Output", 0),
            GNodeArg(GNA_IN, "Conv_47_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_28_conv_bias", 0),
            GNodeArg(GNA_OUT, "S79_Output", 0),
            GNodeArg(GNA_IN, "S79_Mul_scale", 0),
            GNodeArg(GNA_IN, "S79_Mul_shift", 0),
            GNodeArg(GNA_IN, "S79_Infos", 0)
        )
    );
    // Node Concat_49 inq -0.81<(u8-26.00)*0.03104732<7.11 outq -0.81<(u8-26.00)*0.03104732<7.11
    AddNode("S80_Concat_49",
        Bindings(3,
            GNodeArg(GNA_IN, "S79_Output", 0),
            GNodeArg(GNA_IN, "S64_Output", 0),
            GNodeArg(GNA_OUT, "S80_Output", 0)
        )
    );
    // Node S83_Conv_50_fusion inq -0.81<(u8-26.00)*0.03104732<7.11 weightsq chan<(u8-128.00)*chan<chan outq -0.90<(u8-41.00)*0.02187241<4.68 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S83_Conv_50_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S80_Output", 0),
            GNodeArg(GNA_IN, "Conv_50_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_30_conv_bias", 0),
            GNodeArg(GNA_OUT, "S83_Output", 0),
            GNodeArg(GNA_IN, "S83_Mul_scale", 0),
            GNodeArg(GNA_IN, "S83_Mul_shift", 0),
            GNodeArg(GNA_IN, "S83_Infos", 0)
        )
    );
    // Node Conv_50_fusion_qout0 inq -0.90<(u8-41.00)*0.02187241<4.68 outq -1.74<(u8-44.00)*0.03957178<8.35
    AddNode("S84_Conv_50_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S83_Output", 0),
            GNodeArg(GNA_OUT, "S84_Output", 0),
            GNodeArg(GNA_IN, "S84_Infos", 0)
        )
    );
    // Node S87_Conv_52_fusion inq -0.90<(u8-41.00)*0.02187241<4.68 weightsq chan<(u8-128.00)*chan<chan outq -0.44<(u8-13.00)*0.03382044<8.18 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S87_Conv_52_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S83_Output", 0),
            GNodeArg(GNA_IN, "Conv_52_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_31_conv_bias", 0),
            GNodeArg(GNA_OUT, "S87_Output", 0),
            GNodeArg(GNA_IN, "S87_Mul_scale", 0),
            GNodeArg(GNA_IN, "S87_Mul_shift", 0),
            GNodeArg(GNA_IN, "S87_Infos", 0)
        )
    );
    // Node Conv_52_fusion_trans_out0 inq -0.44<(u8-13.00)*0.03382044<8.18 outq -0.44<(u8-13.00)*0.03382044<8.18
    AddNode("S88_Conv_52_fusion_trans_out0",
        Bindings(2,
            GNodeArg(GNA_IN, "S87_Output", 0),
            GNodeArg(GNA_OUT, "S88_Output", 0)
        )
    );
    // Node Resize_55 inq -0.44<(u8-13.00)*0.03382044<8.18 outq -0.44<(u8-13.00)*0.03382044<8.18
    AddNode("S89_Resize_55",
        Bindings(2,
            GNodeArg(GNA_IN, "S88_Output", 0),
            GNodeArg(GNA_OUT, "S89_Output", 0)
        )
    );
    // Node Resize_55_trans inq -0.44<(u8-13.00)*0.03382044<8.18 outq -0.44<(u8-13.00)*0.03382044<8.18
    AddNode("S90_Resize_55_trans",
        Bindings(2,
            GNodeArg(GNA_IN, "S89_Output", 0),
            GNodeArg(GNA_OUT, "S90_Output", 0)
        )
    );
    // Node S93_Conv_56_fusion inq -1.28<(u8-26.00)*0.04904304<11.23 weightsq chan<(u8-128.00)*chan<chan outq -0.44<(u8-13.00)*0.03382044<8.18 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S93_Conv_56_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S42_Output", 0),
            GNodeArg(GNA_IN, "Conv_56_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_33_conv_bias", 0),
            GNodeArg(GNA_OUT, "S93_Output", 0),
            GNodeArg(GNA_IN, "S93_Mul_scale", 0),
            GNodeArg(GNA_IN, "S93_Mul_shift", 0),
            GNodeArg(GNA_IN, "S93_Infos", 0)
        )
    );
    // Node Concat_58 inq -0.44<(u8-13.00)*0.03382044<8.18 outq -0.44<(u8-13.00)*0.03382044<8.18
    AddNode("S94_Concat_58",
        Bindings(3,
            GNodeArg(GNA_IN, "S93_Output", 0),
            GNodeArg(GNA_IN, "S90_Output", 0),
            GNodeArg(GNA_OUT, "S94_Output", 0)
        )
    );
    // Node S97_Conv_59_fusion inq -0.44<(u8-13.00)*0.03382044<8.18 weightsq chan<(u8-128.00)*chan<chan outq -1.23<(u8-30.00)*0.04083362<9.19 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S97_Conv_59_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S94_Output", 0),
            GNodeArg(GNA_IN, "Conv_59_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_35_conv_bias", 0),
            GNodeArg(GNA_OUT, "S97_Output", 0),
            GNodeArg(GNA_IN, "S97_Mul_scale", 0),
            GNodeArg(GNA_IN, "S97_Mul_shift", 0),
            GNodeArg(GNA_IN, "S97_Infos", 0)
        )
    );
    // Node S100_Conv_61_fusion inq -0.44<(u8-13.00)*0.03382044<8.18 weightsq chan<(u8-128.00)*chan<chan outq -0.48<(u8-22.00)*0.02179341<5.08 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S100_Conv_61_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S94_Output", 0),
            GNodeArg(GNA_IN, "Conv_61_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_36_conv_bias", 0),
            GNodeArg(GNA_OUT, "S100_Output", 0),
            GNodeArg(GNA_IN, "S100_Mul_scale", 0),
            GNodeArg(GNA_IN, "S100_Mul_shift", 0),
            GNodeArg(GNA_IN, "S100_Infos", 0)
        )
    );
    // Node Conv_61_fusion_qout0 inq -0.48<(u8-22.00)*0.02179341<5.08 outq -1.23<(u8-30.00)*0.04083362<9.19
    AddNode("S101_Conv_61_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S100_Output", 0),
            GNodeArg(GNA_OUT, "S101_Output", 0),
            GNodeArg(GNA_IN, "S101_Infos", 0)
        )
    );
    // Node S104_Conv_63_fusion inq -0.48<(u8-22.00)*0.02179341<5.08 weightsq chan<(u8-128.00)*chan<chan outq -0.87<(u8-28.00)*0.03115593<7.07 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S104_Conv_63_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S100_Output", 0),
            GNodeArg(GNA_IN, "Conv_63_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_37_conv_bias", 0),
            GNodeArg(GNA_OUT, "S104_Output", 0),
            GNodeArg(GNA_IN, "S104_Mul_scale", 0),
            GNodeArg(GNA_IN, "S104_Mul_shift", 0),
            GNodeArg(GNA_IN, "S104_Infos", 0)
        )
    );
    // Node Conv_63_fusion_qout0 inq -0.87<(u8-28.00)*0.03115593<7.07 outq -1.23<(u8-30.00)*0.04083362<9.19
    AddNode("S105_Conv_63_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S104_Output", 0),
            GNodeArg(GNA_OUT, "S105_Output", 0),
            GNodeArg(GNA_IN, "S105_Infos", 0)
        )
    );
    // Node S108_Conv_65_fusion inq -0.87<(u8-28.00)*0.03115593<7.07 weightsq chan<(u8-128.00)*chan<chan outq -1.23<(u8-30.00)*0.04083362<9.19 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S108_Conv_65_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S104_Output", 0),
            GNodeArg(GNA_IN, "Conv_65_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_38_conv_bias", 0),
            GNodeArg(GNA_OUT, "S108_Output", 0),
            GNodeArg(GNA_IN, "S108_Mul_scale", 0),
            GNodeArg(GNA_IN, "S108_Mul_shift", 0),
            GNodeArg(GNA_IN, "S108_Infos", 0)
        )
    );
    // Node Concat_67 inq -1.23<(u8-30.00)*0.04083362<9.19 outq -1.23<(u8-30.00)*0.04083362<9.19
    AddNode("S109_Concat_67",
        Bindings(5,
            GNodeArg(GNA_IN, "S108_Output", 0),
            GNodeArg(GNA_IN, "S105_Output", 0),
            GNodeArg(GNA_IN, "S101_Output", 0),
            GNodeArg(GNA_IN, "S97_Output", 0),
            GNodeArg(GNA_OUT, "S109_Output", 0)
        )
    );
    // Node S112_Conv_68_fusion inq -1.23<(u8-30.00)*0.04083362<9.19 weightsq chan<(u8-128.00)*chan<chan outq -1.19<(u8-26.00)*0.04575756<10.48 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S112_Conv_68_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S109_Output", 0),
            GNodeArg(GNA_IN, "Conv_68_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_40_conv_bias", 0),
            GNodeArg(GNA_OUT, "S112_Output", 0),
            GNodeArg(GNA_IN, "S112_Mul_scale", 0),
            GNodeArg(GNA_IN, "S112_Mul_shift", 0),
            GNodeArg(GNA_IN, "S112_Infos", 0)
        )
    );
    // Node S115_Conv_70_fusion inq -1.19<(u8-26.00)*0.04575756<10.48 weightsq chan<(u8-128.00)*chan<chan outq -1.74<(u8-44.00)*0.03957178<8.35 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S115_Conv_70_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S112_Output", 0),
            GNodeArg(GNA_IN, "Conv_70_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_41_conv_bias", 0),
            GNodeArg(GNA_OUT, "S115_Output", 0),
            GNodeArg(GNA_IN, "S115_Mul_scale", 0),
            GNodeArg(GNA_IN, "S115_Mul_shift", 0),
            GNodeArg(GNA_IN, "S115_Infos", 0)
        )
    );
    // Node Concat_72 inq -1.74<(u8-44.00)*0.03957178<8.35 outq -1.74<(u8-44.00)*0.03957178<8.35
    AddNode("S116_Concat_72",
        Bindings(3,
            GNodeArg(GNA_IN, "S115_Output", 0),
            GNodeArg(GNA_IN, "S84_Output", 0),
            GNodeArg(GNA_OUT, "S116_Output", 0)
        )
    );
    // Node S119_Conv_73_fusion inq -1.74<(u8-44.00)*0.03957178<8.35 weightsq chan<(u8-128.00)*chan<chan outq -0.91<(u8-22.00)*0.04143909<9.66 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S119_Conv_73_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S116_Output", 0),
            GNodeArg(GNA_IN, "Conv_73_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_43_conv_bias", 0),
            GNodeArg(GNA_OUT, "S119_Output", 0),
            GNodeArg(GNA_IN, "S119_Mul_scale", 0),
            GNodeArg(GNA_IN, "S119_Mul_shift", 0),
            GNodeArg(GNA_IN, "S119_Infos", 0)
        )
    );
    // Node S122_Conv_75_fusion inq -1.74<(u8-44.00)*0.03957178<8.35 weightsq chan<(u8-128.00)*chan<chan outq -0.73<(u8-33.00)*0.02204587<4.89 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S122_Conv_75_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S116_Output", 0),
            GNodeArg(GNA_IN, "Conv_75_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_44_conv_bias", 0),
            GNodeArg(GNA_OUT, "S122_Output", 0),
            GNodeArg(GNA_IN, "S122_Mul_scale", 0),
            GNodeArg(GNA_IN, "S122_Mul_shift", 0),
            GNodeArg(GNA_IN, "S122_Infos", 0)
        )
    );
    // Node Conv_75_fusion_qout0 inq -0.73<(u8-33.00)*0.02204587<4.89 outq -0.91<(u8-22.00)*0.04143909<9.66
    AddNode("S123_Conv_75_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S122_Output", 0),
            GNodeArg(GNA_OUT, "S123_Output", 0),
            GNodeArg(GNA_IN, "S123_Infos", 0)
        )
    );
    // Node S126_Conv_77_fusion inq -0.73<(u8-33.00)*0.02204587<4.89 weightsq chan<(u8-128.00)*chan<chan outq -0.48<(u8-20.00)*0.02395016<5.63 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S126_Conv_77_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S122_Output", 0),
            GNodeArg(GNA_IN, "Conv_77_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_45_conv_bias", 0),
            GNodeArg(GNA_OUT, "S126_Output", 0),
            GNodeArg(GNA_IN, "S126_Mul_scale", 0),
            GNodeArg(GNA_IN, "S126_Mul_shift", 0),
            GNodeArg(GNA_IN, "S126_Infos", 0)
        )
    );
    // Node Conv_77_fusion_qout0 inq -0.48<(u8-20.00)*0.02395016<5.63 outq -0.91<(u8-22.00)*0.04143909<9.66
    AddNode("S127_Conv_77_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S126_Output", 0),
            GNodeArg(GNA_OUT, "S127_Output", 0),
            GNodeArg(GNA_IN, "S127_Infos", 0)
        )
    );
    // Node S130_Conv_79_fusion inq -0.48<(u8-20.00)*0.02395016<5.63 weightsq chan<(u8-128.00)*chan<chan outq -0.91<(u8-22.00)*0.04143909<9.66 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S130_Conv_79_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S126_Output", 0),
            GNodeArg(GNA_IN, "Conv_79_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_46_conv_bias", 0),
            GNodeArg(GNA_OUT, "S130_Output", 0),
            GNodeArg(GNA_IN, "S130_Mul_scale", 0),
            GNodeArg(GNA_IN, "S130_Mul_shift", 0),
            GNodeArg(GNA_IN, "S130_Infos", 0)
        )
    );
    // Node Concat_81 inq -0.91<(u8-22.00)*0.04143909<9.66 outq -0.91<(u8-22.00)*0.04143909<9.66
    AddNode("S131_Concat_81",
        Bindings(5,
            GNodeArg(GNA_IN, "S130_Output", 0),
            GNodeArg(GNA_IN, "S127_Output", 0),
            GNodeArg(GNA_IN, "S123_Output", 0),
            GNodeArg(GNA_IN, "S119_Output", 0),
            GNodeArg(GNA_OUT, "S131_Output", 0)
        )
    );
    // Node S134_Conv_82_fusion inq -0.91<(u8-22.00)*0.04143909<9.66 weightsq chan<(u8-128.00)*chan<chan outq -0.98<(u8-27.00)*0.03618813<8.25 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S134_Conv_82_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S131_Output", 0),
            GNodeArg(GNA_IN, "Conv_82_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_48_conv_bias", 0),
            GNodeArg(GNA_OUT, "S134_Output", 0),
            GNodeArg(GNA_IN, "S134_Mul_scale", 0),
            GNodeArg(GNA_IN, "S134_Mul_shift", 0),
            GNodeArg(GNA_IN, "S134_Infos", 0)
        )
    );
    // Node S137_Conv_84_fusion inq -0.98<(u8-27.00)*0.03618813<8.25 weightsq chan<(u8-128.00)*chan<chan outq -0.67<(u8-25.00)*0.02699120<6.21 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S137_Conv_84_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S134_Output", 0),
            GNodeArg(GNA_IN, "Conv_84_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_49_conv_bias", 0),
            GNodeArg(GNA_OUT, "S137_Output", 0),
            GNodeArg(GNA_IN, "S137_Mul_scale", 0),
            GNodeArg(GNA_IN, "S137_Mul_shift", 0),
            GNodeArg(GNA_IN, "S137_Infos", 0)
        )
    );
    // Node S140_Conv_86_fusion inq -0.67<(u8-25.00)*0.02699120<6.21 weightsq chan<(u8-128.00)*chan<chan outq -1.11<(u8-45.00)*0.02465676<5.18 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S140_Conv_86_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S137_Output", 0),
            GNodeArg(GNA_IN, "Conv_86_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_50_conv_bias", 0),
            GNodeArg(GNA_OUT, "S140_Output", 0),
            GNodeArg(GNA_IN, "S140_Mul_scale", 0),
            GNodeArg(GNA_IN, "S140_Mul_shift", 0),
            GNodeArg(GNA_IN, "S140_Infos", 0)
        )
    );
    // Node S143_Conv_88_fusion inq -0.67<(u8-25.00)*0.02699120<6.21 weightsq chan<(u8-128.00)*chan<chan outq -0.67<(u8-35.00)*0.01927916<4.24 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S143_Conv_88_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S137_Output", 0),
            GNodeArg(GNA_IN, "Conv_88_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_51_conv_bias", 0),
            GNodeArg(GNA_OUT, "S143_Output", 0),
            GNodeArg(GNA_IN, "S143_Mul_scale", 0),
            GNodeArg(GNA_IN, "S143_Mul_shift", 0),
            GNodeArg(GNA_IN, "S143_Infos", 0)
        )
    );
    // Node Conv_88_fusion_qout0 inq -0.67<(u8-35.00)*0.01927916<4.24 outq -1.11<(u8-45.00)*0.02465676<5.18
    AddNode("S144_Conv_88_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S143_Output", 0),
            GNodeArg(GNA_OUT, "S144_Output", 0),
            GNodeArg(GNA_IN, "S144_Infos", 0)
        )
    );
    // Node S147_Conv_90_fusion inq -0.67<(u8-35.00)*0.01927916<4.24 weightsq chan<(u8-128.00)*chan<chan outq -0.54<(u8-24.00)*0.02236786<5.17 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S147_Conv_90_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S143_Output", 0),
            GNodeArg(GNA_IN, "Conv_90_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_52_conv_bias", 0),
            GNodeArg(GNA_OUT, "S147_Output", 0),
            GNodeArg(GNA_IN, "S147_Mul_scale", 0),
            GNodeArg(GNA_IN, "S147_Mul_shift", 0),
            GNodeArg(GNA_IN, "S147_Infos", 0)
        )
    );
    // Node Conv_90_fusion_qout0 inq -0.54<(u8-24.00)*0.02236786<5.17 outq -1.11<(u8-45.00)*0.02465676<5.18
    AddNode("S148_Conv_90_fusion_qout0",
        Bindings(3,
            GNodeArg(GNA_IN, "S147_Output", 0),
            GNodeArg(GNA_OUT, "S148_Output", 0),
            GNodeArg(GNA_IN, "S148_Infos", 0)
        )
    );
    // Node S151_Conv_92_fusion inq -0.54<(u8-24.00)*0.02236786<5.17 weightsq chan<(u8-128.00)*chan<chan outq -1.11<(u8-45.00)*0.02465676<5.18 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S151_Conv_92_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S147_Output", 0),
            GNodeArg(GNA_IN, "Conv_92_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_53_conv_bias", 0),
            GNodeArg(GNA_OUT, "S151_Output", 0),
            GNodeArg(GNA_IN, "S151_Mul_scale", 0),
            GNodeArg(GNA_IN, "S151_Mul_shift", 0),
            GNodeArg(GNA_IN, "S151_Infos", 0)
        )
    );
    // Node Concat_94 inq -1.11<(u8-45.00)*0.02465676<5.18 outq -1.11<(u8-45.00)*0.02465676<5.18
    AddNode("S152_Concat_94",
        Bindings(5,
            GNodeArg(GNA_IN, "S151_Output", 0),
            GNodeArg(GNA_IN, "S148_Output", 0),
            GNodeArg(GNA_IN, "S144_Output", 0),
            GNodeArg(GNA_IN, "S140_Output", 0),
            GNodeArg(GNA_OUT, "S152_Output", 0)
        )
    );
    // Node S155_Conv_95_fusion inq -1.11<(u8-45.00)*0.02465676<5.18 weightsq chan<(u8-128.00)*chan<chan outq -0.60<(u8-25.00)*0.02392652<5.50 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S155_Conv_95_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S152_Output", 0),
            GNodeArg(GNA_IN, "Conv_95_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_55_conv_bias", 0),
            GNodeArg(GNA_OUT, "S155_Output", 0),
            GNodeArg(GNA_IN, "S155_Mul_scale", 0),
            GNodeArg(GNA_IN, "S155_Mul_shift", 0),
            GNodeArg(GNA_IN, "S155_Infos", 0)
        )
    );
    // Node S158_Conv_97_fusion inq -1.19<(u8-26.00)*0.04575756<10.48 weightsq chan<(u8-128.00)*chan<chan outq -4.15<(u8-39.00)*0.10651957<23.01 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S158_Conv_97_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S112_Output", 0),
            GNodeArg(GNA_IN, "Conv_97_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_56_conv_bias", 0),
            GNodeArg(GNA_OUT, "S158_Output", 0),
            GNodeArg(GNA_IN, "S158_Mul_scale", 0),
            GNodeArg(GNA_IN, "S158_Mul_shift", 0),
            GNodeArg(GNA_IN, "S158_Infos", 0)
        )
    );
    // Node S161_Conv_99_fusion inq -0.98<(u8-27.00)*0.03618813<8.25 weightsq chan<(u8-128.00)*chan<chan outq -3.12<(u8-31.00)*0.10052356<22.52 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S161_Conv_99_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S134_Output", 0),
            GNodeArg(GNA_IN, "Conv_99_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_57_conv_bias", 0),
            GNodeArg(GNA_OUT, "S161_Output", 0),
            GNodeArg(GNA_IN, "S161_Mul_scale", 0),
            GNodeArg(GNA_IN, "S161_Mul_shift", 0),
            GNodeArg(GNA_IN, "S161_Infos", 0)
        )
    );
    // Node S164_Conv_101_fusion inq -0.60<(u8-25.00)*0.02392652<5.50 weightsq chan<(u8-128.00)*chan<chan outq -1.57<(u8-20.00)*0.07855690<18.46 biasesq chan<(i32-0.00)*chan<chan
    AddNode("S164_Conv_101_fusion",
        Bindings(7,
            GNodeArg(GNA_IN, "S155_Output", 0),
            GNodeArg(GNA_IN, "Conv_101_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_58_conv_bias", 0),
            GNodeArg(GNA_OUT, "S164_Output", 0),
            GNodeArg(GNA_IN, "S164_Mul_scale", 0),
            GNodeArg(GNA_IN, "S164_Mul_shift", 0),
            GNodeArg(GNA_IN, "S164_Infos", 0)
        )
    );
    // Node expr_0 in_qs [-4.28<(i8-0.00)*0.03344727<4.25,-4.15<(u8-39.00)*0.10651957<23.01] out_qs [-5.39<(u8-55.00)*0.09801326<19.60]
    AddNode("S166_expr_0",
        Bindings(3,
            GNodeArg(GNA_IN, "Constant_model_59_ia_0_implicit", 0),
            GNodeArg(GNA_IN, "S158_Output", 0),
            GNodeArg(GNA_OUT, "S166_Output", 0)
        )
    );
    // Node S170_Conv_104 inq -5.39<(u8-55.00)*0.09801326<19.60 weightsq chan<(u8-128.00)*chan<chan outq -36.15<(u8-128.00)*0.28241035<35.87 forced biasesq chan<(i32-0.00)*chan<chan
    AddNode("S170_Conv_104",
        Bindings(7,
            GNodeArg(GNA_IN, "S166_Output", 0),
            GNodeArg(GNA_IN, "Conv_104_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_59_m_0_bias", 0),
            GNodeArg(GNA_OUT, "Output_1", 0),
            GNodeArg(GNA_IN, "S170_Mul_scale", 0),
            GNodeArg(GNA_IN, "S170_Mul_shift", 0),
            GNodeArg(GNA_IN, "S170_Infos", 0)
        )
    );
    // Node expr_1 in_qs [-4.96<(i8-0.00)*0.03872681<4.92,-3.12<(u8-31.00)*0.10052356<22.52] out_qs [-5.76<(u8-53.00)*0.10865055<21.95]
    AddNode("S174_expr_1",
        Bindings(3,
            GNodeArg(GNA_IN, "Constant_model_59_ia_1_implicit", 0),
            GNodeArg(GNA_IN, "S161_Output", 0),
            GNodeArg(GNA_OUT, "S174_Output", 0)
        )
    );
    // Node S178_Conv_109 inq -5.76<(u8-53.00)*0.10865055<21.95 weightsq chan<(u8-128.00)*chan<chan outq -21.62<(u8-128.00)*0.16889866<21.45 forced biasesq chan<(i32-0.00)*chan<chan
    AddNode("S178_Conv_109",
        Bindings(7,
            GNodeArg(GNA_IN, "S174_Output", 0),
            GNodeArg(GNA_IN, "Conv_109_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_59_m_1_bias", 0),
            GNodeArg(GNA_OUT, "Output_2", 0),
            GNodeArg(GNA_IN, "S178_Mul_scale", 0),
            GNodeArg(GNA_IN, "S178_Mul_shift", 0),
            GNodeArg(GNA_IN, "S178_Infos", 0)
        )
    );
    // Node expr_2 in_qs [-7.68<(i8-0.00)*0.05996704<7.62,-1.57<(u8-20.00)*0.07855690<18.46] out_qs [-7.16<(u8-73.00)*0.09801839<17.84]
    AddNode("S182_expr_2",
        Bindings(3,
            GNodeArg(GNA_IN, "Constant_model_59_ia_2_implicit", 0),
            GNodeArg(GNA_IN, "S164_Output", 0),
            GNodeArg(GNA_OUT, "S182_Output", 0)
        )
    );
    // Node S186_Conv_114 inq -7.16<(u8-73.00)*0.09801839<17.84 weightsq chan<(u8-128.00)*chan<chan outq -38.80<(u8-128.00)*0.30311435<38.50 forced biasesq chan<(i32-0.00)*chan<chan
    AddNode("S186_Conv_114",
        Bindings(7,
            GNodeArg(GNA_IN, "S182_Output", 0),
            GNodeArg(GNA_IN, "Conv_114_weights", 0),
            GNodeArg(GNA_IN, "Constant_model_59_m_2_bias", 0),
            GNodeArg(GNA_OUT, "Output_3", 0),
            GNodeArg(GNA_IN, "S186_Mul_scale", 0),
            GNodeArg(GNA_IN, "S186_Mul_shift", 0),
            GNodeArg(GNA_IN, "S186_Infos", 0)
        )
    );
    CloseGraph();
#endif
}

int main(int argc, char **argv)

{
    if (TilerParseOptions(argc, argv)) {
            printf("Failed to initialize or incorrect output arguments directory.\n"); return 1;
    }
    bestModel(128000, 1200000, 8000000, 64*1024*1024);
    GenerateTilingCode();
    return 0;
}
