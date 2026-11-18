#include "003_system.h"

extern int FeedBackID;
extern DispEnv Crtc1DispEnv[2][2];

void InitFeedBack(int fbp)
{
    int bank = 1;
    int page_offset = 0;
    DispEnv (*row)[2] = Crtc1DispEnv;
    const ConfigRegs *display;

    FeedBackID = 0;
    display = (const ConfigRegs *)gpDBuffPtr;
    do {
        unsigned int page = (unsigned int)fbp + page_offset;
        const ConfigRegs *source = display;
        DispEnv *entry = *row;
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
        page_offset += 140;
        row++;
    } while (--bank >= 0);
    {
        Config *slot = gpDBuffPtr;
        Config *end = slot + 2;
        do {
            slot->mode = 3;
            slot->flag7 = 0;
            slot++;
        } while ((int)slot < (int)end);
    }
}
