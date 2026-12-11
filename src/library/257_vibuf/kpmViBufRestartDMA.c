#include "257_vibuf.h"

#define IPU_CMD ((volatile u_int *)0x10002000)

extern int getFIFOindex(ViBuf *f, void *addr);

int kpmViBufRestartDMA(ViBuf *f)
{
	int bp = f->env.ipubp & 0x7f;
	int fifo = ((f->env.ipubp >> 16) & 0x3) + ((f->env.ipubp >> 8) & 0xf);
	u_int d4madr = f->env.d4madr - fifo * 16;
	u_int d4qwc = f->env.d4qwc + fifo;
	u_int d4chcr = f->env.d4chcr | 0x100;
	u_int d4tadr = f->env.d4tadr;
	int id;
	int index_now, index_next;

	WaitSema(f->sema);
	if (d4madr < (u_int)f->data) {
		d4qwc = ((u_int)f->data - d4madr) >> 4;
		d4tadr = DmaAddr(f->tag);
		d4madr += f->n * VIBUF_ELM_SIZE;
		id = 0;
		if (f->env.d4madr != (u_int)f->data)
			id = (f->env.d4madr == (u_int)f->data + f->n * VIBUF_ELM_SIZE) ? 0 : 3;
		d4chcr = DmaAddr(f->env.d4chcr) | (id << 28) | 0x100;
		if ((f->n - f->dmaStart) % f->n < 0 || (f->n - f->dmaStart) % f->n >= f->dmaN) {
			f->dmaStart = f->n - 1;
			f->dmaN++;
		}
	} else {
		index_now = getFIFOindex(f, (void *)f->env.d4madr);
		index_next = getFIFOindex(f, (void *)d4madr);
		if (index_now != index_next) {
			d4tadr = DmaAddr(index_now * sizeof(u_long128) + (u_int)f->tag);
			d4qwc = ((u_int)f->data + index_now * VIBUF_ELM_SIZE - d4madr) >> 4;
			id = ((u_int)f->data + (f->env.d4madr - (u_int)f->data) % (u_int)(f->n * VIBUF_ELM_SIZE)
			      == (u_int)f->data + ((f->dmaStart + f->dmaN) % f->n) * VIBUF_ELM_SIZE) ? 0 : 3;
			d4chcr = DmaAddr(f->env.d4chcr) | (id << 28) | 0x100;
			if ((index_next + f->n - f->dmaStart) % f->n < 0
			    || (index_next + f->n - f->dmaStart) % f->n >= f->dmaN) {
				f->dmaStart = index_next;
				f->dmaN++;
			}
		}
	}
	if (f->env.d3madr && f->env.d3qwc) {
		*D3_MADR = f->env.d3madr;
		*D3_QWC = f->env.d3qwc;
		setD3_CHCR(f->env.d3chcr | 0x100);
	}
	if (f->dmaN) {
		while ((int)*IPU_CTRL < 0)
			;
		*IPU_CMD = bp;
		while ((int)*IPU_CTRL < 0)
			;
	}
	*D4_MADR = d4madr;
	*D4_TADR = d4tadr;
	*D4_QWC = d4qwc;
	if (f->dmaN)
		setD4_CHCR(d4chcr);
	*IPU_CTRL = f->env.ipuctrl;
	f->isActive = 1;
	SignalSema(f->sema);
	return 1;
}
