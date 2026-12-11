#include "257_vibuf.h"

void kpmViBufEndPut(ViBuf *f, int size)
{
    WaitSema(f->sema);
    f->readBytes += size;
    f->totalBytes += size;
    SignalSema(f->sema);
}
