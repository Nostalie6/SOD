#include "yolo_postprocess.h"

#define MUTE 1

#if MUTE
#define PRINTF(...) ((void)0)
#else
#define PRINTF printf
#endif

#define NON_MAX_THRES   100
#define CLASS_NUM       1       // model class number = 1 for only person

void Yolo_postprocess_signed(int W, int H, signed char output_1[], signed char output_2[], signed char output_3[],
                             float scale_1, float scale_2, float scale_3, float conf_threshold, bboxs_t *bbxs)
{
    bbxs->num_bb = 0;
    // predifined yolo strides
    unsigned int strides[3] = {8, 16, 32};
    // predifined yolo anchor
    anchorWH_t anchorWH_1[3] = {{10.0, 13.0},
                                {16.0, 30.0},
                                {33.0, 23.0}};
    anchorWH_t anchorWH_2[3] = {{30.0, 61.0},
                                {62.0, 45.0},
                                {59.0, 119.0}};
    anchorWH_t anchorWH_3[3] = {{116.0, 90.0},
                                {156.0, 198.0},
                                {373.0, 326.0}};

    // for 3 output accumulate bbox by loop the 3 output
    getBboxes_signed(0, W, H, 3, anchorWH_1, strides, output_1, scale_1, conf_threshold, bbxs);
    getBboxes_signed(1, W, H, 3, anchorWH_2, strides, output_2, scale_2, conf_threshold, bbxs);
    getBboxes_signed(2, W, H, 3, anchorWH_3, strides, output_3, scale_3, conf_threshold, bbxs);

    sortBboxDesc(bbxs);
    convertCoordBboxes(bbxs); // convert yolo-out center(x,y,w,h) to left-top(x,y,w,h)
    non_max_suppress(bbxs);
}

void getBboxes_signed(unsigned int index, unsigned int W, unsigned int H, unsigned int na, anchorWH_t *anchorWH, unsigned int *strides,
                      signed char *Output, float precision, float conf_thred, bboxs_t *bbxs)
{
    unsigned int feat_nx = W / strides[index];
    unsigned int feat_ny = H / strides[index];
    unsigned int no = (unsigned int)(CLASS_NUM + 5);

    // na*no*ny*nx
    unsigned int feat_map = feat_ny * feat_nx;
    // na = 3 (number of anchor)
    for (unsigned int a = 0; a < na; a++)
    {
        for (unsigned int feat = 0; feat < feat_map; feat++)
        {
            float score1 = sigmoid(((float)Output[a * no * feat_map + 4 * feat_map + feat]) * precision);
            if (score1 > conf_thred)
            {
                short int max_class_prob = 0;
                unsigned int cls = 0;
                for (unsigned int o = 5; o < no; o++)
                {
                    short int tmp_out_cls = (short int)Output[a * no * feat_map + o * feat_map + feat];
                    if (tmp_out_cls > max_class_prob)
                    {
                        max_class_prob = tmp_out_cls;
                        cls = o - 5; 
                    }
                }
                float score_cls = sigmoid(((float)Output[a * no * feat_map + (cls + 5) * feat_map + feat]) * precision);

                if (1)
                {
                    bbxs->bbs[bbxs->num_bb].class = (int8_t)cls;
                    bbxs->bbs[bbxs->num_bb].score_prob = score1;
                    bbxs->bbs[bbxs->num_bb].score_cls = score_cls;
                    bbxs->bbs[bbxs->num_bb].score = bbxs->bbs[bbxs->num_bb].score_prob * bbxs->bbs[bbxs->num_bb].score_cls;
                    bbxs->bbs[bbxs->num_bb].alive = 1;

                    float x = sigmoid(((float)Output[a * no * feat_map + 0 * feat_map + feat]) * precision);
                    float y = sigmoid(((float)Output[a * no * feat_map + 1 * feat_map + feat]) * precision);

                    unsigned int grid_x_shift = feat % feat_nx;
                    unsigned int grid_y_shift = feat / feat_nx;

                    // x=(x*2-0.5+(float)grid_x_shift)*(float)strides[index];
                    // y=(y*2-0.5+(float)grid_y_shift)*(float)strides[index];
                    int tmp_x = (int)(x * 2 * strides[index]) + grid_x_shift * strides[index] - strides[index] / 2;
                    int tmp_y = (int)(y * 2 * strides[index]) + grid_y_shift * strides[index] - strides[index] / 2;

                    bbxs->bbs[bbxs->num_bb].center_x = tmp_x;
                    bbxs->bbs[bbxs->num_bb].center_y = tmp_y;
                    bbxs->bbs[bbxs->num_bb].x = tmp_x; /* convert to left-top later*/
                    bbxs->bbs[bbxs->num_bb].y = tmp_y;

                    float w = sigmoid(((float)Output[a * no * feat_map + 2 * feat_map + feat]) * precision);
                    float h = sigmoid(((float)Output[a * no * feat_map + 3 * feat_map + feat]) * precision);
                    w = w * w * 4 * anchorWH[a].w;
                    h = h * h * 4 * anchorWH[a].h;
                    bbxs->bbs[bbxs->num_bb].w = (int16_t)w;
                    bbxs->bbs[bbxs->num_bb].h = (int16_t)h;

                    bbxs->num_bb++; // add num_bb
                }
            }
            // Check if there is still space to store BB
            if (bbxs->num_bb >= MAX_BB)
            {
                printf("Reached Max BB number...\n");
                return;
            }
        }
    }
}

