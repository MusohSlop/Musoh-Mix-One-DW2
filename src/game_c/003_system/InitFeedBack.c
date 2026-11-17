#include "003_system.h"

extern int FeedBackID;
extern DispEnv Crtc1DispEnv[2][2];

void InitFeedBack(int fbp)
{
    int bank;
    const ConfigRegs *display;

    FeedBackID = 0;
    display = (const ConfigRegs *)gpDBuffPtr;
    for (bank = 0; bank < 2; bank++) {
        long long page = (long long)fbp + bank * 140;
        const ConfigRegs *source = display;
        DispEnv *entry = Crtc1DispEnv[bank];
        int field = 1;
        do {
            GsDispFb fb = entry->dispfb;
            fb.fbp = page;
            fb.fbw = 10;
            fb.psm = 0;
            fb.dbx = 0;
            fb.dby = 0;
            entry->dispfb = fb;
            entry->display = source->display;
            page += 70;
            source++;
            entry++;
        } while (--field >= 0);
    }
    {
        Config *slot = gpDBuffPtr;
        Config *end = slot + 2;
        do {
            slot->mode = 3;
            slot->flag7 = 0;
            slot++;
        } while (slot < end);
    }
}
