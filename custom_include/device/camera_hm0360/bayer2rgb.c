#include "bayer2rgb.h"
#include "pmsis.h"
#include "omp.h"

#define NB_CORES (8)

void bayer2rgb_BGGR(uint8_t *pRGB, uint8_t *pBayer, const int width, const int height)
{
    /* BG-format Bayer filter:

      0 1 2 3 4 5 6
    0 B G B G B G B
    1 G R G R G R G
    2 B G B G B G B
    3 G R G R G R G
    4 B G B G B G B
    5 G R G R G R G
    6 B G B G B G B */

    int r = 0, g = 1, b = 2;
    int bufferSize = width * height;

    /* row = 0 || height - 1 */
#pragma omp parallel for num_threads(NB_CORES)
    for (int j = 0; j < width; j++) /* col */
    {
        int r_idx = j * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
        r_idx = (height - 1) * width * 3 + j * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
    }

    /* col = 0 || width - 1 */
#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 0; i < height; i++) /* row */
    {
        int r_idx = i * width * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
        r_idx = i * width * 3 + (width - 1) * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 2; i < height - 1; i += 2) /* row */
    {
        for (int j = 2; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */
            
            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            // uint8_t M00 = pBayer[M00_idx];
            // uint8_t M01 = pBayer[M00_idx + 1];
            // uint8_t M02 = pBayer[M00_idx + 2];
            // uint8_t M10 = pBayer[M10_idx];
            // uint8_t M11 = pBayer[M10_idx + 1];
            // uint8_t M12 = pBayer[M10_idx + 2];
            // uint8_t M20 = pBayer[M20_idx];
            // uint8_t M21 = pBayer[M20_idx + 1];
            // uint8_t M22 = pBayer[M20_idx + 2];

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 偶数行 偶数列 B
            R G R
            G B G
            R G R */
            pRGB[i * width * 3 + j * 3 + b] = M11;                          // b
            pRGB[i * width * 3 + j * 3 + r] = (M00 + M02 + M20 + M22) >> 2; // r
            pRGB[i * width * 3 + j * 3 + g] = (M01 + M10 + M12 + M21) >> 2; // g
}
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 2; i < height - 1; i += 2) /* row */
    {
        for (int j = 1; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */

            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 偶数行 奇数列 G
            G R G
            B G B
            G R G */
            pRGB[i * width * 3 + j * 3 + g] = M11;              // g
            pRGB[i * width * 3 + j * 3 + r] = (M01 + M21) >> 1; // r
            pRGB[i * width * 3 + j * 3 + b] = (M10 + M12) >> 1; // b
        }
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 1; i < height - 1; i += 2) /* row */
    {
        for (int j = 2; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */

            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 奇数行 偶数列 G
            G B G
            R G R
            G B G */
            pRGB[i * width * 3 + j * 3 + g] = M11;              // g
            pRGB[i * width * 3 + j * 3 + r] = (M10 + M12) >> 1; // r
            pRGB[i * width * 3 + j * 3 + b] = (M01 + M21) >> 1; // b
        }
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 1; i < height - 1; i += 2) /* row */
    {
        for (int j = 1; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */

            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 奇数行 奇数列 R
            B G B
            G R G
            B G B */
            pRGB[i * width * 3 + j * 3 + r] = M11;                          // r
            pRGB[i * width * 3 + j * 3 + g] = (M01 + M21 + M10 + M12) >> 2; // g
            pRGB[i * width * 3 + j * 3 + b] = (M00 + M02 + M20 + M22) >> 2; // b
        }
    }
}

