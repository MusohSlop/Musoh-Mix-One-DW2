#include "047_option.h"

void OptionPlayStart(int frame)
{
    u32 count = 0;
    int started = 0;

    fade_start(OC_FR(16), 0, 1);
    while (count < OC_FR(17)) {
        if (started) {
            frame = wait_vsync();
            if (OptionAbort())
                break;
        } else {
            started = 1;
        }
        count++;
        OCommandMsgOnOff(frame, OC(int, OC_PAGE), OC(int, OC_TIP), 1, !OC(int, OC_DIRTY));
        OptionCsr1Put(frame, !OC(int, OC_DIRTY));
        OptionCsr23Put(frame, !OC(int, OC_DIRTY));
        OptionAdviceOnOff(frame, !OC(int, OC_DIRTY), 65535);
        OptionAnimeBackElastic(frame);
        OptionAnimeCommandMsg(frame);
        OC(int, OC_TICKS)++;
        OptionVifTrans(frame);
        KPutsVifTrans();
        kSndWrapFlush(1);
        fade_proc(gVif1Packet[frame], frame);
    }
    frame = wait_vsync();
    fade_proc(gVif1Packet[frame], frame);
}
