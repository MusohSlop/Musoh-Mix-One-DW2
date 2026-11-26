// Shared with main polling; InitOpening registers this ISR via AddIntcHandler at 0x2e203c.
extern volatile int _16_GLOBAL_$N$g_pad$g_nVSyncCount;
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#include "ee_macros.h"
/* SLUS_200.79: the handler ends with EI() before its return. */
int VSyncStartHandler__16_GLOBAL_$N$g_padi(int interrupt){if(interrupt==2)_16_GLOBAL_$N$g_pad$g_nVSyncCount--;EE_EI();return -1;}
#else
int VSyncStartHandler__16_GLOBAL_$N$g_padi(int interrupt){if(interrupt==2)_16_GLOBAL_$N$g_pad$g_nVSyncCount--;return -1;}
#endif
