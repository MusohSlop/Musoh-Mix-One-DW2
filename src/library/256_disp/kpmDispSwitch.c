#include "256_disp.h"

void kpmDispSwitch(void *db, int page)
{
    sceGsSwapDBuffDc(db, page != 0);
}
