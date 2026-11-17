#include "056_eventini.h"

void init_event_motion(void)
{
    int i;
    int n;
    int j;
    int k;
    char *base;
    char *p;
    unsigned int *q;
    struct EventMotEnt *e;

    e = gEventMotion.list;
    p = (char *)gEventMotion.buf;
    n = *(int *)p;
    base = p + ((n + 4) / 4) * 16;
    for (i = 0; i < gEventMotion.num; i++, e++) {
        j = e->data;
        if (j >= n) j = 0;
        p = base;
        q = (unsigned int *)gEventMotion.buf + 1;
        for (k = 0; k < j; k++) {
            p += (q[k] >> 2) * 4;
        }
        if (((int *)p)[1] == 0) p = base;
        e->data = (int)(p + 4);
    }
}
