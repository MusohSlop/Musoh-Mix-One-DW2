#ifndef DW2_365_INTR_H
#define DW2_365_INTR_H
/* intr.c (Sony EE libkernel): interrupt/DMA-handler and alarm wrappers around the kernel calls
   (_EnableIntc etc. are the syscall stubs of kernl). Each wrapper issues a SYNC after the call
   (EE_SYNC); the non-i versions also bracket it with DI/EI when interrupts were enabled.
   Profile: cc 2.9-ee-990721, as 2.9-ee-991111a, -G0. */
typedef unsigned short u_short;
extern int _EnableIntc(int);
extern int _DisableIntc(int);
extern int _EnableDmac(int);
extern int _DisableDmac(int);
extern int _iEnableIntc(int);
extern int _iDisableIntc(int);
extern int _iEnableDmac(int);
extern int _iDisableDmac(int);
extern int _SetAlarm(u_short, void (*)(int, u_short, void *), void *);
extern int _ReleaseAlarm(int);
extern int _iSetAlarm(u_short, void (*)(int, u_short, void *), void *);
extern int _iReleaseAlarm(int);

#endif
