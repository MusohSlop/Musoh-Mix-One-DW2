#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define CINE_Y_SHIFT 0x140 /* PAL: bars 20 lines further out */
#else
#define CINE_Y_SHIFT 0
#endif
#include "059_evefunc.h"

typedef struct CineTile {
    u64 tag[2], primitive, color;
    unsigned short x0, y0;
    unsigned int z0;
    unsigned short x1, y1;
    unsigned int z1;
} CineTile;

typedef struct CineData {
    unsigned int header[4];
    GifTag giftag;
    u64 alpha, alpha_reg;             /* TEST_2 value and GIF A+D selector. */
    CineTile tile[2];
} CineData;

typedef struct CineManager {
    unsigned int active, count, mode, step;
} CineManager;

enum {
    VIF_FLUSH = 0x11000000,
    VIF_DIRECT = 0x50000000,
    CINE_GIF_QWORDS = sizeof(CineData) / sizeof(u128) - 1,
    GIF_REG_AD = 14,
    GS_REG_TEST_2 = 0x48,
    GS_TEST_DEPTH_ALWAYS = (1 << 16) | (1 << 17),
    GS_TEST_ATST_NE = 7 << 1
};

extern CineData _sCineData[2];
extern CineManager _sCineMger;
extern void init_tile_tag(CineTile *, int);

void g_EventInitCinemaScope(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        CineData *frame = &_sCineData[i];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no VIF quadword or GIF tag (g_EventSetCinemaScope records TEST_2 and the tiles by field) */
        frame->alpha = GS_TEST_DEPTH_ALWAYS | GS_TEST_ATST_NE;
        frame->alpha_reg = GS_REG_TEST_2;
#else
        *(u128 *)&_sCineData[i].giftag = (u128){0};
        frame->header[2] = VIF_FLUSH;
        frame->giftag.nloop = 1;
        frame->giftag.eop = 1;
        frame->header[3] = VIF_DIRECT | CINE_GIF_QWORDS;
        frame->giftag.nreg = 1;
        frame->giftag.reg0 = GIF_REG_AD;
        frame->alpha = GS_TEST_DEPTH_ALWAYS | GS_TEST_ATST_NE;
        frame->alpha_reg = GS_REG_TEST_2;
        frame->header[0] = 0;
        frame->header[1] = 0;
#endif
        {
            CineTile *upper = &_sCineData[i].tile[0];
            init_tile_tag(upper, 1);
            upper->y0 = 0x7940 - CINE_Y_SHIFT;
            upper->y1 = 0x7b40 - CINE_Y_SHIFT;
            upper->color = 0x180010101ULL;
            upper->x0 = 0x6c00;
            upper->z0 = 65535;
            upper->x1 = 0x9400;
            upper->z1 = 65535;
        }
        {
            CineTile *lower = &_sCineData[i].tile[1];
            init_tile_tag(lower, 1);
            lower->color = 0x180010101ULL;
            lower->x0 = 0x6c00;
            lower->y0 = 0x84c0 + CINE_Y_SHIFT;
            lower->z0 = 65535;
            lower->x1 = 0x9400;
            lower->y1 = 0x86c0 + CINE_Y_SHIFT;
            lower->z1 = 65535;
        }
        frame->tile[0].primitive = 0x306;
        frame->tile[1].primitive = 0x306;
    }
    _sCineMger.active = 1;
    _sCineMger.count = 0;
    _sCineMger.mode = 0;
    _sCineMger.step = 0;
}
