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
	/* Scalars, not a struct: any stack-slot local (frame_offset != 0) makes the 990721 sibcall pass
	   refuse the closing tail call to setDMAscTag. */
	int off0, off1;		/* display offset in pixels: x, y */
	int mb0, mb1;		/* image size in macroblocks */
	int skip0, skip1;	/* first macroblock column/row shown */
	QWORD *q = (QWORD *)(((unsigned int)tags & 0x0fffffff) | 0x20000000);
	int fbp;
	int fbw;
	int nx, ny;
	int endx, endy;
	int i, j;
	int eop;

	mb0 = imagew >> 4;
	mb1 = imageh >> 4;
	if (page == 0)
		fbp = (d->height + 31) / 32 * ((d->width + 63) / 64 << 5);
	else
		fbp = 0;
	fbw = (d->width + 63) / 64;
	skip0 = 0;
	skip1 = 0;
	nx = mb0;
	ny = mb1;
	if (dispw < imagew) {
		nx = dispw / 16;
		skip0 = (imagew / 16 - nx) / 2;
		off0 = -skip0 * 16;
	} else {
		off0 = (dispw - imagew) / 2;
	}
	if (disph < imageh) {
		ny = disph / 16;
		skip1 = (imageh / 16 - ny) / 2;
		off1 = -skip1 * 16;
	} else {
		off1 = (disph - imageh) / 2;
	}
	endx = skip0 + nx;
	q = setDMAscTag(q, 0, 0, 0, 1, 0, 3);
	endy = skip1 + ny;
	q = setGIFtag(q, 0xe, 1, 0, 0, 0, 0, 2);
	q = setBITBLTBUF(q, fbp, fbw, 0);
	q = setTRXREG(q, 16, 16);
	for (i = 0; i < mb0; i++) {
		int destination_y = off1;

		for (j = 0; j < mb1; j++) {
			if (i >= skip0 && i < endx && j >= skip1 && j < endy) {
				eop = (j == endy - 1 && i == endx - 1);
				q = setDMAscTag(q, 0, 0, 0, 1, 0, 4);
				q = setGIFtag(q, 0xe, 1, 0, 0, 0, 0, 2);
				q = setTRXPOS(q, 0, off0 + i * 16, destination_y);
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
