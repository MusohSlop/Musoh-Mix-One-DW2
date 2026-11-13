#include "003_system.h"
extern int FeedBackID;
extern DispEnv Crtc1DispEnv[2][2];
void InitFeedBack(int fbp)
{
int i, j; GsDispFb fb; DispEnv *e; FeedBackID = 0;
 for (j = 0; j < 2; j++) { int base = fbp + j * 140; for (i = 0; i < 2; i++) { e = &Crtc1DispEnv[j][i]; fb = e->dispfb; fb.fbp = base + i * 70; fb.fbw = 10; fb.psm = 0; fb.dbx = 0; fb.dby = 0; e->dispfb = fb; e->display = ((ConfigRegs *)gpDBuffPtr)[i].display; } }
 for (i = 0; i < 2; i++) { gpDBuffPtr[i].mode = 3; gpDBuffPtr[i].flag7 = 0; }
}
