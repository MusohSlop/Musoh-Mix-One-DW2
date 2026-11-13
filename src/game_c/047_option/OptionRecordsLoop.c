#include "047_option.h"

static __inline__ void ClearText(void)
{
    u32 i;
    for (i = 0; i < 11; i++)
        KPutsPlconClear(OC_TEXTS(i));
}

void OptionRecordsLoop(int frame, int category)
{
    int result = 0;
    u32 i, record;

    OptionRecordsInit(frame, category);
    while (!result) {
        frame = wait_vsync();
        if (OptionAbort())
            break;
        OptionRecordCommonPut(frame, category);
        OptionAdviceOnOff(frame, 1, 1);
        switch (OC(u32, OC_DIRTY)) {
        case 0:
            result = OptionRecordInput(frame, category);
            break;
        case 8:
            ClearText();
            OC(u32, OC_DIRTY)++;
            break;
        case 9:
            record = gstatus.record[category];
            ClearText();
            ORecordKPutsEria(category, 10);
            OC_TEXTS(10) = KPuts(ostage_name[record]);
            KPutsPlMozaikuOnOff(OC_TEXTS(10), 1);
            for (i = 0; i < 10; i++) {
                ORecordKPutsEria(category, i);
                ORecordKPuts(category, i);
            }
            OC(u32, OC_DIRTY)++;
            break;
        default:
            OC(u32, OC_DIRTY)++;
            break;
        }
        OC(u32, OC_DIRTY) &= 15;
        OptionAnimeBackElastic(frame);
        OptionAnimeCommandMsg(frame);
        OC(int, OC_TICKS)++;
        KWindowSetMozaiku(OC(u32, OC_DIRTY));
        OptionVifTrans(frame);
        KPutsVifTrans();
        kSndWrapFlush(1);
    }
    OC(u32, OC_DIRTY) = 0;
    KWindowSetMozaiku(0);
    frame = wait_vsync();
    OptionRecordEnd(frame, category);
}
