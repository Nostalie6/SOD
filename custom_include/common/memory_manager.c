#include "memory_manager.h"
#include "pmsis.h"

extern pos_alloc_t pos_alloc_l1[1];
extern pos_alloc_t pos_alloc_l2[2];

void get_cl_L1_free_block()
{
    pos_alloc_t *a = &pos_alloc_l1[0];
    pos_alloc_chunk_t *pt = a->first_free;

    printf("\n======== Cluster L1 Memory allocator state: ============\n");
    for (pt = a->first_free; pt; pt = pt->next)
    {
        printf("Free Block at %8X, size: %8d bytes, Next: %8X ", (unsigned int)pt, pt->size, (unsigned int)pt->next);
        if (pt == pt->next)
        {
            printf(" CORRUPTED\n");
            break;
        }
        else
            printf("\n");
    }
    printf("=============================================\n\n");
}

void get_fc_L1_free_block()
{
    pos_alloc_t *a = &pos_alloc_l2[0];
    pos_alloc_chunk_t *pt = a->first_free;

    printf("\n======== FC L1 Memory allocator state: ============\n");
    for (pt = a->first_free; pt; pt = pt->next)
    {
        printf("Free Block at %8X, size: %8d bytes, Next: %8X ", (unsigned int)pt, pt->size, (unsigned int)pt->next);
        if (pt == pt->next)
        {
            printf(" CORRUPTED\n");
            break;
        }
        else
            printf("\n");
    }
    printf("=============================================\n\n");
}

void get_L2_free_block()
{
    pos_alloc_t *a = &pos_alloc_l2[1];
    pos_alloc_chunk_t *pt = a->first_free;

    printf("\n======== L2 Memory allocator state: ============\n");
    for (pt = a->first_free; pt; pt = pt->next)
    {
        printf("Free Block at %8X, size: %8d bytes, Next: %8X ", (unsigned int)pt, pt->size, (unsigned int)pt->next);
        if (pt == pt->next)
        {
            printf(" CORRUPTED\n");
            break;
        }
        else
            printf("\n");
    }
    printf("=============================================\n\n");
}

void measure_C_Code_L2_memory()
{
    printf("\n=============================================\n");
    printf("L2 size for C code : % 8d bytes\n", 0X180000 - (&pos_alloc_l2[1])->first_free->size);
    printf("=============================================\n\n");
}

/***********************************************************************************************************************/
