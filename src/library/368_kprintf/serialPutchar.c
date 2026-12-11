#include "368_kprintf.h"

static void serialPutchar(int c)
{
    if (c == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(c);
    }
}
