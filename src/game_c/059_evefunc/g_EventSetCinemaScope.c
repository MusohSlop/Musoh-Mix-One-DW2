#include "059_evefunc.h"

typedef struct CineTile {
    u64 tag[2], primitive, color;
    unsigned short x0, y0;
    union { unsigned int v; } z0;
    unsigned short x1;
    /* FAKEMATCH: y1 is accessed through a union (alias set 0) and z1 as a plain unsigned int, so
       in sched1 z1's store conflicts with no lower-tile store while the lower stores still
       follow y1. With z0 also stored as a pointer in the active arm, 0xffff's priority drops
       from 4 to 3 and the lower-tile address add issues before it (original v0 for 0xffff). */
    union { unsigned short v; } y1;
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
    /* FAKEMATCH: ist, kk and cc are the inactive arm's step, 0xffff and 0x6c00. Their setters in the
       mode block below are folded away by combine (x << 1 & 1 is 0 by nonzero bits), which leaves a
       zero-byte (use) at that block's head, so each becomes a global pseudo without a longer life.
       Global-alloc then orders them by priority after the locals: step a3, 0xffff t0, 0x6c00 t1. */
    unsigned int ist, kk, cc;
    if (_sCineMger.step) {
        if (_sCineMger.mode) {
            ist = _sCineMger.mode & 1;
            kk = _sCineMger.mode & 2;
            cc = _sCineMger.mode & 4;
            _sCineMger.mode = _sCineMger.mode - 1 + ((ist << 1) & 1) + ((kk << 1) & 1) + ((cc << 1) & 1);
        }
        if (_sCineMger.active) {
            unsigned int height;
            unsigned int offset;
            CineTile *upper = &_sCineData[index].tile[0];
            CineTile *lower = &_sCineData[index].tile[1];
            unsigned int step;
            upper->x1 = 0x9400;
            step = _sCineMger.step;
            height = _sCineMger.mode * CINE_BAR_HEIGHT / step;
            offset = height * GS_XY_PIXEL;
            upper->y1.v = 0x7b40 - offset;
            upper->z1 = 0xffff;
            *(void **)&lower->z0 = (void *)0xffff;
            lower->y0 = 0x84c0 + offset;
            lower->x0 = 0x6c00;
            /* FAKEMATCH: never is 0 or 1, so the store is dead (combine folds it, flow2 deletes the
               block). Until then step is live into that block, so it is a global pseudo: local-alloc
               places the arm's constants first and global-alloc then gives step the original register. */
            { int never = step != 0; if (never & 2) *(unsigned int *)step = 0; }
        } else {
            unsigned int height;
            unsigned int offset;
            CineTile *upper = &_sCineData[index].tile[0];
            CineTile *lower = &_sCineData[index].tile[1];
            cc = 0x6c00;
            upper->x1 = cc;
            ist = _sCineMger.step;
            height = _sCineMger.mode * CINE_BAR_HEIGHT / ist;
            offset = height * GS_XY_PIXEL;
            upper->y1.v = 0x7940 + offset;
            kk = 0xffff;
            upper->z1 = kk;
            lower->z0.v = kk;
            lower->y0 = 0x84c0 - offset;
            lower->x0 = cc;
        }
    }
    sceVif1PkRef(packet, &_sCineData[index], sizeof(CineData) / sizeof(u128), 0, 0, 0);
}