void bayer2rgb_GBRG(uint8_t *pRGB, uint8_t *pBayer, const int width, const int height)
{
    /* BG-format Bayer filter:

      0 1 2 3 4 5 6
    0 G B G B G B G
    1 R G R G R G R
    2 G B G B G B G
    3 R G R G R G R
    4 G B G B G B G
    5 R G R G R G R
    6 G B G B G B G */

    int r = 0, g = 1, b = 2;
    int bufferSize = width * height;

    /* row = 0 || height - 1 */
#pragma omp parallel for num_threads(NB_CORES)
    for (int j = 0; j < width; j++) /* col */
    {
        int r_idx = j * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
        r_idx = (height - 1) * width * 3 + j * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
    }

    /* col = 0 || width - 1 */
#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 0; i < height; i++) /* row */
    {
        int r_idx = i * width * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
        r_idx = i * width * 3 + (width - 1) * 3;
        pRGB[r_idx]     = 0; // r
        pRGB[r_idx + 1] = 0; // g
        pRGB[r_idx + 2] = 0; // b
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 2; i < height - 1; i += 2) /* row */
    {
        for (int j = 2; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */
            
            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 偶数行 偶数列 G
            G R G
            B G B
            G R G */
            pRGB[i * width * 3 + j * 3 + g] = M11;              // g
            pRGB[i * width * 3 + j * 3 + r] = (M01 + M21) >> 1; // r
            pRGB[i * width * 3 + j * 3 + b] = (M10 + M12) >> 1; // b
        }
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 2; i < height - 1; i += 2) /* row */
    {
        for (int j = 1; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */

            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 偶数行 奇数列 B
            R G R
            G B G
            R G R*/
            pRGB[i * width * 3 + j * 3 + b] = M11;                          // b
            pRGB[i * width * 3 + j * 3 + r] = (M00 + M02 + M20 + M22) >> 2; // r
            pRGB[i * width * 3 + j * 3 + g] = (M01 + M10 + M12 + M21) >> 2; // g
        }
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 1; i < height - 1; i += 2) /* row */
    {
        for (int j = 2; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */

            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 奇数行 偶数列 R
            B G B
            G R G
            B G B */
            pRGB[i * width * 3 + j * 3 + r] = M11;                          // r
            pRGB[i * width * 3 + j * 3 + g] = (M01 + M21 + M10 + M12) >> 2; // g
            pRGB[i * width * 3 + j * 3 + b] = (M00 + M02 + M20 + M22) >> 2; // b
        }
    }

#pragma omp parallel for num_threads(NB_CORES)
    for (int i = 1; i < height - 1; i += 2) /* row */
    {
        for (int j = 1; j < width - 1; j += 2) /* col */
        {
            /* M11 = (i, j)
            | M00 M01 M02|
            | M10 M11 M12|
            | M20 M21 M22| */

            int M00_idx = (i - 1) * width + (j - 1);
            int M10_idx = (i - 0) * width + (j - 1);
            int M20_idx = (i + 1) * width + (j - 1);

            int M00 = pBayer[M00_idx];
            int M01 = pBayer[M00_idx + 1];
            int M02 = pBayer[M00_idx + 2];
            int M10 = pBayer[M10_idx];
            int M11 = pBayer[M10_idx + 1];
            int M12 = pBayer[M10_idx + 2];
            int M20 = pBayer[M20_idx];
            int M21 = pBayer[M20_idx + 1];
            int M22 = pBayer[M20_idx + 2];

            /* 奇数行 奇数列 G
            G B G
            R G R
            G B G  */
            pRGB[i * width * 3 + j * 3 + g] = M11;              // g
            pRGB[i * width * 3 + j * 3 + r] = (M10 + M12) >> 1; // r
            pRGB[i * width * 3 + j * 3 + b] = (M01 + M21) >> 1; // b
        }
    }
}

/* Based on Gray World */
void white_balance(uint8_t *pRGB, const int width, const int height)
{
    int R = 0, G = 0, B = 0, size = width * height;

    /* mean value of each Channel: Note that the SUM may overflow */
    for (int i = 0; i < size * 3; i += 3)
    {
        R += (int)pRGB[i + 0];
        G += (int)pRGB[i + 1];
        B += (int)pRGB[i + 2];
    }

    float R_mean = (float)R / size;
    float G_mean = (float)G / size;
    float B_mean = (float)B / size;

    // printf("R = %f, G = %f, B = %f\n", R_mean, G_mean, B_mean);

    /* gain value of each Channel */
    float KR = (R_mean + G_mean + B_mean) / (3 * R_mean);
    float KG = (R_mean + G_mean + B_mean) / (3 * G_mean);
    float KB = (R_mean + G_mean + B_mean) / (3 * B_mean);
    // printf("KR = %f, KG = %f, KB = %f\n", KR, KG, KB);

    /* mean value of each Channel */
    for (int i = 0; i < size * 3; i += 3)
    {
        pRGB[i + 0] = (pRGB[i + 0] * KR < 255.0) ? (uint8_t)(pRGB[i + 0] * KR) : (uint8_t)255;
        pRGB[i + 1] = (pRGB[i + 1] * KG < 255.0) ? (uint8_t)(pRGB[i + 1] * KG) : (uint8_t)255;
        pRGB[i + 2] = (pRGB[i + 2] * KB < 255.0) ? (uint8_t)(pRGB[i + 2] * KB) : (uint8_t)255;
    }
}

// void bayer2rgb_GBRG(uint8_t *pRGB, uint8_t *pBayer, const int width, const int height)
// {
//     /* BG-format Bayer filter:

