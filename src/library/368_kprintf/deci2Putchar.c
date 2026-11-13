#include "368_kprintf.h"

static void deci2Putchar(int c)
{
    char *p;

    if (count >= 126) {
        count = 0;
        linebuf[127] = 0;
        kputs(linebuf);
    }
    if (c == '\n') {
        p = &linebuf[count];
        count = 0;
        p[0] = c;
        p[1] = 0;
        kputs(linebuf);
    } else {
        linebuf[count++] = c;
    }
}
