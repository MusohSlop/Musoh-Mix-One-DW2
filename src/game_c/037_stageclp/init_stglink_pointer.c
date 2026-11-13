#include "037_stageclp.h"

extern void *NowDtLink;
extern void *StLink;
extern void *StSciLink;
extern void *BsStLink;
extern void *BsSciLink;
extern VuMatrix GsWCMATRIX1;
extern VuMatrix GsWCMATRIX2;

/* Reset the stage link pointers (scratchpad base) and load both clip matrices into VF1..VF8. */
void init_stglink_pointer(void)
{
    NowDtLink = (void *)0x70000000;
    StLink = 0;
    StSciLink = 0;
    BsStLink = 0;
    BsSciLink = 0;
    ee_vu0_load_wc_matrices(GsWCMATRIX1, GsWCMATRIX2);
}
