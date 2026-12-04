#include "ee_macros.h"

/* SetFogOff: write the "fog off" parameter qword (0, 0, 255, 0) to VU0 data memory qword 1054. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif

void SetFogOff(void)
{
    float fog[4] __attribute__((aligned(16)));

    memset(fog, 0, 16);
    fog[2] = 255.0f;
    ee_vu0_store_vumem(fog, 1054.0f);
}
