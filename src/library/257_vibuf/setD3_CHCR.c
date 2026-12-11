#include "257_vibuf.h"
#include "ee_macros.h"

/* DMAC D_ENABLER / D_ENABLEW (Sony eeregs.h): suspend all channels while CHCR is written. */
#define D_ENABLER ((volatile u_int *)0x1000f520)
#define D_ENABLEW ((volatile u_int *)0x1000f590)
#define D_ENABLE_SUSPEND 0x10000

/* Profile note: assembler 2.10-ee-001003-1 (the only one that moves the final ei into the jr
   delay slot, as the original has). */
static void setD3_CHCR(u_int val)
{
    EE_DI();
    *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
    *D3_CHCR = val;
    *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    EE_EI();
}
