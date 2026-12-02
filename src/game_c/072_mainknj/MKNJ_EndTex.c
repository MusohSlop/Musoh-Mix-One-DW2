#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void KPutsReStart(int);   /* as defined */
#else
extern void KPutsReStart(void);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define MKNJ_RESTART_ARG 0   /* PC: as the port passed it (the EE left $a0 as it was) */
#else
#define MKNJ_RESTART_ARG
#endif
#else
extern void KPutsReStart(int);
#define MKNJ_RESTART_ARG 0
#endif

void MKNJ_EndTex(void)
{
    KPutsReStart(MKNJ_RESTART_ARG);
}
