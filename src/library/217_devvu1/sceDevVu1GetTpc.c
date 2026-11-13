#include "217_devvu1.h"

u_short sceDevVu1GetTpc(void)
{
	u_long128 data;

	sceVu0MemReadQ(&data, 0x43a);
	return *(u_short *)&data;
}
