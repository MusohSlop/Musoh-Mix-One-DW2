#include "215_libdma_wait.h"

void sceDmaRecv(sceDmaChan *d)
{
	tD_CHCR chcr;

	dma_wait_stop(d, 0x1000000);
	d->qwc = 0;
	chcr = d->chcr;
	chcr.MOD = 1;
	chcr.DIR = 0;
	chcr.STR = 1;
	d->chcr = chcr;
}
