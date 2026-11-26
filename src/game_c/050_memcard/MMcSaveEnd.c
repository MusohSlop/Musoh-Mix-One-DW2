#include "050_memcard.h"

int MMcSaveEnd(int result)
{
    Mc2Data.state = MC2_STATE_END;
    switch (result) {
    case 0:
    case 1:
        return 0;
    case 2:
    case 3:
    case 4:
    case 5:
#if DW2_REGION >= DW2_REGION_US
    case 6:
#endif
        Mc2Data.message = 11;
        MusouMCardKPuts();
        return 1;
    default:
        return 0;
    }
}
