#include "256_disp.h"

void kpmDispLoadImage(QWORD *tags)
{
    *D2_TADR = (unsigned int)tags & 0x0fffffff;
    *D2_QWC = 0;
    *D2_CHCR = 0x105;
}
