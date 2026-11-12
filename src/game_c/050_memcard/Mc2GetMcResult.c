#include "050_memcard.h"

int Mc2GetMcResult(void)
{
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        return -11;
    case 0:
    case 2:
        return Mc2Data.result;
    }
    return Mc2Data.result;
}
