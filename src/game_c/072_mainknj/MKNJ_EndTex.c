#include "region.h"
#if DW2_REGION >= DW2_REGION_US
extern void KPutsReStart(void);
#define MKNJ_RESTART_ARG
#else
extern void KPutsReStart(int);
#define MKNJ_RESTART_ARG 0
#endif

void MKNJ_EndTex(void)
{
    KPutsReStart(MKNJ_RESTART_ARG);
}
