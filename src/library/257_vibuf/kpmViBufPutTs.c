#include "257_vibuf.h"

extern void kpmViBufModifyPts(ViBuf *f, TimeStamp *ts);

int kpmViBufPutTs(ViBuf *f, TimeStamp *ts)
{
	int ret = 0;

	WaitSema(f->sema);
	if (f->count_ts < f->n_ts) {
		kpmViBufModifyPts(f, ts);
		if (ts->pts >= 0 || ts->dts >= 0) {
			f->ts[f->wt_ts].pts = ts->pts;
			f->ts[f->wt_ts].dts = ts->dts;
			f->ts[f->wt_ts].pos = ts->pos;
			f->ts[f->wt_ts].len = ts->len;
			f->count_ts++;
			f->wt_ts = (f->wt_ts + 1) % f->n_ts;
		}
		ret = 1;
	}
	SignalSema(f->sema);
	return ret;
}
