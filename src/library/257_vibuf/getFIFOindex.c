#include "257_vibuf.h"

static int getFIFOindex(ViBuf *f, void *addr)
{
    if ((u_int)addr == DmaAddr(f->tag + (f->n + 1)))
        return 0;
    return ((u_int)addr - (u_int)f->data) / VIBUF_ELM_SIZE;
}
