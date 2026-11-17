#include "256_disp.h"

extern QWORD *setDMAscTag(QWORD *p, int spr, unsigned int addr, unsigned int irq, unsigned int id, unsigned int pce, unsigned int qwc);
extern QWORD *setGIFtag(QWORD *p, long regs, int nreg, int flg, int prim, int pre, int eop, int nloop);
extern QWORD *setBITBLTBUF(QWORD *p, unsigned int dbp, unsigned int dbw, unsigned int dpsm);
extern QWORD *setTRXREG(QWORD *p, unsigned int w, unsigned int h);
extern QWORD *setTRXPOS(QWORD *p, unsigned int dir, unsigned int dsax, unsigned int dsay);
extern QWORD *setTRXDIR(QWORD *p, unsigned int xdir);

typedef struct {
	unsigned char db[0x330];	/* sceGsDBuffDc */
	int pad330;
	int size;
	int width;			/* 0x338 */
	int height;			/* 0x33c */
} KpmDisp;

void kpmDispSetTags(KpmDisp *d, QWORD *tags, unsigned char *image, int page, int unused4, int unused5,
	int dispw, int disph, int imagew, int imageh)
{
	struct {
		int off[2];	/* display offset in pixels: [0] x, [1] y */
		int mb[2];	/* image size in macroblocks */
		int skip[2];	/* first macroblock column/row shown */
	} t;
	QWORD *q = (QWORD *)(((unsigned int)tags & 0x0fffffff) | 0x20000000);
	int fbp;
	int fbw;
	int nx, ny;
	int endx, endy;
	int i, j;
	int eop;

	t.mb[0] = imagew >> 4;
	t.mb[1] = imageh >> 4;
	if (page == 0)
		fbp = (d->height + 31) / 32 * ((d->width + 63) / 64 << 5);
	else
		fbp = 0;
	fbw = (d->width + 63) / 64;
	t.skip[0] = 0;
	t.skip[1] = 0;
	nx = t.mb[0];
	ny = t.mb[1];
	if (dispw < imagew) {
		nx = dispw / 16;
		t.skip[0] = (imagew / 16 - nx) / 2;
		t.off[0] = -t.skip[0] * 16;
	} else {
		t.off[0] = (dispw - imagew) / 2;
	}
	if (disph < imageh) {
		ny = disph / 16;
		t.skip[1] = (imageh / 16 - ny) / 2;
		t.off[1] = -t.skip[1] * 16;
	} else {
		t.off[1] = (disph - imageh) / 2;
	}
	endx = t.skip[0] + nx;
	q = setDMAscTag(q, 0, 0, 0, 1, 0, 3);
	endy = t.skip[1] + ny;
	q = setGIFtag(q, 0xe, 1, 0, 0, 0, 0, 2);
	q = setBITBLTBUF(q, fbp, fbw, 0);
	q = setTRXREG(q, 16, 16);
	for (i = 0; i < t.mb[0]; i++) {
		int destination_y = t.off[1];

		for (j = 0; j < t.mb[1]; j++) {
			if (i >= t.skip[0] && i < endx && j >= t.skip[1] && j < endy) {
				eop = (i == endx - 1 && j == endy - 1);
				q = setDMAscTag(q, 0, 0, 0, 1, 0, 4);
				q = setGIFtag(q, 0xe, 1, 0, 0, 0, 0, 2);
				q = setTRXPOS(q, 0, t.off[0] + i * 16, destination_y);
				q = setTRXDIR(q, 0);
				q = setGIFtag(q, 0, 0, 2, 0, 0, eop, 64);
				q = setDMAscTag(q, 0, (unsigned int)image & 0x0fffffff, 0, 3, 0, 64);
			}
			image += 1024;
			destination_y += 16;
		}
	}
	setDMAscTag(q, 0, 0, 0, 7, 0, 0);
}
