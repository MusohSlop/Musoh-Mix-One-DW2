#include "257_vibuf.h"

int kpmViBufDelete(ViBuf *f)
{
    setD4_CHCR((0 << 8) | (1 << 2) | 1);
    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;
    DeleteSema(f->sema);
    return 1;
}
