#include "255_vobuf.h"

void kpmVoBufReset(VoBuf *f)
{
    f->count = 0;
    f->write = 0;
}
