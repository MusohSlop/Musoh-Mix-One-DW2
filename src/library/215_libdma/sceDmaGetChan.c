#include "215_libdma.h"

sceDmaChan *dch[10] = {
	(sceDmaChan *)0x10008000, (sceDmaChan *)0x10009000, (sceDmaChan *)0x1000a000,
	(sceDmaChan *)0x1000b000, (sceDmaChan *)0x1000b400, (sceDmaChan *)0x1000c000,
	(sceDmaChan *)0x1000c400, (sceDmaChan *)0x1000c800, (sceDmaChan *)0x1000d000,
	(sceDmaChan *)0x1000d400,
};

sceDmaChan *sceDmaGetChan(int id)
{
	if ((u_int)id < 10)
		return dch[id];
	return 0;
}
