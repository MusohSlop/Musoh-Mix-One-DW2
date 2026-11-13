#include "037_stageclp.h"

/* CLIP flags of the eight corners in VF9..VF16 against GsWCMATRIX1: corners 0-3 in bits 24-47. */
long vu0_clip4boundingBox4WCMATRIX1(void)
{
    int first, second;

    ee_vu0_clip_bbox8_wcm1(&first, &second);
    return ((long)first << 24) | second;
}
