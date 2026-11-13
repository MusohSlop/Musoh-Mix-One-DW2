#include "215_libdma.h"

/* Assembler 2.10-ee-001003-1: the original has the D_STADR load in the branch delay slot. */
void *sceDmaPutStallAddr(void *addr)
{
	void *old = (void *)DGET_D_STADR();

	if (addr != (void *)-1)
		DPUT_D_STADR((u_int)addr);
	return old;
}
