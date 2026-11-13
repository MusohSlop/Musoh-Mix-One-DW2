#include "037_stageclp.h"

/* Build the eight bounding-box corners of (lo, hi) in VF9..VF16. */
void vu0_getBoundingBoxVec(VuVector lo, VuVector hi)
{
    ee_vu0_bbox_corners(lo, hi);
}
