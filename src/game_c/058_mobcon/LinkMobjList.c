#include "ee_macros.h"
#include "058_mobcon.h"

extern struct Mobj *pMobjHead;
extern struct Mobj *pMobjTail;

void LinkMobjList(Mobj *object)
{
    Mobj *head, *tail;

    head = pMobjHead;
    if (head == 0) {
        object->next = 0;
        pMobjHead = object;
        pMobjTail = object;
        object->prev = 0;
        return;
    }
    tail = pMobjTail;
    tail->next = object;
    object->prev = tail;
    pMobjTail = object;
    /* FAKEMATCH: identical arms. The test reads the head in this block, so flow makes it a
       global pseudo (v1, not the first free local-alloc register v0) and the tail stays a v0
       local; the post-reload jump pass merges the arms and deletes the test. */
    if (head == object)
        object->next = 0;
    else
        object->next = 0;
}
