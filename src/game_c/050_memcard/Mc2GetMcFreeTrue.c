#include "050_memcard.h"

int Mc2GetMcFreeTrue(void)
{
    if (Mc2Data.free_true) {
        return Mc2Data.free_true;
    }
    return Mc2Data.free;
}
