#include <stdint.h>
#include "ImageProcessor.h"
// #include "omp.h"

#define NB_CORES (8)

unsigned char *cropImg = NULL, *ResizeImg = NULL;
static int cropImg_buffersize, ResizeImg_buffersize;

extern void cluster_execute_task(void (*entry)(void *), void *arg, uint32_t slave_stack_size);

/***********************************************************************************************************************/
void cropImg_malloc(int W, int H, int C)
{
    cropImg_buffersize = W * H * C;
    /* allocate memory for cropImg */
    cropImg = (unsigned char *)pi_l2_malloc(cropImg_buffersize);
    if (cropImg == NULL)
    {
        printf("Failed to allocate Memory for cropImg\n");
        pmsis_exit(-1);
    }
}

void cropImg_free()
{
    pi_l2_free(cropImg, cropImg_buffersize);
    cropImg = NULL;
}

void ResizeImg_malloc(int W, int H, int C)
{
    ResizeImg_buffersize = W * H * C;
    /* allocate memory for ResizeImg */
    ResizeImg = (unsigned char *)pi_l2_malloc(ResizeImg_buffersize);
    if (ResizeImg == NULL)
    {
        printf("Failed to allocate Memory for ResizeImg\n");
        pmsis_exit(-1);
    }
}

void ResizeImg_free()
{
    pi_l2_free(ResizeImg, ResizeImg_buffersize);
    ResizeImg = NULL;
}

/***********************************************************************************************************************/
void cropImage_GRAY(cropImage_config *config)
{
    unsigned char *Image = config->Image;
    int W = config->W;
    unsigned char *cropImg = config->cropImg;
    int x = config->x;
    int y = config->y;
    int crop_w = config->crop_w;
    int crop_h = config->crop_h;

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 0; i < crop_h; i++)
    {
        for (int j = 0; j < crop_w; j++)
            cropImg[i * crop_w + j] = (unsigned char)Image[(i + y) * W + x + j];
    }
}

void cropImage_RGB(cropImage_config *config)
{
    unsigned char *Image = config->Image;
    int W = config->W;
    unsigned char *cropImg = config->cropImg;
    int x = config->x;
    int y = config->y;
    int crop_w = config->crop_w;
    int crop_h = config->crop_h;

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 0; i < crop_h; i++) /* row y */
    {
        for (int j = 0; j < 3 * crop_w; j++) /* col x */
        {
            cropImg[3 * i * crop_w + j] = Image[3 * ((i + y) * W + x) + j];
        }
    }

    // int k = 0;
    // for (int i = 0; i < crop_h; i++) /* row y */
    // {
    //     for (int j = 0; j < 3 * crop_w; j++) /* col x */
    //     {
    //         cropImg[k++] = Image[3 * (i + y) * W + 3 * x + j];
    //     }
    // }
}

void cropImage(unsigned char *src, int Win, unsigned char *dest, int left_x, int left_y, int crop_w, int crop_h,int isRGB)
{
    cropImage_config config = {src, Win, dest, left_x, left_y, crop_w, crop_h};
    if (isRGB)
        cluster_execute_task((void (*)(void *))cropImage_RGB, &config, 1024);
    else
        cluster_execute_task((void (*)(void *))cropImage_GRAY, &config, 1024);
}

/***********************************************************************************************************************/

/*
# 双线性插值
def bilinear_interpolation(src, dst_shape):
    # 获取原图维度
    src_height, src_width = src.shape[0], src.shape[1]
    # 计算新图维度
    dst_height, dst_width, channels = dst_shape[0], dst_shape[1], dst_shape[2]

    dst = np.zeros(shape = (dst_height, dst_width, channels), dtype=np.uint8)
    for dst_x in range(dst_height):
        for dst_y in range(dst_width):
            # 寻找源图像对应坐标
            src_x = (dst_x + 0.5) * (src_width / dst_width) - 0.5
            src_y = (dst_y + 0.5) * (src_height / dst_height) - 0.5

            # 计算插值
            i, j = int(src_x), int(src_y)
            u, v = src_x - i, src_y - j
            f = (1-u)*(1-v)*src[i,j] + (1-u)*v*src[i,j+1] + u*(1-v)*src[i+1,j] + u*v*src[i+1,j+1]
            f = np.clip(f, 0, 255)   # 处理一下越界的数据

            # 插值
            dst[dst_x, dst_y,:] = f.astype(np.uint8)
    return dst
*/

