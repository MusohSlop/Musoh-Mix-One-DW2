/* port/src/runtime.c: the port runtime's core state (PC build only).

   The VU0/EE state the game's primitives run on (port/include/dw2_vu0.h), the EE kernel hooks a few primitives
   contain, and the report for stubbed functions. The VU0 microprogram (VU0_MPG_Start: sin, cos, atan2, rotation
   matrices) is not implemented yet: dw2_vu0_callms reports the call and leaves the registers as they are. */
#include "dw2_vu0.h"

int printf(const char *, ...);

dw2_vu0_state dw2_vu0;

void dw2_stub_report(const char *name)
{
    printf("[dw2] stub called: %s\n", name);
}

void dw2_vu0_callms(unsigned int address)
{
    static int reported;
    if (!reported++)
        printf("[dw2] VU0 microprogram call 0x%x (not implemented yet)\n", address);
}

int dw2_ee_syscall(int number)
{
    (void)number;
    return 0;
}

unsigned int dw2_ee_status(void)
{
    return 0x10000;   /* Status.EIE set: interrupts enabled */
}

void dw2_ee_di(void)
{
}

void dw2_ee_ei(void)
{
}
