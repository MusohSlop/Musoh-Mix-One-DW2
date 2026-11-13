#include "255_vobuf.h"

int kpmVoBufIsEmpty(VoBuf *f)
{
    return f->count == 0;
}
