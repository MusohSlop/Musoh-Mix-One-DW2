#include "098_feffect.h"

unsigned int *CEffect2D::SetFrameBuffTexReg(unsigned int *pkt, unsigned int addr)
{
    u64 *p;
    int tw = 10, th = 8;   /* 1024 x 256 frame buffer texture */
    unsigned int tbw = g_pDisplayInfo->width >> 6;

    *pkt++ = 0x10000003;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000003;
    p = (u64 *)pkt;
    p[0] = 0x1000000000008002ULL;
    p[1] = 14;
    p[2] = SCE_GS_SET_TEX0(addr >> 8, tbw, 0, tw, th, 0, 0, 0, 0, 0, 0, 0);
    p[3] = 6;
    p[4] = 96;
    p[5] = 20;
    return (unsigned int *)(p + 6);
}
