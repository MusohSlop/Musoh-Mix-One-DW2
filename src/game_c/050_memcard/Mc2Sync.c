#include "050_memcard.h"

int Mc2Sync(void)
{
    int result = sceMcSync(1, &Mc2Data.command, &Mc2Data.result);
    if (!Mc2Data.pending) {
        if (result == 1) {
            Mc2Data.pending = result;
        }
    }
    return result;
}
