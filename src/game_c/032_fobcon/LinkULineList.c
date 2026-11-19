#include "032_fobcon.h"

extern LineHeader *pULineListHead;
extern LineHeader *pULineListTail;

LineHeader *LinkULineList(LineSeg *lines)
{
    LineHeader *list, *other, *tail;

    pUlHeap += sizeof(LineHeader);
    list = (LineHeader *)(pUlHeap - sizeof(LineHeader));
    other = pULineListHead;
    if (other == 0) {
        list->previous = 0;
        list->next = 0;
        pULineListHead = list;
        pULineListTail = list;
    } else {
        tail = pULineListTail;
        list->previous = tail;
        /* FAKEMATCH: identical arms. The test reads the head in this block, so flow makes it a
           global pseudo (a1, not local-alloc v1) and the tail stays a v0 local; the split block
           keeps previous before next in sched1, and jump2 cross-jumping deletes the test. */
        if (other == list)
            list->next = 0;
        else
            list->next = 0;
        tail->next = list;
        pULineListTail = list;
    }
    list->lines = lines;
    return list;
}
