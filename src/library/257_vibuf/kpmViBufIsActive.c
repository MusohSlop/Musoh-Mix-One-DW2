#include "257_vibuf.h"

int kpmViBufIsActive(ViBuf *f)
{
    int ret;
    WaitSema(f->sema);
    ret = f->isActive;
    SignalSema(f->sema);
    return ret;
}
