#include "040_cobcon.h"

void LinkCobj(Cobject *p)
{
    if (pCobjHead == 0) {
        p->next = 0;
        pCobjHead = p;
        pCobjTail = p;
        p->prev = 0;
    } else {
        pCobjTail->next = p;
        p->prev = pCobjTail;
        pCobjTail = p;
        p->next = 0;
    }
}
