#include "194_graphdev.h"

/* Profile note: assembler 2.10-ee-001003-1 (fills the b delay slot with dsra32). */

extern void *sceGsVSCfunc;
extern int VSync(void);
extern long VSync2(void);

int sceGsSyncV(int mode)
{
	long r;

	if (sceGsVSCfunc == 0) {
		VSync();
		if (sceGsInterMode == 1)
			return (GS_REG(0x1000) >> 13) & 1;
		return 1;
	}
	r = (VSync2() >> 13) & 1;
	if (sceGsInterMode == 1)
		return r;
	return 1;
}
