#include "368_kprintf.h"

int kprintf(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    return _printf(fmt, ap);
}