/*******************************************************************************************************************************************/

void Yolo_postprocess_unsigned(int W, int H, unsigned char output_1[], unsigned char output_2[], unsigned char output_3[],
                             float scale_1, float scale_2, float scale_3, float conf_threshold, bboxs_t *bbxs)
{
    bbxs->num_bb = 0;
    // predifined yolo strides
    unsigned int strides[3] = {8, 16, 32};
    // predifined yolo anchor
    anchorWH_t anchorWH_1[3] = {{10.0, 13.0},
                                {16.0, 30.0},
                                {33.0, 23.0}};
    anchorWH_t anchorWH_2[3] = {{30.0, 61.0},
                                {62.0, 45.0},
                                {59.0, 119.0}};
    anchorWH_t anchorWH_3[3] = {{116.0, 90.0},
                                {156.0, 198.0},
                                {373.0, 326.0}};

    // for 3 output accumulate bbox by loop the 3 output
    getBboxes_unsigned(0, W, H, 3, anchorWH_1, strides, output_1, scale_1, conf_threshold, bbxs);
    getBboxes_unsigned(1, W, H, 3, anchorWH_2, strides, output_2, scale_2, conf_threshold, bbxs);
    getBboxes_unsigned(2, W, H, 3, anchorWH_3, strides, output_3, scale_3, conf_threshold, bbxs);

    sortBboxDesc(bbxs);
    convertCoordBboxes(bbxs); // convert yolo-out center(x,y,w,h) to left-top(x,y,w,h)
    non_max_suppress(bbxs);
}

