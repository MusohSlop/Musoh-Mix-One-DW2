#include "257_vibuf.h"

int kpmViBufReset(ViBuf *f)
{
	int i;

	f->isActive = 1;
	f->dmaStart = 0;
	f->dmaN = 0;
	f->readBytes = 0;
	f->count_ts = 0;
	f->wt_ts = 0;
	for (i = 0; i < f->n_ts; i++) {
		f->ts[i].pts = -1;
		f->ts[i].dts = -1;
		f->ts[i].pos = 0;
		f->ts[i].len = 0;
	}
	for (i = 0; i < f->n; i++)
		scTag2(f->tag + i, (void *)DmaAddr(i * VIBUF_ELM_SIZE + (u_int)f->data), 3, VIBUF_ELM_SIZE / 16);
	scTag2(f->tag + i, (void *)DmaAddr(f->tag), 2, 0);
	*D4_QWC = 0;
	*D4_MADR = DmaAddr(f->data);
	*D4_TADR = DmaAddr(f->tag);
	setD4_CHCR(5);
	return 1;
}
