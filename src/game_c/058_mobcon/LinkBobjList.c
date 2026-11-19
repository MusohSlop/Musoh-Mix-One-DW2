#include "ee_macros.h"
#include "058_mobcon.h"

extern struct Bobj *pBobjHead;
extern struct Bobj *pBobjTail;

void LinkBobjList(Bobj *object)
{
    Bobj *head, *tail;

    head = pBobjHead;
    if (head == 0) {
        object->next = 0;
        pBobjTail = object;
        pBobjHead = object;
        return;
    }
    tail = pBobjTail;
    tail->next = object;
    pBobjTail = object;
    /* FAKEMATCH: identical arms. The test reads the head in this block, so flow makes it a
       global pseudo (v1, not the first free local-alloc register v0) and the tail stays a v0
       local; the post-reload jump pass merges the arms and deletes the test. */
    if (head == object)
        object->next = 0;
    else
        object->next = 0;
}
