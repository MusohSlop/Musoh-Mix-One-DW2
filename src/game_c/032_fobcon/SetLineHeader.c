#include "032_fobcon.h"

static __inline__ void *line_allocate(int size)
{
    pLineHeap += size;
    return pLineHeap - size;
}

LineRecord *SetLineHeader(LineRecord *data, LineHeader *header, int index, int *next)
{
    unsigned short link[2];
    FobCell *cell;
    LineRef *ref;
    unsigned short count;
    unsigned short id;
    int end;
    int kind, offset;

    count = data->count;
    end = index + count;
    link[0] = data->first;
    id = data->id;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    offset = data->column * (__SIZEOF_POINTER__ == 8 ? 64 : 32) + data->row * (__SIZEOF_POINTER__ == 8 ? 1024 : 512);
#else
    offset = data->column * 32 + data->row * 512;
#endif
    cell = (FobCell *)((char *)fieldObj + offset);
    *next = end;
    link[1] = data->last;
    data++;
    ref = NewLineHeader(cell->lines);
    if (cell->lines == 0)
        cell->lines = ref;
    ref->id = id;
    ref->start = index;
    ref->header = header;
    ref->first = link[0];
    ref->last = link[1];
    if (end == (unsigned short)header->count + 1)
        ref->count = count - 1;
    else
        ref->count = count;
    ref->start = index;
    if (ref->first != -1) {
        kind = 3;
        if (ref->last != -1) {
            ref->kind = kind;
        } else {
            kind = 2;
            ref->kind = kind;
        }
    } else {
        kind = 1;
        ref->kind = kind;
    }
    if (kind == 1) {
        ref->link_b = ref->link_a = 0;
    } else {
        ref->link_a = line_allocate(ref->kind * 16);
        ref->link_b = line_allocate(ref->kind * 16);
    }
    return data;
}
