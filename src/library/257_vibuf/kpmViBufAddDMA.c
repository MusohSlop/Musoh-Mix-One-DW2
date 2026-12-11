#include "257_vibuf.h"

extern int getFIFOindex(ViBuf *f, void *addr);

int kpmViBufAddDMA(ViBuf *f)
{
	int i;
	int n;
	int id;
	int consume;
	int last, first;
	int pending_end;
	int isNewData = 0;
	u_int d4chcr;

	WaitSema(f->sema);
	if (!f->isActive)
		return 0;
	setD4_CHCR(5);
	d4chcr = *D4_CHCR;
	id = getFIFOindex(f, (void *)*D4_MADR);
	consume = (id + f->n - f->dmaStart) % f->n;
	f->dmaStart = (f->dmaStart + consume) % f->n;
	f->dmaN -= consume;
	pending_end = f->dmaStart + f->dmaN;
	first = pending_end % f->n;
	n = f->readBytes / VIBUF_ELM_SIZE;
	f->readBytes -= n * VIBUF_ELM_SIZE;
	if (n > 0) {
		int prev = f->n - 1;

		prev = (pending_end + prev) % f->n;

		scTag2(f->tag + prev, f->data + prev * (VIBUF_ELM_SIZE / 16), 3, VIBUF_ELM_SIZE / 16);
		isNewData = 1;
	}
	last = first;
	for (i = 0; i < n; i++) {
		int tagid = i == n - 1 ? 0 : 3;
		scTag2(f->tag + last, f->data + last * (VIBUF_ELM_SIZE / 16), tagid, VIBUF_ELM_SIZE / 16);
		last = (last + 1) % f->n;
	}
	f->dmaN += n;
	if (f->dmaN) {
		if (isNewData)
			d4chcr = (d4chcr & 0x0fffffff) | 0x30000000;
		setD4_CHCR(d4chcr | 0x100);
	}
	SignalSema(f->sema);
	return 1;
}
