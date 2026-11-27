#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_FB_PAGES 80
#else
#define DW2_FB_PAGES 70
#endif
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
    display = (const ConfigRegs *)gpDBuffPtr;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = (void *)&Crtc1DispEnv[i][j];
            {
                GsDispFb fb = ((DispEnv *)p)->dispfb;
                fb.fbp = fbp + (i * 2 + j) * DW2_FB_PAGES;
                fb.fbw = 10;
                fb.psm = 0;
                fb.dbx = 0;
                fb.dby = 0;
                ((DispEnv *)p)->dispfb = fb;
                ((DispEnv *)p)->display = display[j].display;
            }
        }
    }
    p = (void *)gpDBuffPtr;
    for (i = 0; i < 2; i++) {
        ((Config *)p)[i].mode = 3;
        ((Config *)p)[i].flag7 = 0;
    }
}
