#include "032_fobcon.h"

extern LineHeader *pLineListHead;
extern LineHeader *pLineListTail;

LineHeader *LinkLineList(LineSeg *lines)
{
    LineHeader *list;

    pLineHeap += sizeof(LineHeader);
    list = (LineHeader *)(pLineHeap - sizeof(LineHeader));
    if (pLineListHead == 0) {
        list->previous = 0;
        list->next = 0;
        pLineListHead = list;
        pLineListTail = list;
    } else {
        list->previous = pLineListTail;
        list->next = 0;
        pLineListTail->next = list;
        pLineListTail = list;
    }
    list->lines = lines;
    return list;
}
