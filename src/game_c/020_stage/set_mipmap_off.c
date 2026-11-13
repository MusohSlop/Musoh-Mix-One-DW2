#include "020_stage.h"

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
