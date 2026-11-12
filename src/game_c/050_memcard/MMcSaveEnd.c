#include "050_memcard.h"

int MMcSaveEnd(int result)
{
    Mc2Data.state = 81;
    switch (result) {
    case 0:
    case 1:
        return 0;
    case 2:
    case 3:
    case 4:
    case 5:
        Mc2Data.message = 11;
        MusouMCardKPuts();
        return 1;
    default:
        return 0;
    }
}
