#include "032_fobcon.h"

extern LineHeader *pULineListHead;
extern LineHeader *pULineListTail;

LineHeader *LinkULineList(LineSeg *lines)
{
    LineHeader *list, *other;

    pUlHeap += sizeof(LineHeader);
    list = (LineHeader *)(pUlHeap - sizeof(LineHeader));
    other = pULineListHead;
    if (other == 0) {
        list->previous = 0;
        list->next = 0;
        pULineListHead = list;
        pULineListTail = list;
    } else {
        other = pULineListTail;
        list->previous = other;
        list->next = 0;
        other->next = list;
        pULineListTail = list;
    }
    list->lines = lines;
    return list;
}
