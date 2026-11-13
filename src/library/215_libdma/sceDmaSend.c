#include "215_libdma_wait.h"

void sceDmaSend(sceDmaChan *d, void *tag)
{
	tD_CHCR chcr;

	dma_wait_stop(d, 0x1000000);
	if (d->tadr != (sceDmaTag *)-1)
		d->tadr = (sceDmaTag *)tag;
	d->qwc = 0;
	chcr = d->chcr;
	chcr.MOD = 1;
	chcr.DIR = 1;
	chcr.STR = 1;
	d->chcr = chcr;
}
