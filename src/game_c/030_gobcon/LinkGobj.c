#include "030_gobcon.h"

void LinkGobj(Gobject *p)
{
    if (pGobjHead == 0) {
        p->next = 0;
        pGobjHead = p;
        pGobjTail = p;
        p->prev = 0;
    } else {
        pGobjTail->next = p;
        p->prev = pGobjTail;
        pGobjTail = p;
        p->next = 0;
    }
}
