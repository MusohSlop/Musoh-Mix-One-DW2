#include "255_vobuf.h"

void kpmVoBufCreate(VoBuf *f, VoData *data, VoTag *tag, int size)
{
    int i;

    f->count = 0;
    f->data = data;
    f->write = 0;
    f->tag = tag;
    f->size = size;
    for (i = 0; i < size; i++)
        tag[i].status = VOBUF_STATUS_;
}
