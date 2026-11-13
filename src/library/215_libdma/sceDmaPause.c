#include "215_libdma.h"

int sceDmaPause(sceDmaChan *d)
{
	tD_CHCR chcr = d->chcr;
	tD_CHCR n = chcr;

	n.STR = 0;
	d->chcr = n;
	return chcr.STR;
}
