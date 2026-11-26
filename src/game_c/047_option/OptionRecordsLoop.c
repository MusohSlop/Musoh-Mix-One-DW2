#include "047_option.h"

static __inline__ void ClearText(void)
{
    u32 i;
    for (i = 0; i < OC_TEXT_COUNT; i++)
        KPutsPlconClear(OC_TEXTS(i));
}

void OptionRecordsLoop(int frame, int category)
{
    int result = 0;
    u32 i, record;
#if DW2_REGION >= DW2_REGION_US
    u32 j;
#endif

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
#if DW2_REGION >= DW2_REGION_US
            ORecordKPutsEria(category, OC_TEXT_STAGE, 0);
#else
            ORecordKPutsEria(category, OC_TEXT_STAGE);
#endif
            OC_TEXTS(OC_TEXT_STAGE) = KPuts(ostage_name[record]);
            KPutsPlMozaikuOnOff(OC_TEXTS(OC_TEXT_STAGE), 1);
#if DW2_REGION >= DW2_REGION_US
            for (i = 0; i < 10; i++)
                for (j = 0; j < 4; j++) {
                    ORecordKPutsEria(category, i, j);
                    ORecordKPuts(category, i, j);
                }
#else
            for (i = 0; i < 10; i++) {
                ORecordKPutsEria(category, i);
                ORecordKPuts(category, i);
            }
#endif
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