void getBboxes_unsigned(unsigned int index, unsigned int W, unsigned int H, unsigned int na, anchorWH_t *anchorWH, unsigned int *strides,
                        unsigned char *Output, float precision, float conf_thred, bboxs_t *bbxs)
{
    unsigned int feat_nx = W / strides[index];
    unsigned int feat_ny = H / strides[index];
    unsigned int no = (unsigned int)(CLASS_NUM + 5);

    // na*no*ny*nx
    unsigned int feat_map = feat_ny * feat_nx;
    // na = 3 (number of anchor)
    for (unsigned int a = 0; a < na; a++)
    {
        for (unsigned int feat = 0; feat < feat_map; feat++)
        {
            float score1 = sigmoid(((float)Output[a * no * feat_map + 4 * feat_map + feat] - 128) * precision);
            if (score1 > conf_thred)
            {
                short int max_class_prob = 0;
                unsigned int cls = 0;
                for (unsigned int o = 5; o < no; o++)
                {
                    short int tmp_out_cls = (short int)Output[a * no * feat_map + o * feat_map + feat] - 128;
                    if (tmp_out_cls > max_class_prob)
                    {
                        max_class_prob = tmp_out_cls;
                        cls = o - 5; // 确定该 box 属于哪个类，并赋予类编号（从 0 开始）
                                     // 若只有一类，则 cls == 0，且该 for 循环只会执行 1 次即退出
                    }
                }
                float score_cls = sigmoid(((float)Output[a * no * feat_map + (cls + 5) * feat_map + feat] - 128) * precision);

                if (1)
                {
                    bbxs->bbs[bbxs->num_bb].class = (int8_t)cls;
                    bbxs->bbs[bbxs->num_bb].score_prob = score1;
                    bbxs->bbs[bbxs->num_bb].score_cls = score_cls;
                    bbxs->bbs[bbxs->num_bb].score = bbxs->bbs[bbxs->num_bb].score_prob * bbxs->bbs[bbxs->num_bb].score_cls;
                    bbxs->bbs[bbxs->num_bb].alive = 1;

                    float x = sigmoid(((float)Output[a * no * feat_map + 0 * feat_map + feat] - 128) * precision);
                    float y = sigmoid(((float)Output[a * no * feat_map + 1 * feat_map + feat] - 128) * precision);

                    unsigned int grid_x_shift = feat % feat_nx;
                    unsigned int grid_y_shift = feat / feat_nx;

                    // x=(x*2-0.5+(float)grid_x_shift)*(float)strides[index];
                    // y=(y*2-0.5+(float)grid_y_shift)*(float)strides[index];
                    int tmp_x = (int)(x * 2 * strides[index]) + grid_x_shift * strides[index] - strides[index] / 2;
                    int tmp_y = (int)(y * 2 * strides[index]) + grid_y_shift * strides[index] - strides[index] / 2;

                    bbxs->bbs[bbxs->num_bb].center_x = tmp_x;
                    bbxs->bbs[bbxs->num_bb].center_y = tmp_y;
                    bbxs->bbs[bbxs->num_bb].x = tmp_x; /* convert to left-top later*/
                    bbxs->bbs[bbxs->num_bb].y = tmp_y;

                    float w = sigmoid(((float)Output[a * no * feat_map + 2 * feat_map + feat] - 128) * precision);
                    float h = sigmoid(((float)Output[a * no * feat_map + 3 * feat_map + feat] - 128) * precision);
                    w = w * w * 4 * anchorWH[a].w;
                    h = h * h * 4 * anchorWH[a].h;
                    bbxs->bbs[bbxs->num_bb].w = (int16_t)w;
                    bbxs->bbs[bbxs->num_bb].h = (int16_t)h;

                    bbxs->num_bb++; // add num_bb
                }
            }
            // Check if there is still space to store BB
            if (bbxs->num_bb >= MAX_BB)
            {
                printf("Reached Max BB number...\n");
                return;
            }
        }
    }
}
/*******************************************************************************************************************************************/

/* Reorganize the alive bbxs:
    step 1: update "bbxs->num_bb" & Reorganize alive bboxes
    step 2: sort alive bboxes
*/
void update_Bboxes(bboxs_t *bbxs)
{
    int aliveBbox_num = 0;
    for (int i = 0; i < bbxs->num_bb; i++)
    {
        if (bbxs->bbs[i].alive)
            bbxs->bbs[aliveBbox_num++] = bbxs->bbs[i];
    }
    bbxs->num_bb = aliveBbox_num;

    sortBboxDesc(bbxs);
}

void sortBboxDesc(bboxs_t *bbxs)
{
    /* sort */
    bbox_t temp;
    int changed = 0;
    do
    {
        changed = 0;
        for (int i = 0; i < (bbxs->num_bb - 1); i++)
        {
            if (bbxs->bbs[i].score < bbxs->bbs[i + 1].score)
            {
                temp = bbxs->bbs[i];
                bbxs->bbs[i] = bbxs->bbs[i + 1];
                bbxs->bbs[i + 1] = temp;
                changed = 1;
            }
        }
    } while (changed); // this is to sort by score DESC
}

