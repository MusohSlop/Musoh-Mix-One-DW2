#include "257_vibuf.h"

int kpmViBufStopDMA(ViBuf *f)
{
    WaitSema(f->sema);
    f->isActive = 0;
    setD4_CHCR((0 << 8) | (1 << 2) | 1);
    f->env.d4madr = *D4_MADR;
    f->env.d4tadr = *D4_TADR;
    f->env.d4qwc = *D4_QWC;
    f->env.d4chcr = *D4_CHCR;
    while (*IPU_CTRL & 0xf0)
        ;
    setD3_CHCR(0);
    f->env.d3madr = *D3_MADR;
    f->env.d3qwc = *D3_QWC;
    f->env.d3chcr = *D3_CHCR;
    f->env.ipubp = *IPU_BP;
    f->env.ipuctrl = *IPU_CTRL;
    SignalSema(f->sema);
    return 1;
}
