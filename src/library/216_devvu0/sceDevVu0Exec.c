#include "216_devvu0.h"
#include "ee_macros.h"

void sceDevVu0Exec(u_short addr)
{
	EE_CTC2_VI(addr, 27);
	EE_VCALLMSR_VI27();
}
