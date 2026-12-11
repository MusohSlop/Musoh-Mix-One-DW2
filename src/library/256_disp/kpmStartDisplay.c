#include "256_disp.h"

void kpmStartDisplay(int field)
{
    while (sceGsSyncV(0) == field)
        ;
    iPlayMovFrameDropCount = 0;
    iPlayMovVblankCount = 0;
    iPlayMovDisplayPage = 0;
    iPlayMovIsCountVblank = 1;
}
