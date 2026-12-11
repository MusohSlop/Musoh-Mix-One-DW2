#include "257_vibuf.h"

static inline int IsPtsInRegion(int tgt, int pos, int len, int size)
{
	int tgt1 = (tgt + size - pos) % size;
	return tgt1 < len;
}

int kpmViBufModifyPts(ViBuf *f, TimeStamp *new_ts)
{
	TimeStamp *ts;
	int rd = (f->wt_ts - f->count_ts + f->n_ts) % f->n_ts;
	int size = f->n * VIBUF_ELM_SIZE;
	int loop = 1;
	int len;

	if (f->count_ts > 0) {
		while (loop && (ts = f->ts + rd)->len != 0 && new_ts->len != 0) {
			if (IsPtsInRegion(ts->pos, new_ts->pos, new_ts->len, size)) {
				len = new_ts->pos + new_ts->len - ts->pos;
				if (ts->len < len)
					len = ts->len;
				ts->pos = (ts->pos + len) % size;
				ts->len -= len;
				if (ts->len == 0) {
					if (ts->pts >= 0) {
						ts->pts = -1;
						ts->dts = -1;
						ts->pos = 0;
						ts->len = 0;
					}
					f->count_ts = (f->count_ts - 1 < 0) ? 0 : f->count_ts - 1;
				}
			} else {
				loop = 0;
			}
			rd = (rd + 1) % f->n_ts;
		}
	}
	return 0;
}
