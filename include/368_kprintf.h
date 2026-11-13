#ifndef DW2_368_KPRINTF_H
#define DW2_368_KPRINTF_H
/* kprintf.c (Sony EE libkernel kernel-side printf). Profile: -G0 (count / _putchar are .data),
   cc 2.9-ee-990721, as 2.9-ee-991111a. SIO_ISR is a hardware status register (volatile, polled);
   the TX FIFO store is a plain store in the original (it sits in the return delay slot). */
#define SIO_ISR   ((volatile unsigned int *)0x1000f130)
#define SIO_TXFIFO ((volatile unsigned char *)0x1000f180)
typedef char *va_list;   /* EE gcc 2.9 stdarg: one pointer into the 8-byte register save area */
#define va_start(ap,last) ((ap)=(char*)__builtin_next_arg(last)-(__builtin_args_info(2)>=8?0:(8-__builtin_args_info(2))*8))
#define va_arg(ap,T) (*(T*)((ap+=8)-8))
#define va_end(ap)
extern int count;
extern void (*_putchar)(int);
extern int _printf(const char *, va_list);
extern char linebuf[128];
extern int kputs(char *);
extern int kputchar(int);

#endif
