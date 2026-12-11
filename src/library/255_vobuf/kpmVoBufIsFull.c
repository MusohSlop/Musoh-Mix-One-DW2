#include "255_vobuf.h"

int kpmVoBufIsFull(VoBuf *f)
{
    return f->count == f->size;
}
