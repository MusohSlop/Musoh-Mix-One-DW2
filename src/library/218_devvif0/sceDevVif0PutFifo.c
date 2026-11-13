#include "218_devvif0.h"

int sceDevVif0PutFifo(u_long128 *addr, int n)
{
	int i = 0;

	while (n--) {
		if (VIF0_STAT & 0x10000000)
			return i;
		VIF0_FIFO = *addr++;
		i++;
	}
	return i;
}
