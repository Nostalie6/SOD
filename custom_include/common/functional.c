#include "functional.h"

long curTime = 0;

void runtime_head()
{
    curTime = pi_time_get_us();
}

void runtime_tail()
{
    long duration = pi_time_get_us() - curTime;
    printf("duration time: %f ms\n\n\n", (double)duration / 1000);
}

void hwc2chw_int8(int8_t *array, int H, int W, int C)
{
    int8_t *tempArr = (int8_t *)pi_l2_malloc(H * W * C * sizeof(int8_t));
    memcpy(tempArr, array, H * W * C * sizeof(int8_t));

    int startIdx = 0, n = 0;
    /* get val per Channel Length */
    for (int i = 0; i < H * W * C; i++)
    {
        if (n == H * W)
        {
            n = 0;
            startIdx++;
        }
        int idx = startIdx + n * C;
        array[i] = tempArr[idx];
        n++;
        // printf("idx = %d\n", idx);
    }

    pi_l2_free(tempArr, H * W * C * sizeof(int8_t));
}

void hwc2chw_uint8(uint8_t *array, int H, int W, int C)
{
    uint8_t *tempArr = (uint8_t *)pi_l2_malloc(H * W * C * sizeof(uint8_t));
    memcpy(tempArr, array, H * W * C * sizeof(uint8_t));

    int startIdx = 0, n = 0;
    /* get val per Channel Length */
    for (int i = 0; i < H * W * C; i++)
    {
        if (n == H * W)
        {
            n = 0;
            startIdx++;
        }
        int idx = startIdx + n * C;
        array[i] = tempArr[idx];
        n++;
        // printf("idx = %d\n", idx);
    }

    pi_l2_free(tempArr, H * W * C * sizeof(uint8_t));
}

int clip_int(int val, int left, int right)
{
    if (val < left)
        return left;
    else if (val > right)
        return right;
    else
        return val;
}