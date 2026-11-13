#include "030_gobcon.h"

void SetPobjAddr(void)
{
    Gobject *g, *next;
    Pobject *p, *top;
    int no, found;

    p = top = pPobjHead;
    g = pGobjHead;
    if (g == 0) {
        return;
    }
    if (p == 0) {
        do {
            g->pobj = 0;
            g = g->next;
        } while (g != 0);
        return;
    }
    do {
        p = top;
        no = (int)g->pobj;
        found = 0;
        next = g->next;
        for (; p != 0; p = p->next) {
            if (p->no == no) {
                g->pobj = p;
                found = 1;
            }
        }
        if (!found) {
            g->pobj = 0;
        }
        g = next;
    } while (g != 0);
}
