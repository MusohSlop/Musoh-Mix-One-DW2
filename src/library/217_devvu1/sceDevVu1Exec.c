#include "217_devvu1.h"
#include "ee_macros.h"

void sceDevVu1Exec(u_short addr)
{
	EE_CTC2_VI(addr, 31);
}
