#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register writes handed to the natives, which make the VIF's words for them only when the stage is
   not drawn natively (port/src/native_stage.c, dw2_native_gs) */
extern int dw2_native_gs(void *, int);
void set_mipmap_off(void *pk)
{
    StageQword *q = sceVif1PkReserve(pk, 24);
    q[2].d[0] = 0x1000000000008002ULL;
    q[2].d[1] = 14;
    q[3].d[0] = 96;
    q[3].d[1] = 21;
    q[4].d[0] = 128;
    q[4].d[1] = 59;
    dw2_native_gs(q, 2);
}
#else

void set_mipmap_off(void *pk)
{
    StageQword *q = sceVif1PkReserve(pk, 24);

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
    q->d[0] = 96;
    q->d[1] = 21;
    q++;
    q->d[0] = 128;
    q->d[1] = 59;
    q++;
    q->d[0] = 0;
    q->w[0] = 0x14000408;
    q->d[1] = 0;
}
#endif
