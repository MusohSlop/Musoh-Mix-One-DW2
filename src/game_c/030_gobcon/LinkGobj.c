#include "030_gobcon.h"

void LinkGobj(Gobject *p)
{
    Gobject *head, *tail;

    head = pGobjHead;
    if (head == 0) {
        p->next = 0;
        pGobjHead = p;
        pGobjTail = p;
        p->prev = 0;
    } else {
        tail = pGobjTail;
        tail->next = p;
        p->prev = tail;
        pGobjTail = p;
        /* FAKEMATCH: identical arms. Reading the head in this block makes it a global
           pseudo, so local-alloc gives the block-local tail v0 and the head takes v1 as in
           the original; the post-reload jump pass merges the arms and deletes the test. */
        if (head == p)
            p->next = 0;
        else
            p->next = 0;
    }
}
