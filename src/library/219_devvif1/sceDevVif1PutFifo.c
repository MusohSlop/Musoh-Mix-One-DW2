#include "219_devvif1.h"

int sceDevVif1PutFifo(u_long128 *addr, int n)
{
	int i = 0;

	while (n--) {
		if (VIF1_STAT & 0x10000000)
			return i;
		VIF1_FIFO = *addr++;
		i++;
	}
	return i;
}
