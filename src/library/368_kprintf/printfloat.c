#include "368_kprintf.h"

extern int kprintf(const char *, ...);
extern int ftoi(unsigned long);

void printfloat(double x)
{
    int e, n;

    e = 0;
    if (x < 0) {
        x = 0 - x;
        _putchar('-');
    }
    if (x < 0.1) {
        while (x < 0.1) {
            x *= 10;
            e--;
        }
    } else if (x >= 1.0) {
        while (x >= 1.0) {
            x /= 10;
            e++;
        }
    }
    n = ftoi(x * 1000000);
    kprintf("0.%d", n);
    if (e >= 0)
        kprintf("e+%d", e);
    else
        kprintf("e%d", e);
}
