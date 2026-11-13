#include "059_evefunc.h"

typedef struct CineTile {
    unsigned long long head[3];
    unsigned long long color;
    unsigned short x0, y0;
    unsigned int z0;
    unsigned short x1, y1;
    unsigned int z1;
} CineTile;

typedef struct CineData {
    unsigned int header[4];
    unsigned long long giftag[2];
    unsigned long long alpha, alpha_reg;
    CineTile tile[2];
} CineData;

typedef struct CineManager {
    unsigned int active;
    unsigned int count;
    unsigned int mode;
    unsigned int step;
} CineManager;

extern CineData _sCineData[2];
extern CineManager _sCineMger;

void g_EventSetCinemaScope(sceVif1Packet *packet, int index)
{
    unsigned int offset;
    CineTile *upper;
    CineTile *lower;

    if (_sCineMger.step) {
        if (_sCineMger.mode)
            _sCineMger.mode--;
        if (_sCineMger.active) {
            upper = &_sCineData[index].tile[0];
            lower = &_sCineData[index].tile[1];
            upper->x1 = 0x9400;
            upper->z1 = 0xffff;
            offset = (_sCineMger.mode * 32 / _sCineMger.step) * 16;
            upper->y1 = 0x7b40 - offset;
            lower->x0 = 0x6c00;
            lower->z0 = 0xffff;
            lower->y0 = 0x84c0 + offset;
        } else {
            upper = &_sCineData[index].tile[0];
            lower = &_sCineData[index].tile[1];
            upper->x1 = 0x6c00;
            upper->z1 = 0xffff;
            offset = (_sCineMger.mode * 32 / _sCineMger.step) * 16;
            upper->y1 = 0x7940 + offset;
            lower->x0 = 0x6c00;
            lower->z0 = 0xffff;
            lower->y0 = 0x84c0 - offset;
        }
    }
    sceVif1PkRef(packet, &_sCineData[index], 9, 0, 0, 0);
}
