#include "257_vibuf.h"

static void scTag2(u_long128 *q, void *addr, u_int id, u_int qwc)
{
    *(u_long *)q = (u_long)(u_int)addr << 32 | (u_long)id << 28 | (u_long)qwc;
}