void resizeImage_GRAY(resizeImage_config *config)
{
    /* unsigned char *imgSrc, int srcWidth, int srcHeight,
       unsigned char *imgDst, int dstWidth, int dstHeight */
    unsigned char *imgSrc = config->src;
    int srcWidth = config->Win, srcHeight = config->Hin;
    unsigned char *imgDst = config->dst;
    int dstWidth = config->Wout, dstHeight = config->Hout;

    const int PrecBI = 12;
    uint iHalfScaled = 1 << (PrecBI - 1);
    uint wRatioScaled = (srcWidth << PrecBI) / dstWidth;
    uint hRatioScaled = (srcHeight << PrecBI) / dstHeight;
    uint hAdd = (hRatioScaled >> 1) - iHalfScaled;
    uint wAdd = (wRatioScaled >> 1) - iHalfScaled;

    unsigned char *pCurrent = imgDst;

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 0; i < dstHeight; i++)
    {
        int iSrcY = hRatioScaled * i + hAdd;
        for (int j = 0; j < dstWidth; j++)
        {
            int iSrcX = wRatioScaled * j + wAdd;
            // iSrcX = (iSrcX < 0) ? 0 : iSrcX;
            // iSrcY = (iSrcY < 0) ? 0 : iSrcY;
            // int mean1, mean2;
            // unsigned char value1, value2, meanTotal;

            int iTotal = (1 << PrecBI);
            int iMask = iTotal - 1;
            int iTailX = (iSrcX & iMask);
            int iTailY = (iSrcY & iMask);

            // printf("iMask = %d, iSrcX = %d, iTailX = %d\n", iMask, iSrcX, iTailX);
            // if (j == 12)
            //     return;

            int iXLeft = (iSrcX >> PrecBI);
            int iXRight;

            if (iTailX == 0)
                iXRight = iXLeft;
            else
                iXRight = iXLeft + 1;

            int iYTop = (iSrcY >> PrecBI);
            int iYBottom;
            if (iTailY == 0)
                iYBottom = iYTop;
            else
                iYBottom = iYTop + 1;

            iXLeft = (iXLeft < 0) ? 0 : iXLeft;
            // iXRight = (iXRight < 0) ? 0 : iXRight;
            iYTop = (iYTop < 0) ? 0 : iYTop;
            // iYBottom = (iYBottom < 0) ? 0 : iYBottom;

            // iXLeft = (iXLeft > srcWidth - 1) ? srcWidth - 1 : iXLeft;
            iXRight = (iXRight > srcWidth - 1) ? srcWidth - 1 : iXRight;
            // iYTop = (iYTop > srcHeight - 1) ? srcHeight - 1 : iYTop;
            iYBottom = (iYBottom > srcHeight - 1) ? srcHeight - 1 : iYBottom;

            unsigned char p00 = imgSrc[iYTop * srcWidth + iXLeft];
            unsigned char p10 = imgSrc[iYBottom * srcWidth + iXLeft];
            int y0 = (((iTotal - iTailY) * p00 + iTailY * p10) >> PrecBI); /* (u12 * u8) >> 15 = u5 */

            unsigned char p01 = imgSrc[iYTop * srcWidth + iXRight];
            unsigned char p11 = imgSrc[iYBottom * srcWidth + iXRight];
            int y1 = (((iTotal - iTailY) * p01 + iTailY * p11) >> PrecBI);

            unsigned char meanTotal = (((iTotal - iTailX) * y0 + iTailX * y1) >> PrecBI);

            // unsigned char meanTotal = ((iTotal - iTailX) * (iTotal - iTailY) * p00 + (iTotal - iTailX) * iTailY * p10 + iTailX * (iTotal - iTailY) * p01 + iTailX * iTailY * p11) >> (PrecBI * 2);

            pCurrent[i * dstWidth + j] = meanTotal;
        }
    }
}

