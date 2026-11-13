#include "219_devvif1.h"

int sceDevVif1GetFifo(u_long128 *addr, int n)
{
	int i = 0;

	while (n--) {
		if (!(VIF1_STAT & 0x1f000000))
			return i;
		*addr++ = VIF1_FIFO;
		i++;
	}
	return i;
}
