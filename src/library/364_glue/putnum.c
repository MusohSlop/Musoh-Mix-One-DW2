#include "364_glue.h"

void putnum(unsigned int n)
{
    char buf[16];
    char *p = buf;
    int i, c;

    for (i = 7; i >= 0; i--) {
        c = (n >> (i * 4)) & 0xf;
        if (c < 10)
            *p++ = c + '0';
        else
            *p++ = c + 'a' - 10;
    }
    *p = 0;
    print(buf);
}
