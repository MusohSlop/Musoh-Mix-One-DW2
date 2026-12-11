#include "257_vibuf.h"

void kpmViBufFlush(ViBuf *f)
{
    WaitSema(f->sema);
    f->readBytes = (f->readBytes + VIBUF_ELM_SIZE - 1) / VIBUF_ELM_SIZE * VIBUF_ELM_SIZE;
    SignalSema(f->sema);
}