// void dyx_resizeImg(unsigned char *src, int Win, int Hin,
//                    unsigned char *dst, int Wout, int Hout)
// {
//     /*
//         src_x = (dst_x + 0.5) * (src_width / dst_width) - 0.5
//         src_y = (dst_y + 0.5) * (src_height / dst_height) - 0.5
//     */
//     float src_width  = (float)Win;
//     float src_height = (float)Hin;
//     float dst_width  = (float)Wout;
//     float dst_height = (float)Hout;

//     // printf("Wout = %d\n", Wout);
//     // printf("Hout = %d\n", Hout);

//     for (int dst_x = 0; dst_x < Hout; dst_x++)
//     {
//         for (int dst_y = 0; dst_y < Wout; dst_y++)
//         {
//             float src_x = ((float)dst_x + 0.5) * (src_width / dst_width) - 0.5;
//             float src_y = ((float)dst_y + 0.5) * (src_height / dst_height) - 0.5;
//             int i = (int)src_x;
//             int j = (int)src_y;
//             float u = src_x - (float)i;
//             float v = src_y - (float)j;
//             // float f = (1.0 - u) * (1.0 - v) * src[i, j] + (1.0 - u) * v * src[i, j + 1] + u * (1.0 - v) * src[i + 1, j] + u * v * src[i + 1, j + 1];
//             int ij   = idxConvert(Win, i, j);
//             int ij1  = idxConvert(Win, i, j + 1);
//             int i1j  = idxConvert(Win, i + 1, j);
//             int i1j1 = idxConvert(Win, i + 1, j + 1);
//             // printf("ij = %6d   ij1 = %6d   i1j = %6d   i1j1 = %6d\n", ij, ij1, i1j, i1j1);

//             float pixel = (1.0 - u) * (1.0 - v) * src[ij] + (1.0 - u) * v * src[ij1] + u * (1.0 - v) * src[i1j] + u * v * src[i1j1];
//             // pixel = clip(pixel, 0.0, 255.0);
//             int idx = idxConvert(Wout, dst_x, dst_y);
//             // printf("dst_x = %d dst_y = %d idx= %d \n", dst_x, dst_y, idx);
//             dst[idx] = (uint8_t)pixel;
//         }
//     }
//     // printf("resize success\n");
// }

void resizeImage_RGB(resizeImage_config *config)
{
    /* unsigned char *src, int Win, int Hin,
       unsigned char *dst, int Wout, int Hout */
    unsigned char *src = config->src;
    int Win = config->Win, Hin = config->Hin;
    unsigned char *dst = config->dst;
    int Wout = config->Wout, Hout = config->Hout;

    unsigned char *ts = (unsigned char *)pi_l2_malloc(Win * Hin);   // temp src
    unsigned char *td = (unsigned char *)pi_l2_malloc(Wout * Hout); // temp dst
    if (ts == NULL || td == NULL)
    {
        printf("Error : Failed to allocate Memory for ts || td \n");
        pmsis_exit(-6);
    }

    /* per-channel resize */
    for (size_t k = 0; k < 3; k++)
    {
        /* k = 0, 1, 2 for R G B */
    #pragma omp parallel for num_threads(NB_CORES)
        for (int i = 0; i < Win * Hin; i++)
            ts[i] = src[3 * i + k];
        
        // resize(ts, Win, Hin, td, Wout, Hout);
        
        resizeImage_config config_new = {ts, Win, Hin, td, Wout, Hout};
        resizeImage_GRAY(&config_new);

    #pragma omp parallel for num_threads(NB_CORES)
        for (int i = 0; i < Wout * Hout; i++)
            dst[3 * i + k] = td[i];
    }

    pi_l2_free(td, Wout * Hout);
    pi_l2_free(ts, Win * Hin);
}


void resizeImage(unsigned char *src, int Win, int Hin, unsigned char *dest, int Wout, int Hout, int isRGB)
{
    resizeImage_config config = {src, Win, Hin, dest, Wout, Hout};
    if (isRGB)
        cluster_execute_task((void (*)(void *))resizeImage_RGB, &config, 1024);
    else
        cluster_execute_task((void (*)(void *))resizeImage_GRAY, &config, 1024);
}