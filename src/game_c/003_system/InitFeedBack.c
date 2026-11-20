#include "003_system.h"

extern int FeedBackID;
extern DispEnv Crtc1DispEnv[2][2];

void InitFeedBack(u64 fbp_bits)
{
    int fbp = (int)fbp_bits;
    int i, j;
    const ConfigRegs *display;
    void *p;
    FeedBackID = 0;
    p = (void *)Crtc1DispEnv;
    display = (const ConfigRegs *)gpDBuffPtr;
    for (i = 0; i < 2; i++) {
        DispEnv *row = (DispEnv *)p + i * 2;
        for (j = 0; j < 2; j++) {
            GsDispFb fb = row[j].dispfb;
            fb.fbp = fbp + (i * 2 + j) * 70;
            fb.fbw = 10;
            fb.psm = 0;
            fb.dbx = 0;
            fb.dby = 0;
            row[j].dispfb = fb;
            row[j].display = display[j].display;
        }
    }
    p = (void *)gpDBuffPtr;
    for (i = 0; i < 2; i++) {
        ((Config *)p)[i].mode = 3;
        ((Config *)p)[i].flag7 = 0;
    }
}
