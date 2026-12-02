#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define CINE_Y_SHIFT 0x140 /* PAL: bars 20 lines further out */
#else
#define CINE_Y_SHIFT 0
#endif
#include "059_evefunc.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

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
    u64 alpha, alpha_reg;             /* GS TEST_2 value and register address. */
    CineTile tile[2];
} CineData;

typedef struct CineManager {
    unsigned int active, count, mode, step;
} CineManager;

enum {
    GS_XY_PIXEL = 16,
    CINE_BAR_HEIGHT = 32
};

extern CineData _sCineData[2];
extern CineManager _sCineMger;

void g_EventSetCinemaScope(sceVif1Packet *packet, int index)
{
    if (_sCineMger.step) {
        if (_sCineMger.mode) {
            _sCineMger.mode--;
        }
        if (_sCineMger.active) {
            CineTile *upper = &_sCineData[index].tile[0];
            CineTile *lower = &_sCineData[index].tile[1];

            upper->x1 = 0x9400;
            upper->y1 = 0x7b40 - CINE_Y_SHIFT - _sCineMger.mode * CINE_BAR_HEIGHT / _sCineMger.step * GS_XY_PIXEL;
            upper->z1 = 0xffff;
            lower->x0 = 0x6c00;
            lower->y0 = 0x84c0 + CINE_Y_SHIFT + _sCineMger.mode * CINE_BAR_HEIGHT / _sCineMger.step * GS_XY_PIXEL;
            lower->z0 = 0xffff;
        } else {
            CineTile *upper = &_sCineData[index].tile[0];
            CineTile *lower = &_sCineData[index].tile[1];

            upper->x1 = 0x6c00;
            upper->y1 = 0x7940 - CINE_Y_SHIFT + _sCineMger.mode * CINE_BAR_HEIGHT / _sCineMger.step * GS_XY_PIXEL;
            upper->z1 = 0xffff;
            lower->x0 = 0x6c00;
            lower->y0 = 0x84c0 + CINE_Y_SHIFT - _sCineMger.mode * CINE_BAR_HEIGHT / _sCineMger.step * GS_XY_PIXEL;
            lower->z0 = 0xffff;
        }
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* NO BLACK BARS IN EVENTS (0x2a1cf8: the cheat holds the bars' count at its start, a line or two of bar):
       the bars are counted as always and not drawn */
    if (MOD_ON(NO_BLACK_BARS))
        return;
    {   /* the bars as the renderer's draws, in the order of their packet (docs/pc_port/native/layouts/fade_screen.md) */
        CineData *c = &_sCineData[index];
        int i;
        d2_open(c, sizeof(CineData) / sizeof(u128));
        d2_tag(0, 0);                   /* TEST_2 */
        d2_ad((int)c->alpha_reg, c->alpha);
        d2_tag_end();
        for (i = 0; i < 2; i++) {       /* two tiles: PRIM, RGBAQ, two XYZ2 */
            CineTile *t = &c->tile[i];
            d2_tag(0, 0);
            d2_word(0, t->primitive);
            d2_word(1, t->color);
            d2_word(5, D2_XYZ(t->x0, t->y0, t->z0));
            d2_word(5, D2_XYZ(t->x1, t->y1, t->z1));
            d2_tag_end();
        }
        d2_close(packet);
    }
#else
    sceVif1PkRef(packet, &_sCineData[index], sizeof(CineData) / sizeof(u128), 0, 0, 0);
#endif
}
