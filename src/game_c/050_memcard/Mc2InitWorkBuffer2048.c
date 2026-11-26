/* US-only (SLUS_200.79 0x291df8): Mc2InitWorkBuffer for a 4 KB work buffer; frees an old one first. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
void Mc2InitWorkBuffer2048(void)
{
    if (Mc2Data.work) {
        free(Mc2Data.work);
        Mc2Data.work = 0;
    }
    Mc2Data.work = memalign(64, 4096);
}
#endif
