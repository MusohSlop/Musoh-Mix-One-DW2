/* libdma.c: the timed wait shared (inlined) by sceDmaSend/SendN/SendI/Recv/RecvN/RecvI.
 * Kept out of 215_libdma.h because GCC emits its string literal into every object that
 * includes it, which would shift .rodata of the units that do not use it. */
#ifndef LIBDMA_215_WAIT_H
#define LIBDMA_215_WAIT_H
#include "215_libdma.h"

/* Wait for the channel to stop; after about 2^24 polls report and force-stop it. */
static __inline__ void dma_wait_stop(sceDmaChan *d, int count)
{
	while (DMA_CHCR_W(d) & D_CHCR_STR_M) {
		if (--count < 0) {
			printf("libdma: sync timeout\n");
			dma_force_stop(d);
		}
	}
}

#endif
