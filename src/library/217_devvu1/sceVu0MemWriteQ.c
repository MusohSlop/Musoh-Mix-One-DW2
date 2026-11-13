/* Not including 217_devvu1.h: that header declares this function as its callers in devvu1.c
   see it (u_long128 pointer). The definition takes a pointer to a 16-byte, 8-byte-aligned
   quadword: the original copies *data with two ld/sd into an aligned stack slot before the lq. */
#include "ee_macros.h"

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef struct { u_long lo, hi; } sceDevVuQword;

/* Write one quadword to VU0 data memory at addr: save vi1/vf1, vsqi, restore. */
static void sceVu0MemWriteQ(u_short addr, sceDevVuQword *data)
{
    u_int vi1;
    u_long128 vf1;
    sceDevVuQword d = *data;

    EE_CFC2_VI(vi1, 1);
    EE_QMFC2_VF(vf1, 1);
    EE_QMTC2_VF(*(u_long128 *)&d, 1);
    EE_CTC2_VI(addr, 1);
    EE_VSQI_VF1_VI1();
    EE_CTC2_VI(vi1, 1);
    EE_QMTC2_VF(vf1, 1);
}
