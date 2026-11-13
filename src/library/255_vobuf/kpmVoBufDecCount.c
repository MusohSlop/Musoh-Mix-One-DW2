#include "255_vobuf.h"

void kpmVoBufDecCount(VoBuf *f)
{
    if (f->count > 0)
        f->count--;
}
