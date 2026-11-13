#include "215_libdma.h"

int sceDmaWatch(sceDmaChan *d, void *addr, int mode, int timeout)
{
	if (mode == 1)
		return (u_int)d->madr < (u_int)addr;
	if (timeout == 0)
		timeout = 0x1000000;
	while (DMA_MADR_W(d) < (u_int)addr) {
		if (--timeout < 0) {
			printf("libdma: sync timeout\n");
			dma_force_stop(d);
		}
	}
	return 0;
}
