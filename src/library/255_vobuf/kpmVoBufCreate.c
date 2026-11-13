#include "255_vobuf.h"

void kpmVoBufCreate(VoBuf *f, VoData *data, VoTag *tag, int size)
{
    int i;

    f->data = data;
    f->tag = tag;
    f->size = size;
    f->count = 0;
    f->write = 0;
    for (i = 0; i < size; i++)
        tag[i].status = VOBUF_STATUS_;
}
