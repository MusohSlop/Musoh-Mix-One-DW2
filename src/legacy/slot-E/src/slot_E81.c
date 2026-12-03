#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union { u128 q;u64 d[2];u32 w[4]; } Qword;
extern void *sceVif1PkReserve(void *,int);
void set_env_4fs(void *packet) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    Qword *q=d2_reserve(packet,16);
#else
    Qword *q=sceVif1PkReserve(packet,16);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the room as before; no DMA tag, VIF quadword or GIF tag, only the CLAMP_2 pair */
    q+=3;
    q->d[0]=5;
    q->d[1]=9;
#else
    q->d[0]=0;q->d[1]=0;
    q->w[0]=0x10000003;
    ++q;
    q->q=(u128){0};
    q->w[3]=0x50000002;
    q->w[0]=0x11000000;
    ++q;
    q->d[0]=0x1000000000008001ULL;
    q->d[1]=14;
    ++q;
    q->d[0]=5;
    q->d[1]=9;
#endif
}
