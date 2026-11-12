#include "050_memcard.h"

int MMcLoadEnd(int result)
{
    Mc2Data.state = 81;
    switch (result) {
    case 0:
        return 0;
    case 1:
        Mc2Data.message = 13;
        MusouMCardKPuts();
        return 0;
    }
    return 0;
}
