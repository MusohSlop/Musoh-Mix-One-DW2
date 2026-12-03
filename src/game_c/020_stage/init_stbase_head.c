#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
/* stage.c: init_stbase_head */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {
    u128 q;
    u64 l[2];
    unsigned int w[4];
} Quad;
typedef struct {
    int a, b;
    Quad *last;
    int d;
    Quad *start;
} PacketInfo;

extern PacketInfo Pinf;
extern Quad *sceVif1PkReserve(void *packet, int qwc);

Quad *init_stbase_head(void *packet, int addr)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* (no caller on the PC: the cells are written as the program reads them, draw_one_cell's draw_one_cell_image;
       the room and the counts as below, without the VIF's UNPACK and the GIF tags) */
    Quad *p = d2_reserve(packet, 24);
    (void)addr;
    __builtin_memset(p, 0, 6 * sizeof(Quad));
    Pinf.last = p;
    Pinf.b += 5;
    return p;
#else
    Quad *p = sceVif1PkReserve(packet, 24);
    unsigned int unpack;

    p[0].q = (u128){0};
    unpack = Pinf.b | 0x6c000000;
    p[0].w[3] = unpack | 0x58000;
    p[1].q = (u128){0};
    p[2].l[0] = 0x1000000000000002ULL;
    p[2].l[1] = 14;
    p[3].q = (u128){0};
    p[4].q = (u128){0};
    p[5].l[0] = addr | (0xc479ULL << 46);
    p[5].l[1] = 0x412;
    p[1].w[1] = 1;
    p[1].w[0] = 1;
    p[3].w[2] = 9;
    p[4].w[2] = 7;
    Pinf.last = p;
    Pinf.b += 5;
    return p;
#endif
}
