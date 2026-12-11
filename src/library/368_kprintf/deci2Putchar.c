#include "368_kprintf.h"

static void deci2Putchar(int c)
{
    int i;

    if (count >= 126) {
        count = 0;
        linebuf[127] = 0;
        kputs(linebuf);
    }
    if (c == '\n') {
        i = count;
        count = 0;
        linebuf[i] = c;
        linebuf[i + 1] = 0;
        kputs(linebuf);
    } else {
        linebuf[count++] = c;
    }
}
