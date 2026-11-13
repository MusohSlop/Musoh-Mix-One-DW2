#include "215_libdma.h"

int sceDmaSync(sceDmaChan *d, int mode, int timeout)
{
	if (mode == 1)
		return d->chcr.STR;
	if (timeout == 0)
		timeout = 0x1000000;
	while (DMA_CHCR_W(d) & D_CHCR_STR_M) {
		if (--timeout < 0) {
			printf("libdma: sync timeout\n");
			dma_force_stop(d);
		}
	}
	return 0;
}
