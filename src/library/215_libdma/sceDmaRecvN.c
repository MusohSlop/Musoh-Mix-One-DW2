#include "215_libdma_wait.h"

void sceDmaRecvN(sceDmaChan *d, void *addr, int size)
{
	tD_CHCR chcr;

	dma_wait_stop(d, 0x1000000);
	if (d->madr != (void *)-1)
		d->madr = addr;
	d->qwc = size;
	chcr = d->chcr;
	chcr.MOD = 0;
	chcr.DIR = 0;
	chcr.STR = 1;
	d->chcr = chcr;
}
