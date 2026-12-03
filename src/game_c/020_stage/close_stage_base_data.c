#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
/* stage.c: close_stage_base_data */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {
    u128 q;
    u64 l[2];
    unsigned int w[4];
} Quad;
typedef struct {
    int a, b;
    unsigned int *last;
    int d;
    Quad *start;
} PacketInfo;

extern PacketInfo Pinf;
extern int Blk_num;
extern Quad *sceVif1PkReserve(void *packet, int qwc);

void close_stage_base_data(void *packet)
{
    Quad *p = Pinf.start;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    Quad *end = d2_reserve(packet, 4);
#else
    Quad *end = sceVif1PkReserve(packet, 4);
#endif
    int size = end - p;

    Pinf.last[20] |= 0x8000;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* PC: with the stage drawn natively the cells were written as the program reads them (draw_one_cell):
           the count, and the batch handed to the natives (port/src/native_stage.c) */
        extern int dw2_native_on(const char *family);
        extern void dw2_native_cell_image(void *start, void *end);
        if (dw2_native_on("stage")) {
            p[2].q = (u128){0};
            p[2].w[0] = Blk_num;
            end->q = (u128){0};
            Blk_num = 0;
            dw2_native_cell_image(p, end);
            return;
        }
    }
    (void)size;
    Blk_num = 0;    /* (without the stage natives nothing reads a cells batch: no VU1 since Step 6) */
#else
    p->q = (u128){0};
    p->w[0] = size | 0x10000000;
    p->w[3] = 0x01000404;
    p++;
    p->q = (u128){0};
    p->w[3] = 0x6c018000;
    p++;
    p->q = (u128){0};
    p->w[0] = Blk_num;
    end->q = (u128){0};
    end->w[0] = 0x17000000;
    Blk_num = 0;
#endif
}