//       0 1 2 3 4 5 6
//     0 G B G B G B G
//     1 R G R G R G R
//     2 G B G B G B G
//     3 R G R G R G R
//     4 G B G B G B G
//     5 R G R G R G R
//     6 G B G B G B G */

//     int r = 0, g = 1, b = 2;
//     int bufferSize = width * height;

// #pragma omp parallel for num_threads(NB_CORES)
//     for (int i = 0; i < height; i++)
//     {
//         for (int j = 0; j < width; j++)
//         {
//             /* M11 = (i, j)
//             | M00 M01 M02|
//             | M10 M11 M12|
//             | M20 M21 M22| */

//             int M00_idx = (i - 1) * width + (j - 1);
//             int M01_idx = (i - 1) * width + (j + 0);
//             int M02_idx = (i - 1) * width + (j + 1);
//             int M10_idx = (i - 0) * width + (j - 1);
//             int M11_idx = (i - 0) * width + (j + 0);
//             int M12_idx = (i - 0) * width + (j + 1);
//             int M20_idx = (i + 1) * width + (j - 1);
//             int M21_idx = (i + 1) * width + (j + 0);
//             int M22_idx = (i + 1) * width + (j + 1);

//             uint8_t M00 = (M00_idx >= 0 && M00_idx < bufferSize) ? pBayer[M00_idx] : 0;
//             uint8_t M01 = (M01_idx >= 0 && M01_idx < bufferSize) ? pBayer[M01_idx] : 0;
//             uint8_t M02 = (M02_idx >= 0 && M02_idx < bufferSize) ? pBayer[M02_idx] : 0;
//             uint8_t M10 = (M10_idx >= 0 && M10_idx < bufferSize) ? pBayer[M10_idx] : 0;
//             uint8_t M11 = (M11_idx >= 0 && M11_idx < bufferSize) ? pBayer[M11_idx] : 0;
//             uint8_t M12 = (M12_idx >= 0 && M12_idx < bufferSize) ? pBayer[M12_idx] : 0;
//             uint8_t M20 = (M20_idx >= 0 && M20_idx < bufferSize) ? pBayer[M20_idx] : 0;
//             uint8_t M21 = (M21_idx >= 0 && M21_idx < bufferSize) ? pBayer[M21_idx] : 0;
//             uint8_t M22 = (M22_idx >= 0 && M22_idx < bufferSize) ? pBayer[M22_idx] : 0;

//             if (!(i & 1))
//             {
//                 if (!(j & 1))
//                 {
//                     /* 偶数行 偶数列 G
//                     G R G
//                     B G B
//                     G R G */
//                     pRGB[i * width * 3 + j * 3 + g] = M11;              // g
//                     pRGB[i * width * 3 + j * 3 + r] = (M01 + M21) >> 1; // r
//                     pRGB[i * width * 3 + j * 3 + b] = (M10 + M12) >> 1; // b
//                 }
//                 else
//                 {
//                     /* 偶数行 奇数列 B
//                     R G R
//                     G B G
//                     R G R*/
//                     pRGB[i * width * 3 + j * 3 + b] = M11;                          // b
//                     pRGB[i * width * 3 + j * 3 + r] = (M00 + M02 + M20 + M22) >> 2; // r
//                     pRGB[i * width * 3 + j * 3 + g] = (M01 + M10 + M12 + M21) >> 2; // g
//                 }
//             }
//             else if (!(j & 1))
//             {
//                 /* 奇数行 偶数列 R
//                 B G B
//                 G R G
//                 B G B */
//                 pRGB[i * width * 3 + j * 3 + r] = M11;                          // r
//                 pRGB[i * width * 3 + j * 3 + g] = (M01 + M21 + M10 + M12) >> 2; // g
//                 pRGB[i * width * 3 + j * 3 + b] = (M00 + M02 + M20 + M22) >> 2; // b
//             }
//             else
//             {
//                 /* 奇数行 奇数列 G
//                 G B G
//                 R G R
//                 G B G  */
//                 pRGB[i * width * 3 + j * 3 + g] = M11;              // g
//                 pRGB[i * width * 3 + j * 3 + r] = (M10 + M12) >> 1; // r
//                 pRGB[i * width * 3 + j * 3 + b] = (M01 + M21) >> 1; // b
//             }
//         }
//     }
// }









// void bayer2rgb_GBRG_fast_switch(uint8_t *pRGB, uint8_t *pBayer, const int width, const int height)
// {
//     /* BG-format Bayer filter:

//       0 1 2 3 4 5 6
//     0 G B G B G B G
//     1 R G R G R G R
//     2 G B G B G B G
//     3 R G R G R G R
//     4 G B G B G B G
//     5 R G R G R G R
//     6 G B G B G B G */

