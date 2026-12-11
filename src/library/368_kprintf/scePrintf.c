#include "368_kprintf.h"

extern void deci2Putchar(int);

int scePrintf(const char *fmt, ...)
{
    va_list ap;
    void (*save)(int);
    int ret;

    save = _putchar;
    _putchar = deci2Putchar;
    va_start(ap, fmt);
    ret = _printf(fmt, ap);
    _putchar = save;
    return ret;
}
