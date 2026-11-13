#ifndef DW2_364_GLUE_H
#define DW2_364_GLUE_H
/* glue.c (Sony EE libkernel newlib glue). Profile: -G0 (ttyinit / heap_ptr are .data ints),
   cc 2.9-ee-990721, as 2.9-ee-991111a (wave 6: every unit matches here; VSync/VSync2 only here, with the CSR
   pointer formed after SetVSyncFlag). All units also matched cc/as 991111 except VSync/VSync2.
   GS_CSR is a hardware register (volatile as in eeregs.h). VSync2's flag is registered with the
   kernel by SetVSyncFlag() and written by the kernel's VSync interrupt handler, so it is volatile. */
#define GS_CSR ((volatile unsigned int *)0x1000f000)
struct stat { int st_dev; unsigned int st_mode; int pad[16]; long st_blksize; };
extern int ttyinit;
extern int sceTtyInit(void);
extern int sceTtyWrite(const char *, int);
extern int sceTtyRead(char *, int);
extern int *__errno(void);
extern void SetVSyncFlag(volatile int *, volatile long *);
extern void Exit(int);
extern void print(const char *);

#endif
