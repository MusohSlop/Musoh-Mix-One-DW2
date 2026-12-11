#include "288_mpeg.h"

extern void sceIpuStopDMA(void *env);
extern void sceIpuRestartDMA(void *env);

int _defStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
    sceIpuStopDMA(mp->sys->dmaEnv);
}

int _defRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
    sceIpuRestartDMA(mp->sys->dmaEnv);
}
