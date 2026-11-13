#include "030_gobcon.h"

void LinkSobj(Sobject *p)
{
    if (pSobjHead == 0) {
        p->next = 0;
        pSobjHead = p;
        pSobjTail = p;
        p->prev = 0;
    } else {
        pSobjTail->next = p;
        p->prev = pSobjTail;
        pSobjTail = p;
        p->next = 0;
    }
}