//     int r = 0, g = 1, b = 2;
//     int bufferSize = width * height;
//     /* {row, col} */
//     uint8_t position[4][2] = {{2, 2}, {2, 1}, {1, 2}, {1, 1}};

//     /* row = 0 || height - 1 */
// #pragma omp parallel for num_threads(NB_CORES)
//     for (int j = 0; j < width; j++) /* col */
//     {
//         int r_idx = j * 3;
//         pRGB[r_idx] = 0;
//         pRGB[r_idx + 1] = 0;
//         pRGB[r_idx + 2] = 0;
//         r_idx = (height - 1) * width * 3 + j * 3;
//         pRGB[r_idx] = 0;
//         pRGB[r_idx + 1] = 0;
//         pRGB[r_idx + 2] = 0;
//     }

//     /* col = 0 || width - 1 */
// #pragma omp parallel for num_threads(NB_CORES)
//     for (int i = 0; i < height; i++) /* row */
//     {
//         int r_idx = i * width * 3;
//         pRGB[r_idx] = 0;
//         pRGB[r_idx + 1] = 0;
//         pRGB[r_idx + 2] = 0;
//         r_idx = i * width * 3 + (width - 1) * 3;
//         pRGB[r_idx] = 0;
//         pRGB[r_idx + 1] = 0;
//         pRGB[r_idx + 2] = 0;
//     }

//     for (size_t k = 0; k < 4; k++)
//     {
// #pragma omp parallel for num_threads(NB_CORES)
//         for (int i = position[k][0]; i < height - 1; i += 2) /* row */
//         {
//             for (int j = position[k][1]; j < width - 1; j += 2) /* col */
//             {
//                 /* M11 = (i, j)
//                 | M00 M01 M02|
//                 | M10 M11 M12|
//                 | M20 M21 M22| */

//                 int M00_idx = (i - 1) * width + (j - 1);
//                 int M10_idx = (i - 0) * width + (j - 1);
//                 int M20_idx = (i + 1) * width + (j - 1);

//                 uint8_t M00 = pBayer[M00_idx];
//                 uint8_t M01 = pBayer[M00_idx + 1];
//                 uint8_t M02 = pBayer[M00_idx + 2];
//                 uint8_t M10 = pBayer[M10_idx];
//                 uint8_t M11 = pBayer[M10_idx + 1];
//                 uint8_t M12 = pBayer[M10_idx + 2];
//                 uint8_t M20 = pBayer[M20_idx];
//                 uint8_t M21 = pBayer[M20_idx + 1];
//                 uint8_t M22 = pBayer[M20_idx + 2];

//                 switch (k)
//                 {
//                 case 0: 
//                     /* 偶数行 偶数列 G
//                     G R G
//                     B G B
//                     G R G */
//                     pRGB[i * width * 3 + j * 3 + g] = M11;              // g
//                     pRGB[i * width * 3 + j * 3 + r] = (M01 + M21) >> 1; // r
//                     pRGB[i * width * 3 + j * 3 + b] = (M10 + M12) >> 1; // b
//                     break;
//                 case 1:
//                     /* 偶数行 奇数列 B
//                     R G R
//                     G B G
//                     R G R*/
//                     pRGB[i * width * 3 + j * 3 + b] = M11;                          // b
//                     pRGB[i * width * 3 + j * 3 + r] = (M00 + M02 + M20 + M22) >> 2; // r
//                     pRGB[i * width * 3 + j * 3 + g] = (M01 + M10 + M12 + M21) >> 2; // g
//                     break;
//                 case 2:
//                     /* 奇数行 偶数列 R
//                     B G B
//                     G R G
//                     B G B */
//                     pRGB[i * width * 3 + j * 3 + r] = M11;                          // r
//                     pRGB[i * width * 3 + j * 3 + g] = (M01 + M21 + M10 + M12) >> 2; // g
//                     pRGB[i * width * 3 + j * 3 + b] = (M00 + M02 + M20 + M22) >> 2; // b
//                     break;
//                 case 3:
//                     /* 奇数行 奇数列 G
//                     G B G
//                     R G R
//                     G B G  */
//                     pRGB[i * width * 3 + j * 3 + g] = M11;              // g
//                     pRGB[i * width * 3 + j * 3 + r] = (M10 + M12) >> 1; // r
//                     pRGB[i * width * 3 + j * 3 + b] = (M01 + M21) >> 1; // b
//                     break;
//                 default:
//                     break;
//                 }
//             }
//         }
//     }
// }