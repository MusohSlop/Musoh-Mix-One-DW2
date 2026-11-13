#include "047_option.h"

void OptionScreenAdjustLoop(void)
{
    int finished = 0;
    int frame;

    OptionScreenAdjustInit();
    while (!finished) {
        frame = wait_vsync();
        if (OptionAbort())
            break;
        OptionScreenAdjustCommonPut(frame);
        OptionAdviceOnOff(frame, 1, 3);
        finished = OptionScreenAdjustInput(frame);
        OptionAnimeBackElastic(frame);
        OptionAnimeCommandMsg(frame);
        OC(int, OC_TICKS)++;
        OptionVifTrans(frame);
        KPutsVifTrans();
        kSndWrapFlush(1);
    }
    OptionScreenAdjustEnd(wait_vsync());
}
