#include "217_devvu1.h"
#include "ee_macros.h"

int sceVuCheckBusy(void)
{
	u_int stat;

	EE_CFC2_VI(stat, 29);
	if ((stat & 0xf) == 1)
		return 1;
	if ((stat & 0xf00) == 0x100)
		return 1;
	return 0;
}