void convertCoordBboxes(bboxs_t *boundbxs)
{
    for (int counter = 0; counter < boundbxs->num_bb; counter++)
    {
        // Set Alive for non max this should be done somewhere else
        boundbxs->bbs[counter].x = boundbxs->bbs[counter].x - (boundbxs->bbs[counter].w / 2); // May get value < 0
        boundbxs->bbs[counter].y = boundbxs->bbs[counter].y - (boundbxs->bbs[counter].h / 2);
    }
}

void non_max_suppress(bboxs_t *boundbxs)
{
    int idx, idx_int;

    for (int class_idx = 0; class_idx < CLASS_NUM; ++class_idx)
    {
        for (idx = 0; idx < boundbxs->num_bb; idx++)
        {
            if (boundbxs->bbs[idx].class == class_idx)
            {
                // check if rect has been removed (-1)
                if (boundbxs->bbs[idx].alive == 0)
                    continue;

                for (idx_int = 0; idx_int < boundbxs->num_bb; idx_int++)
                {
                    if (boundbxs->bbs[idx_int].class == class_idx)
                    {
                        if (boundbxs->bbs[idx_int].alive == 0 || idx_int == idx)
                            continue;

                        // check the intersection between rects
                        int intersection = rect_intersect_area(boundbxs->bbs[idx].x, boundbxs->bbs[idx].y, boundbxs->bbs[idx].w, boundbxs->bbs[idx].h,
                                                               boundbxs->bbs[idx_int].x, boundbxs->bbs[idx_int].y, boundbxs->bbs[idx_int].w, boundbxs->bbs[idx_int].h);
                        if (intersection >= NON_MAX_THRES)
                        { // is non-max
                            // supress the one that has lower score that is alway the internal index, since the input is sorted
                            boundbxs->bbs[idx_int].alive = 0;
                        }
                    }
                }
            }
        }
    }

    /* DYX : reorganize the alive bbxs & update "bbxs->num_bb"
       This step is useful after NMS */
    update_Bboxes(boundbxs);
}

/**
 * @brief
 *
 * @param all_bboxes
 * @param color 0 for White, 1 for Red, 2 for Green, 3 for Blue, 4 for Black
 */
void WriteBboxToImage(bboxs_t *bbxs, int all_bboxes, unsigned char *img, int W, int H, int C, char *imgName, int color)
{
    if (bbxs->num_bb == 0)
        return;

    for (int i = 0; i < bbxs->num_bb; ++i)
    {
        drawBboxes(bbxs, i, img, W, H, C, color);
        if (all_bboxes == 0)
            break;
    }

    // Save Images to Local
    printf("Saving image to %s\n", imgName);
    if (C == 1)
        WriteImageToFile(imgName, W, H, C, img, GRAY_SCALE_IO);
    else
        WriteImageToFile(imgName, W, H, C, img, RGB888_IO);
}

// void WriteBboxToImage(bboxs_t *bbxs, int all_bboxes, unsigned char *img, int W, int H, int C, int color)
// {
//     if (bbxs->num_bb == 0)
//         return;

//     for (int i = 0; i < bbxs->num_bb; ++i)
//     {
//         drawBboxes(bbxs, i, img, W, H, C, color);
//         if (all_bboxes == 0)
//             break;
//     }
// }


