#include "257_vibuf.h"

static inline int IsPtsInRegion(int tgt, int pos, int len, int size)
{
	int tgt1 = (tgt + size - pos) % size;
	return tgt1 < len;
}

int kpmViBufGetTs(ViBuf *f, TimeStamp *ts)
{
	u_int d4madr = *D4_MADR;
	u_int ipubp = *IPU_BP;
	int bp = f->env.ipubp & 0x7f;
	int size = f->n * VIBUF_ELM_SIZE;
	u_int addr = d4madr - (((ipubp >> 16) & 0x3) + ((ipubp >> 8) & 0xf)) * 16;
	int isGot = 0;
	int pos;
	int count;
	int i;
	int wt;
	TimeStamp *t;

	WaitSema(f->sema);
	ts->pts = -1;
	ts->dts = -1;
	pos = (addr + (bp >> 3) + size - (u_int)f->data) % size;
	count = f->count_ts;
	wt = f->wt_ts;
	for (i = 0; i < count && !isGot; i++) {
		t = f->ts + (wt - count + f->n_ts + i) % f->n_ts;
		if (IsPtsInRegion(pos, t->pos, t->len, size)) {
			isGot = 1;
			ts->pts = t->pts;
			ts->dts = t->dts;
			t->pts = -1;
			t->dts = -1;
			f->count_ts -= (f->count_ts < 2) ? f->count_ts : 1;
		}
	}
	SignalSema(f->sema);
	return 1;
}
