#include "032_fobcon.h"

extern LineHeader *pLineListHead;
extern LineHeader *pLineListTail;

LineHeader *LinkLineList(LineSeg *lines)
{
    LineHeader *list, *other;

    pLineHeap += sizeof(LineHeader);
    list = (LineHeader *)(pLineHeap - sizeof(LineHeader));
    other = pLineListHead;
    if (other == 0) {
        list->previous = 0;
        list->next = 0;
        pLineListHead = list;
        pLineListTail = list;
    } else {
        other = pLineListTail;
        list->previous = other;
        list->next = 0;
        other->next = list;
        pLineListTail = list;
    }
    list->lines = lines;
    return list;
}
