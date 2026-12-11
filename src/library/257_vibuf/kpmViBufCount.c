#include "257_vibuf.h"

int kpmViBufCount(ViBuf *f)
{
    int ret;
    WaitSema(f->sema);
    ret = f->dmaN * VIBUF_ELM_SIZE + f->readBytes;
    SignalSema(f->sema);
    return ret;
}
