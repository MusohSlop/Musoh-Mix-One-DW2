#include "040_cobcon.h"

void LinkCobj(Cobject *p)
{
    Cobject *head, *tail;

    head = pCobjHead;
    if (head == 0) {
        p->next = 0;
        pCobjHead = p;
        pCobjTail = p;
        p->prev = 0;
    } else {
        tail = pCobjTail;
        tail->next = p;
        p->prev = tail;
        pCobjTail = p;
        /* FAKEMATCH: identical arms. Reading the head in this block makes it a global
           pseudo, so local-alloc gives the block-local tail v0 and the head takes v1 as in
           the original; the post-reload jump pass merges the arms and deletes the test. */
        if (head == p)
            p->next = 0;
        else
            p->next = 0;
    }
}
