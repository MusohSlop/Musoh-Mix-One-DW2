#include "003_system.h"

extern int FeedBackID;
extern DispEnv Crtc1DispEnv[2][2];

enum { PAGES_PER_FIELD = 70 };

void InitFeedBack(u64 fbp_bits)
{
    int fbp = (int)fbp_bits;
    int page_offset = 0;
    int bank = 1;
    unsigned int row_offset = 0;
    const ConfigRegs *display;

    FeedBackID = 0;
    display = (const ConfigRegs *)gpDBuffPtr;
    do {
        const unsigned char *source = (const unsigned char *)display
            + sizeof(display->head) + sizeof(display->dispfb);
        DispEnv *entry = (DispEnv *)(row_offset + (unsigned int)Crtc1DispEnv);
        unsigned int page = (unsigned int)((long long)fbp + page_offset);
        int field = 1;
        do {
            GsDispFb fb = entry->dispfb;
            fb.fbp = page;
            fb.fbw = 10;
            fb.psm = 0;
            fb.dbx = 0;
            fb.dby = 0;
            entry->dispfb = fb;
            entry->display = *(const u64 *)source;
            page += PAGES_PER_FIELD;
            source += sizeof(*display);
            entry++;
        } while (--field >= 0);
        row_offset += sizeof(Crtc1DispEnv[0]);
        page_offset += 2 * PAGES_PER_FIELD;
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
