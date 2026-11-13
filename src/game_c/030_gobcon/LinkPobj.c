#include "030_gobcon.h"

void LinkPobj(Pobject *p)
{
    if (pPobjHead == 0) {
        p->next = 0;
        pPobjHead = p;
        pPobjTail = p;
        p->prev = 0;
    } else {
        pPobjTail->next = p;
        p->prev = pPobjTail;
        pPobjTail = p;
        p->next = 0;
    }
}
