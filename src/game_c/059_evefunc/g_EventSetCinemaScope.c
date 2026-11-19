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
        if (_sCineMger.mode)
            _sCineMger.mode--;
        if (_sCineMger.active) {
            unsigned int height = _sCineMger.mode * CINE_BAR_HEIGHT / _sCineMger.step;
            unsigned int offset;
            CineTile *upper = &_sCineData[index].tile[0];
            CineTile *lower = &_sCineData[index].tile[1];
            offset = height * GS_XY_PIXEL;
            upper->x1 = 0x9400;
            upper->z1 = 0xffff;
            upper->y1 = 0x7b40 - offset;
            lower->x0 = 0x6c00;
            lower->y0 = 0x84c0 + offset;
            lower->z0 = 0xffff;
        } else {
            unsigned int height;
            unsigned int offset;
            CineTile *upper = &_sCineData[index].tile[0];
            CineTile *lower = &_sCineData[index].tile[1];
            upper->x1 = 0x6c00;
            height = _sCineMger.mode * CINE_BAR_HEIGHT / _sCineMger.step;
            upper->z1 = 0xffff;
            offset = height * GS_XY_PIXEL;
            upper->y1 = 0x7940 + offset;
            lower->x0 = 0x6c00;
            lower->z0 = 0xffff;
            lower->y0 = 0x84c0 - offset;
        }
    }
    sceVif1PkRef(packet, &_sCineData[index], sizeof(CineData) / sizeof(u128), 0, 0, 0);
}
