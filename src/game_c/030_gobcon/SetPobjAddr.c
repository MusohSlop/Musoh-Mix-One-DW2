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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        no = (int)(__INTPTR_TYPE__)g->pobj;   /* the file's object number, kept in the pointer's word until here */
#else
        no = (int)g->pobj;
#endif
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
