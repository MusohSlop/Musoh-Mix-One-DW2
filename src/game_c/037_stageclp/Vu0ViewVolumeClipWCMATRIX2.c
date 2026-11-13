#include "037_stageclp.h"

/* CLIP flags of two points against GsWCMATRIX2 (held in VF5..VF8). */
int Vu0ViewVolumeClipWCMATRIX2(VuVector a, VuVector b)
{
    return ee_vu0_clip2_wcm2(a, b);
}
