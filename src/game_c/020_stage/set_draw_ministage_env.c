#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register write handed to the natives (port/src/native_stage.c, dw2_native_gs) */
extern int dw2_native_gs(void *, int);
void set_draw_ministage_env(void *pk, int ztest)
{
    StageQword *q = sceVif1PkReserve(pk, 20);
    q[2].d[0] = 0x1000000000008001ULL;
    q[2].d[1] = 14;
    q[3].d[0] = ztest ? 0x5000f : 0x5100f;
    q[3].d[1] = 72;
    dw2_native_gs(q, 1);
}
#else

void set_draw_ministage_env(void *pk, int ztest)
{
    StageQword *q = sceVif1PkReserve(pk, 20);

    q->d[0] = 0;
    q->d[1] = 0;
    q->w[0] = 0x10000004;
    q++;
    q->d[1] = 0;
    q->w[3] = 0x6c028000;
    q->d[0] = 0;
    q++;
    q->d[0] = 0x1000000000008001ULL;
    q->d[1] = 14;
    q++;
    if (ztest)
        q->d[0] = 0x5000f;
    else
        q->d[0] = 0x5100f;
    q->d[1] = 72;
    q++;
    q->d[0] = 0;
    q->w[0] = 0x14000408;
    q->d[1] = 0;
}
#endif
