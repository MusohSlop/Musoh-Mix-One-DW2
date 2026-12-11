#include "257_vibuf.h"

static int getFIFOindex(ViBuf *f, void *addr)
{
    if ((u_int)addr == DmaAddr(f->n * sizeof(u_long128) + (u_int)f->tag + sizeof(u_long128)))
        return 0;
    return ((u_int)addr - (u_int)f->data) / VIBUF_ELM_SIZE;
}
