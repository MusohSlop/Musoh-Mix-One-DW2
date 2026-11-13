/* Not including 217_devvu1.h: that header declares this function as its callers in devvu1.c
   see it (result buffer first). The definition returns a 16-byte, 8-byte-aligned quadword by
   value (struct return: the original returns the hidden result pointer in v0 and copies the
   result with two ld/sd). */
#include "ee_macros.h"

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef struct { u_long lo, hi; } sceDevVuQword;

/* Read one quadword from VU0 data memory at addr: save vi1/vf1, vlqi, restore. */
static sceDevVuQword sceVu0MemReadQ(u_short addr)
{
    u_int vi1;
    u_long128 vf1, d;
    sceDevVuQword r;

    EE_CFC2_VI(vi1, 1);
    EE_QMFC2_VF(vf1, 1);
    EE_CTC2_VI(addr, 1);
    EE_VLQI_VF1_VI1();
    EE_QMFC2_VF(d, 1);
    EE_CTC2_VI(vi1, 1);
    EE_QMTC2_VF(vf1, 1);
    *(u_long128 *)&r = d;
    return r;
}
