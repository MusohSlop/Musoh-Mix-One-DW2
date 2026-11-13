#include "255_vobuf.h"

VoData *kpmVoBufGetData(VoBuf *f)
{
    return kpmVoBufIsFull(f) ? 0 : f->data + f->write;
}
