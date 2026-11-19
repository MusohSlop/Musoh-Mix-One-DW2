#include "032_fobcon.h"

extern LineHeader *pLineListHead;
extern LineHeader *pLineListTail;

LineHeader *LinkLineList(LineSeg *lines)
{
    LineHeader *list, *other, *tail;

    pLineHeap += sizeof(LineHeader);
    list = (LineHeader *)(pLineHeap - sizeof(LineHeader));
    other = pLineListHead;
    if (other == 0) {
        list->previous = 0;
        list->next = 0;
        pLineListHead = list;
        pLineListTail = list;
    } else {
        tail = pLineListTail;
        list->previous = tail;
        /* FAKEMATCH: identical arms. The test reads the head in this block, so flow makes it a
           global pseudo (a1, not local-alloc v1) and the tail stays a v0 local; the split block
           keeps previous before next in sched1, and jump2 cross-jumping deletes the test. */
        if (other == list)
            list->next = 0;
        else
            list->next = 0;
        tail->next = list;
        pLineListTail = list;
    }
    list->lines = lines;
    return list;
}
