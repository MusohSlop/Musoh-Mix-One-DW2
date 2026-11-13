#include "037_stageclp.h"

/* Load the two world->clip matrices into VF1..VF8 for the clip helpers. */
void set_mat2vu0reg(VuMatrix m1, VuMatrix m2)
{
    ee_vu0_load_wc_matrices(m1, m2);
}
