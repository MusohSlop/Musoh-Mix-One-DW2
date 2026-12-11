#include "257_vibuf.h"

void kpmViBufBeginPut(ViBuf *f, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1)
{
	int es;
	int la;
	int len;
	int n;  /* elements kept for DMA: dmaN plus two */

	WaitSema(f->sema);
	n = f->dmaN + 2;
	la = (f->n - n) * VIBUF_ELM_SIZE - f->readBytes;
	es = ((f->dmaStart + f->dmaN) * VIBUF_ELM_SIZE + f->readBytes) % f->buffSize;
	len = f->buffSize - es;
	if (la <= len) {
		*ptr0 = (unsigned char *)f->data + es;
		*len0 = la;
		*ptr1 = 0;
		*len1 = 0;
	} else {
		*ptr0 = (unsigned char *)f->data + es;
		*len0 = len;
		*ptr1 = (unsigned char *)f->data;
		*len1 = la - (f->buffSize - es);
	}
	SignalSema(f->sema);
}
