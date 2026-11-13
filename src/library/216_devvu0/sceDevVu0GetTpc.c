#include "216_devvu0.h"
#include "ee_macros.h"

u_short sceDevVu0GetTpc(void)
{
	u_int tpc;

	EE_CFC2_VI(tpc, 26);
	return tpc;
}
