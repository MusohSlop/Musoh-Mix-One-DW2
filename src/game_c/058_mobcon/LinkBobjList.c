#include "ee_macros.h"
#include "058_mobcon.h"

extern struct Bobj *pBobjHead;
extern struct Bobj *pBobjTail;

void LinkBobjList(Bobj *object)
{
    if (pBobjHead == 0) {
        object->next = 0;
        pBobjTail = object;
        pBobjHead = object;
        return;
    }
    pBobjTail->next = object;
    pBobjTail = object;
    object->next = 0;
}
