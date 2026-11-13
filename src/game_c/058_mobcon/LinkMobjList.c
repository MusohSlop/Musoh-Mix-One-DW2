#include "ee_macros.h"
#include "058_mobcon.h"

extern struct Mobj *pMobjHead;
extern struct Mobj *pMobjTail;

void LinkMobjList(Mobj *object)
{
    if (pMobjHead == 0) {
        object->next = 0;
        pMobjHead = object;
        pMobjTail = object;
        object->prev = 0;
        return;
    }
    pMobjTail->next = object;
    object->prev = pMobjTail;
    pMobjTail = object;
    object->next = 0;
}
