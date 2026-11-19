#include "030_gobcon.h"

void LinkPobj(Pobject *p)
{
    Pobject *head, *tail;

    head = pPobjHead;
    if (head == 0) {
        p->next = 0;
        pPobjHead = p;
        pPobjTail = p;
        p->prev = 0;
    } else {
        tail = pPobjTail;
        tail->next = p;
        p->prev = tail;
        pPobjTail = p;
        /* FAKEMATCH: identical arms. Reading the head in this block makes it a global
           pseudo, so local-alloc gives the block-local tail v0 and the head takes v1 as in
           the original; the post-reload jump pass merges the arms and deletes the test. */
        if (head == p)
            p->next = 0;
        else
            p->next = 0;
    }
}
