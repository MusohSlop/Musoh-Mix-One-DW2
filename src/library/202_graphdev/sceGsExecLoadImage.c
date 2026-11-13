#include "194_graphdev.h"

extern int printf(const char *, ...);

#define D2_CHCR ((volatile u_int *)0x1000a000)
#define D2_MADR ((volatile u_int *)0x1000a010)
#define D2_QWC  ((volatile u_int *)0x1000a020)

typedef struct {
	unsigned long NLOOP:15;
	unsigned long EOP:1;
	unsigned long pad16:16;
	unsigned long id:14;
	unsigned long PRE:1;
	unsigned long PRIM:11;
	unsigned long FLG:2;
	unsigned long NREG:4;
	unsigned long REGS;
} sceGifTagBits;

typedef struct {
	sceGifTagBits giftag0;
	u_long bitbltbuf, bitbltbufaddr;
	u_long trxpos, trxposaddr;
	u_long trxreg, trxregaddr;
	u_long trxdir, trxdiraddr;
	sceGifTagBits giftag1;
} sceGsLoadImage;

int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr)
{
	u_int cnt = 0;

	while (*D2_CHCR & 0x100) {
		if (cnt++ > 0x1000000) {
			printf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
			return -1;
		}
	}
	*D2_QWC = 6;
	if (((u_int)lp & 0x70000000) == 0x70000000)
		*D2_MADR = ((u_int)lp & 0x0fffffff) | 0x80000000;
	else
		*D2_MADR = (u_int)lp & 0x0fffffff;
	*D2_CHCR = 0x101;
	while (*D2_CHCR & 0x100) {
		if (cnt++ > 0x1000000) {
			printf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
			return -1;
		}
	}
	*D2_QWC = lp->giftag1.NLOOP;
	if (((u_int)srcaddr & 0x70000000) == 0x70000000)
		*D2_MADR = ((u_int)srcaddr & 0x0fffffff) | 0x80000000;
	else
		*D2_MADR = (u_int)srcaddr & 0x0fffffff;
	*D2_CHCR = 0x101;
	return 0;
}
