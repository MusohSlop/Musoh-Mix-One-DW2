#include "032_fobcon.h"

extern LineHeader *pULineListHead;
extern LineHeader *pULineListTail;

LineHeader *LinkULineList(LineSeg *lines)
{
    LineHeader *list;

    pUlHeap += sizeof(LineHeader);
    list = (LineHeader *)(pUlHeap - sizeof(LineHeader));
    if (pULineListHead == 0) {
        list->previous = 0;
        list->next = 0;
        pULineListHead = list;
        pULineListTail = list;
    } else {
        list->previous = pULineListTail;
        list->next = 0;
        pULineListTail->next = list;
        pULineListTail = list;
    }
    list->lines = lines;
    return list;
}
