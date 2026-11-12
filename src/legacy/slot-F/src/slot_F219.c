// Shared with main polling; InitOpening registers this ISR via AddIntcHandler at 0x2e203c.
extern volatile int _16_GLOBAL_$N$g_pad$g_nVSyncCount;
int VSyncStartHandler__16_GLOBAL_$N$g_padi(int interrupt){if(interrupt==2)_16_GLOBAL_$N$g_pad$g_nVSyncCount--;return -1;}
