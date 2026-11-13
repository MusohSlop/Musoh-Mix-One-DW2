#include "ee_macros.h"
#include "058_mobcon.h"

extern Bobj *pBobjHead;
extern Bobj *pBobjTail;

void LinkBobjList(Bobj *object)
{
    if (pBobjHead == 0) {
        pBobjHead = object;
        pBobjTail = object;
        object->next = 0;
        return;
    }
    pBobjTail->next = object;
    pBobjTail = object;
    object->next = 0;
}
