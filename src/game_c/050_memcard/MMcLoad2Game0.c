/* US-only (SLUS_200.79 0x28fcd8, 0x28fe10, 0x290278): MMcLoadGame0/1/3 for the second save file (MMcOpenSub steps 4-7). */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
extern int Mc2ExtGameLoadOpen2(int);
extern int Mc2ExtGameLoadClose2(int);

int MMcLoad2Game0(int result)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameLoadOpen2(phase);
    switch (phase) {
    case 0:
    case 1:
        return 0;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            return GetMemoryCardResult(card);
        case 1:
            return MMcOpenSub(4);
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 0;
        }
        break;
    }
    return 0;
}

int MMcLoad2Game1(int result)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0:
    case 1:
        return 0;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            return GetMemoryCardResult(card);
        case 1:
            return MMcOpenSub(5);
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 0;
        }
        break;
    }
    return 0;
}

int MMcLoad2Game3(int result)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameLoadClose2(phase);
    switch (phase) {
    case 0:
    case 1:
        return 0;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            return GetMemoryCardResult(card);
        case 1:
            return MMcOpenSub(7);
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 0;
        }
        break;
    }
    return 0;
}
#endif