void drawBboxes(bboxs_t *boundbxs, int counter, uint8_t *img, int W, int H, int C, int color)
{
    int16_t x = (boundbxs->bbs[counter].x > 0 ? boundbxs->bbs[counter].x : 0);
    int16_t y = (boundbxs->bbs[counter].y > 0 ? boundbxs->bbs[counter].y : 0);
    int16_t w = boundbxs->bbs[counter].w;
    int16_t h = boundbxs->bbs[counter].h;

    if (C == 1)
        DrawRectangle(img, H, W, x, y, w, h, 255);
        
    else if (C == 3)
    {
        switch (color)
        {
        case 0: /* white */
            DrawRectangleRGB(img, H, W, x, y, w, h, 255, 255, 255);
            break;
        case 1: /* red */
            DrawRectangleRGB(img, H, W, x, y, w, h, 255, 0, 0);
            break;
        case 2: /* green */
            DrawRectangleRGB(img, H, W, x, y, w, h, 0, 255, 0);
            break;
        case 3: /* blue */
            DrawRectangleRGB(img, H, W, x, y, w, h, 0, 0, 255);
            break;
        case 4: /* black */
            DrawRectangleRGB(img, H, W, x, y, w, h, 0, 0, 0);
            break;
        default:
            break;
        }
    }
}

int rect_intersect_area(short a_x, short a_y, short a_w, short a_h,
                        short b_x, short b_y, short b_w, short b_h)
{ // here body_detection x,y,w,h is different from yolo (x,y,w,h)
    int x = MAX(a_x, b_x);
    int y = MAX(a_y, b_y);

    int size_x = MIN(a_x + a_w, b_x + b_w) - x;
    int size_y = MIN(a_y + a_h, b_y + b_h) - y;

    if (size_x <= 0 || size_y <= 0)
        return 0;
    else
        return size_x * size_y;
}

float sigmoid(float x)
{
    if (x < 0.5 && x > -0.5)
    {
        return x / 4.0 + 0.5;
    }
    else if (x >= 0.5 && x <= 5.5)
    {
        int idx = (int)(200.0 * x - 100.0);
        return sigmoid_table[idx];
    }
    else if (x <= -0.5 && x >= -5.5)
    {
        int idx = (int)(-200.0 * x - 100.0); // Abs(x)
        return 1.0 - sigmoid_table[idx];
    }
    else if (x > 6)
    {
        return 1.0;
    } // avoid neg_overflow
    else
    {
        return x < 0 ? 0.0 : 1.0;
    }
}

float sigmoidFIX(short int x, unsigned int precision)
{
    // FIX version, similar to sigmoid float
    short int low = 1 << (precision - 1);   // 0.5
    short int high = 11 << (precision - 1); // 5.5
    if (x < low && x > -low)
    {
        return FIX2FP((x >> 2), precision) + 0.5;
    }
    else if (x >= low && x <= high)
    {
        int idx = (int)((float)(200 * x) / (float)(1 << precision)) - 100;
        return sigmoid_table[idx];
    }
    else if (x <= -low && x >= -high)
    {
        int idx = -(int)((float)(200 * x) / (float)(1 << precision)) - 100; // Abs(x)
        return 1.0 - sigmoid_table[idx];
    }
    else if (x > (6 << precision))
    {
        return 0.0;
    } // avoid neg_overflow
    else
    {
        return x < 0 ? 0.0 : 1.0;
    }
}

void printBboxes(bboxs_t *boundbxs)
{
    printf("\n\n=======================================================================");
    printf("\n                         Detected Bounding boxes                         ");
    printf("\n=======================================================================\n");
    printf("BoudingBox:  score_prob     score_cls     class     x     y     w     h    ");
    printf("\n-----------------------------------------------------------------------\n");

    for (int counter = 0; counter < boundbxs->num_bb; counter++)
    {
        if (boundbxs->bbs[counter].alive)
            printf("bbox[%2d] :      %.5f       %.5f        %2d   %3d   %3d   %3d   %3d\n",
                    counter,
                    boundbxs->bbs[counter].score_prob,
                    boundbxs->bbs[counter].score_cls,
                    boundbxs->bbs[counter].class,
                    boundbxs->bbs[counter].x, // defferent from body_detection
                    boundbxs->bbs[counter].y,
                    boundbxs->bbs[counter].w,
                    boundbxs->bbs[counter].h);
    }

    printf("-----------------------------------------------------------------------\n\n");
}
