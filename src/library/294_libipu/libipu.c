#include "294_libipu.h"

void sceIpuStopDMA(sceIpuDmaEnv *env)
{
    *D4_CHCR = 1;
    env->d4madr = *D4_MADR;
    env->d4tadr = *D4_TADR;
    env->d4qwc = *D4_QWC;
    env->d4chcr = *D4_CHCR;
    while (*IPU_CTRL & 0xf0)
        ;
    *D3_CHCR = 0;
    env->d3madr = *D3_MADR;
    env->d3qwc = *D3_QWC;
    env->d3chcr = *D3_CHCR;
    env->ipubp = *IPU_BP;
    env->ipuctrl = *IPU_CTRL;
}

void sceIpuRestartDMA(sceIpuDmaEnv *env)
{
    u_int bp = env->ipubp;
    u_int fp = bp & 0x7f;
    u_int ifc = ((bp >> 16) & 3) + ((bp >> 8) & 0xf);
    u_int madr = env->d4madr - ifc * 16;
    u_int qwc = env->d4qwc + ifc;

    if (env->d3madr && env->d3qwc) {
        *D3_MADR = env->d3madr;
        *D3_QWC = env->d3qwc;
        *D3_CHCR = env->d3chcr | 0x100;
    }
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_CMD = fp;
    while ((int)*IPU_CTRL < 0)
        ;
    if (madr && qwc) {
        *D4_MADR = madr;
        *D4_TADR = env->d4tadr;
        *D4_QWC = qwc;
        *D4_CHCR = env->d4chcr | 0x100;
    }
}

int sceIpuSync(int mode, u_short timeout)
{
    int ret = 0;

    switch (mode) {
    case 0:
        while ((int)*IPU_CTRL < 0)
            ;
        ret = 0;
        break;
    case 1:
        ret = *IPU_CTRL >> 31;
        break;
    }
    return ret;
}
