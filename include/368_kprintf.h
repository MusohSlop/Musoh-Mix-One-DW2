#ifndef DW2_368_KPRINTF_H
#define DW2_368_KPRINTF_H
/* kprintf.c (Sony EE libkernel kernel-side printf). Profile: -G0 (count / _putchar are .data),
   cc 2.9-ee-990721, as 2.9-ee-991111a. SIO_ISR is a hardware status register (volatile, polled);
   the TX FIFO store is a plain store in the original (it sits in the return delay slot). */
#define SIO_ISR   ((volatile unsigned int *)0x1000f130)
#define SIO_TXFIFO ((volatile unsigned char *)0x1000f180)
extern int count;
extern char linebuf[128];
extern int kputs(char *);
extern int kputchar(int);

#endif
