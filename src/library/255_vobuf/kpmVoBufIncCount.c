#include "255_vobuf.h"
#include "ee_macros.h"

/* Profile note: assembler 2.10-ee-001003-1 (moves the final ei into the jr delay slot). */
void kpmVoBufIncCount(VoBuf *f)
{
    EE_DI();
    f->tag[f->write].status = VOBUF_STATUS_FULL;
    f->count++;
    f->write = (f->write + 1) % f->size;
    EE_EI();
}
