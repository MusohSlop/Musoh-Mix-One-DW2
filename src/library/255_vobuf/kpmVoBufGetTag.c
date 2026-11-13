#include "255_vobuf.h"

VoTag *kpmVoBufGetTag(VoBuf *f)
{
    return kpmVoBufIsEmpty(f) ? 0 : f->tag + (f->write - f->count + f->size) % f->size;
}
