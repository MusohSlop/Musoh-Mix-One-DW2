#include "050_memcard.h"

int MMcLoadEnd(int result)
{
    Mc2Data.state = MC2_STATE_END;
    switch (result) {
    case 0:
        return 0;
    case 1:
        Mc2Data.message = 13;
        MusouMCardKPuts();
        return 0;
#if DW2_REGION >= DW2_REGION_US
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return 0;
#endif
    }
    return 0;
}
