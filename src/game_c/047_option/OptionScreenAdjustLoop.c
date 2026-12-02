#include "047_option.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void OptionScreenAdjustLoop(int frame0)
#else
void OptionScreenAdjustLoop(void)
#endif
{
    int finished = 0;
    int frame;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    OptionScreenAdjustInit(frame0);   /* the frame its caller passed (the EE left it in $a0) */
#else
    OptionScreenAdjustInit();
#endif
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
