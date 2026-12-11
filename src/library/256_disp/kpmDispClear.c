#include "256_disp.h"

extern QWORD *setGIFtag(QWORD *p, long regs, int nreg, int flg, int prim, int pre, int eop, int nloop);
extern QWORD *setFRAME_1(QWORD *p, unsigned int fbp, unsigned int fbw, unsigned int psm, unsigned int fbmsk);
extern QWORD *setXYOFFSET_1(QWORD *p, unsigned int x, unsigned int y);
extern QWORD *setSCISSOR_1(QWORD *p, unsigned int x0, unsigned int x1, unsigned int y0, unsigned int y1);
extern QWORD *setFlatRect(QWORD *p, int *rect, unsigned int rgba);
extern int sceGsSyncPath(int mode, unsigned short timeout);
extern int sceGsPutDrawEnv(void *giftag);

#define D2_MADR ((volatile unsigned int *)0x1000a010)

typedef struct {
	unsigned char pad0[80];
	unsigned char giftag0[448 - 80];	/* sceGsDBuffDc.giftag0 */
	unsigned char giftag1[816 - 448];	/* sceGsDBuffDc.giftag1 */
	int pad330[2];
	int width;			/* 0x338 */
	int height;			/* 0x33c */
} KpmDisp;

extern QWORD clearTags[];

void kpmDispClear(KpmDisp *d, unsigned int rgba)
{
	int rect[4];
	unsigned int tags = (unsigned int)clearTags & 0x0fffffff;
	QWORD *p;

	rect[0] = 0;
	rect[1] = 0;
	rect[2] = d->width << 4;
	rect[3] = ((d->height + 31) / 32) << 10;
	p = setGIFtag((QWORD *)(tags | 0x20000000), 14, 1, 0, 0, 0, 1, 7);
	p = setFRAME_1(p, 0, (d->width + 63) / 64, 0, 0);
	p = setXYOFFSET_1(p, 0, 0);
	p = setSCISSOR_1(p, 0, d->width - 1, 0, ((d->height + 31) / 32 << 6) - 1);
	setFlatRect(p, rect, rgba);
	sceGsSyncPath(0, 0);
	*D2_MADR = tags;
	*D2_QWC = 8;
	*D2_CHCR = 0x101;
	sceGsSyncPath(0, 0);
	sceGsPutDrawEnv(iPlayMovDisplayPage ? d->giftag1 : d->giftag0);
	sceGsSyncPath(0, 0);
}
