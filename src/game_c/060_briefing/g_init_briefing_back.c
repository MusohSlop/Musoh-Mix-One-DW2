/* briefing.c: g_init_briefing_back */
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define BACK_H 256 /* SLES_500.57: PAL screen */
#else
#define BACK_H 216
#endif
typedef unsigned long long u64;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct GourVertex {
    u16 x, y;
    int z;
    u64 rgbaq;              /* colour of the next vertex */
} GourVertex;
typedef struct GourPacket {
    u64 tag;
    u64 rgbaq;              /* colour of vertex 0 */
    GourVertex vertex[4];
} GourPacket;
typedef struct BackPacket {
    unsigned int dma[4];
    u64 giftag[2];
    GourPacket gour;
} BackPacket;

extern u64 GR_TAG[2];
extern volatile int gScreenX, gScreenY;
extern void FlushCache(int);
extern void init_gour(GourPacket *packet, int count);

static __inline__ void set_gour_xyz(GourPacket *p, int *v, int z)
{
    p->vertex[0].x = v[0]; p->vertex[0].y = v[1]; p->vertex[0].z = z;
    p->vertex[1].x = v[2]; p->vertex[1].y = v[1]; p->vertex[1].z = z;
    p->vertex[2].x = v[0]; p->vertex[2].y = v[3]; p->vertex[2].z = z;
    p->vertex[3].x = v[2]; p->vertex[3].y = v[3]; p->vertex[3].z = z;
}

void g_init_briefing_back(BackPacket *packet)
{
    int rect[4];
    GourPacket *gour;

#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: no VIF quadword or GIF tag (d2s's background recorder reads the quad after them) */
#else
    packet->dma[0] = 0x11000000;
    packet->dma[2] = 0;
    packet->dma[1] = 0;
    packet->giftag[0] = GR_TAG[0] + 1;
    packet->giftag[1] = GR_TAG[1];
    packet->dma[3] = 0x50000006;
#endif
    gour = &packet->gour;
    init_gour(gour, 1);
    rect[0] = gScreenX * 16;
    rect[1] = gScreenY * 16;
    rect[2] = (gScreenX + 640) * 16;
    rect[3] = (gScreenY + BACK_H) * 16;
    set_gour_xyz(gour, rect, 0);
    gour->vertex[2].rgbaq = 1ULL << 32;
    gour->vertex[1].rgbaq = 1ULL << 32;
    gour->vertex[0].rgbaq = 1ULL << 32;
    gour->rgbaq = 1ULL << 32;
}
