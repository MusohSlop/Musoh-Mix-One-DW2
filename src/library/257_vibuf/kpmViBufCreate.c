#include "257_vibuf.h"

int kpmViBufCreate(ViBuf *f, u_long128 *data, u_long128 *tag, int size, TimeStamp *ts, int n_ts)
{
    struct SemaParam param;

    f->data = data;
    f->tag = (u_long128 *)UncAddr(tag);
    f->n = size;
    f->buffSize = size * VIBUF_ELM_SIZE;
    f->ts = ts;
    f->n_ts = n_ts;
    param.initCount = 1;
    param.maxCount = 1;
    f->sema = CreateSema(&param);
    kpmViBufReset(f);
    f->totalBytes = 0;
    return 1;
}
