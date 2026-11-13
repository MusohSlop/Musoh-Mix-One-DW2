#include "037_stageclp.h"

/* CLIP flags of two points against GsWCMATRIX1 (held in VF1..VF4). */
int Vu0ViewVolumeClipWCMATRIX1(VuVector a, VuVector b)
{
    return ee_vu0_clip2_wcm1(a, b);
}
