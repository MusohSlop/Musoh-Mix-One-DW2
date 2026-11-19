#include "003_system.h"

extern int FeedBackID;
extern DispEnv Crtc1DispEnv[2][2];

enum { PAGES_PER_FIELD = 70 };

void InitFeedBack(u64 fbp_bits)
{
    int fbp = (int)fbp_bits;
    int page_offset;
    int bank;
    unsigned int row_offset;
    const ConfigRegs *display;
    DispEnv *rows;

    display = (const ConfigRegs *)gpDBuffPtr;
    FeedBackID = 0;
    rows = Crtc1DispEnv[0];
    row_offset = 0;
    bank = 1;
    page_offset = 0;
    do {
        const unsigned char *source = (const unsigned char *)display
            + sizeof(display->head) + sizeof(display->dispfb);
        unsigned int page = (unsigned int)(page_offset + (long long)fbp);
        DispEnv *entry = (DispEnv *)((unsigned int)rows + row_offset);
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
        page_offset += 2 * PAGES_PER_FIELD;
        row_offset += sizeof(Crtc1DispEnv[0]);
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
