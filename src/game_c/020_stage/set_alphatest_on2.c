#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register writes handed to the natives (port/src/native_stage.c, dw2_native_gs); the caller fills the
   blend before the stream reaches them */
extern int dw2_native_gs(void *, int);
StageQword *set_alphatest_on2(void *pk)
{
    StageQword *q = sceVif1PkReserve(pk, 24);
    q[2].d[0] = 0x1000000000008002ULL;
    q[2].d[1] = 14;
    q[3].d[0] = 0;
    q[3].d[1] = 67;
    q[4].d[0] = 0;
    q[4].d[1] = 61;
    dw2_native_gs(q, 2);
    return q + 3;
}
#else

StageQword *set_alphatest_on2(void *pk)
{
    StageQword *q = sceVif1PkReserve(pk, 24);
    StageQword *ret;

    q->d[0] = 0;
    q->d[1] = 0;
    q->w[0] = 0x10000005;
    q++;
    q->d[1] = 0;
    q->w[3] = 0x6c038000;
    q->d[0] = 0;
    q++;
    q->d[0] = 0x1000000000008002ULL;
    q->d[1] = 14;
    q++;
    q->d[0] = 0;
    ret = q;
    q->d[1] = 67;
    q++;
    q->d[0] = 0;
    q->d[1] = 61;
    q++;
    q->d[0] = 0;
    q->w[0] = 0x14000408;
    q->d[1] = 0;
    return ret;
}
#endif
