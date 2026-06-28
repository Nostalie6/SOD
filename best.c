
/* Autotiler includes. */
#include "best.h"
#include "bestKernels.h"
#include "gaplib/fs_switch.h"
#include "measurments_utils.h"
#include "bestInfo.h"

#include "custom_include.h"


#ifndef STACK_SIZE
#define STACK_SIZE      1024
#endif

AT_DEFAULTFLASH_EXT_ADDR_TYPE best_L3_Flash = 0;


/* Inputs */
// L2_MEM unsigned char Input_1[245760];
L2_MEM unsigned char *Input_1;
/* Outputs */
L2_MEM unsigned char Output_1[23040];
L2_MEM unsigned char Output_2[5760];
L2_MEM unsigned char Output_3[1440];

int W = 320;
int H = 256;
int C = 3;
int idx  = 1;    /* Image index */
int iter = 1;    /* loop iteration */
L2_MEM bboxs_t bbxs;


void postprocess()
{
    hwc2chw_uint8(Output_1, 32, 40, 18);
    hwc2chw_uint8(Output_2, 16, 20, 18);
    hwc2chw_uint8(Output_3, 8, 10, 18);

    // L2 malloc for bbxs.bbs
    bbxs.bbs = pi_l2_malloc(sizeof(bbox_t) * MAX_BB);
    if (bbxs.bbs == NULL)
    {
        printf("Error : Failed to allocate Memory for bbxs.bbs \n");
        pmsis_exit(-6);
    }

    Yolo_postprocess_unsigned(W, H, Output_1, Output_2, Output_3,
                              best_Output_1_OUT_SCALE, best_Output_2_OUT_SCALE, best_Output_3_OUT_SCALE, 0.4, &bbxs);
    printBboxes(&bbxs);
    // printf("%d\n", bbxs.num_bb);

#if SAVE_TO_LOCAL
    sprintf(ImageName, "../Images/Output/%ld_%f.ppm", idx, bbxs.bbs[0].score_prob);
    WriteBboxToImage(&bbxs, 1, Input_1, W, H, C, ImageName, 1);
#endif

    /* UART */
#if USE_UART
    // uint8_t *uart_data = (uint8_t *)pi_l2_malloc(4 * sizeof(uint8_t));
    // memset(uart_data, 0, 4 * sizeof(uint8_t));
    // if (bbxs.num_bb)
    // {
    //     uart_data[0] = (uint8_t)(clip_int(bbxs.bbs[0].center_x, 0, W) >> 1);
    //     uart_data[1] = (uint8_t)(clip_int(bbxs.bbs[0].center_y, 0, H) >> 1);
    //     uart_data[2] = (uint8_t)(clip_int(bbxs.bbs[0].w, 0, W) >> 1);
    //     uart_data[3] = (uint8_t)(clip_int(bbxs.bbs[0].h, 0, H) >> 1);
    // }
    // uart_trans_data(uart_data, 4);
    // pi_l2_free(uart_data, 4 * sizeof(uint8_t));

    int uart_size = 20;  
    uint8_t *uart_data = pi_l2_malloc(uart_size * sizeof(uint8_t));
    memset(uart_data, 0, uart_size);
    
    for (int i = 0; i < uart_size; i++)
    {
        uart_data[i] = i;
    }

    uart_trans_data(uart_data, uart_size);

    pi_l2_free(uart_data, uart_size * sizeof(uint8_t));
#endif

    pi_l2_free(bbxs.bbs, sizeof(bbox_t) * MAX_BB);
}

void copy_inputs() 
{
#if FROM_CAMERA
    /* read image from camera */
    capture_image_from_hm0360(NULL, NULL);
    Input_1 = pRGB;

    #if SAVE_PICTURE
    if (idx > 0)
    {
        sprintf(ImageName, "../Images/camera/camera_%ld.ppm", idx);
        printf("Saving image to %s\n", ImageName);
        WriteImageToFile(ImageName, W, H, C, pRGB, RGB888_IO);
    }
    #endif 

#else
    /* read image from File */
    Input_1 = pi_l2_malloc(245760 * sizeof(uint8_t));
    memset(Input_1, 0, 245760 * sizeof(uint8_t));
    sprintf(ImageName, "../Images/Input/%ld.ppm", idx);
    get_local_image(ImageName, W, H, C, Input_1, 0);
#endif
}

static void cluster()
{
    #ifdef PERF
    gap_cl_starttimer();
    gap_cl_resethwtimer();
    #endif
    
GPIO_HIGH();
    bestCNN(Input_1, Output_1, Output_2, Output_3);
GPIO_LOW();
}

int main()
{
    printf("\n\n\t *** NNTOOL best Example ***\n\n");
    printf("Entering main controller\n");

    conf_open_cluster(STACK_SIZE);
    init_device();

    int ConstructorErr = bestCNN_Construct();
    if (ConstructorErr)
    {
        printf("Graph constructor exited with error: (%s)\n", GetAtErrorName(ConstructorErr));
        return -6;
    }
    
    while (iter)
    {
        // get_L2_free_block();

        /*** 算法主过程 ***/
        copy_inputs();
        cluster_execute_task(cluster, NULL, SLAVE_STACK_SIZE);

        postprocess();
        pi_l2_free(Input_1, Image_SIZE * sizeof(uint8_t));
        /****************/

        iter++;
        idx++;

        // if (idx > 1) break;
    }
    
    bestCNN_Destruct();


#ifndef PERF
	{
		unsigned long long int TotalCycles = 0, TotalOper = 0;
		printf("\n");
		for (unsigned int i=0; i<(sizeof(AT_GraphPerf)/sizeof(unsigned int)); i++) {
			TotalCycles += AT_GraphPerf[i]; TotalOper += AT_GraphOperInfosNames[i];
		}
		for (unsigned int i=0; i<(sizeof(AT_GraphPerf)/sizeof(unsigned int)); i++) {
			printf("%45s: Cycles: %12u, Cyc%%: %5.1f%%, Operations: %12u, Op%%: %5.1f%%, Operations/Cycle: %f\n", AT_GraphNodeNames[i], AT_GraphPerf[i], 100*((float) (AT_GraphPerf[i]) / TotalCycles), AT_GraphOperInfosNames[i], 100*((float) (AT_GraphOperInfosNames[i]) / TotalOper), ((float) AT_GraphOperInfosNames[i])/ AT_GraphPerf[i]);
		}
		printf("\n");
		printf("%45s: Cycles: %12llu, Cyc%%: 100.0%%, Operations: %12llu, Op%%: 100.0%%, Operations/Cycle: %f\n", "Total", TotalCycles, TotalOper, ((float) TotalOper)/ TotalCycles);
		printf("\n");
	}
#endif

    printf("Ended\n");
    return 0;
}
