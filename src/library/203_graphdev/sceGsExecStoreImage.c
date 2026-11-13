#include "194_graphdev.h"

extern int printf(const char *, ...);
extern u_long GsGetIMR(void);
extern u_long GsPutIMR(u_long);

#define D1_CHCR    ((volatile u_int *)0x10009000)
#define D1_MADR    ((volatile u_int *)0x10009010)
#define D1_QWC     ((volatile u_int *)0x10009020)
#define GIF_CTRL   ((volatile u_int *)0x10003000)
#define VIF1_STAT  ((volatile u_int *)0x10003c00)
#define VIF1_FBRST ((volatile u_int *)0x10003c10)
#define VIF1_FIFO  ((volatile u_long128 *)0x10005000)
#define GS_CSR     ((volatile u_long *)0x12001000)
#define GS_BUSDIR  ((volatile u_long *)0x12001040)

typedef struct {
	unsigned long SBP:14; unsigned long pad14:2;
	unsigned long SBW:6; unsigned long pad22:2;
	unsigned long SPSM:6; unsigned long pad30:2;
	unsigned long DBP:14; unsigned long pad46:2;
	unsigned long DBW:6; unsigned long pad54:2;
	unsigned long DPSM:6; unsigned long pad62:2;
} sceGsBitbltbuf;

typedef struct {
	unsigned long RRW:12; unsigned long pad12:20;
	unsigned long RRH:12; unsigned long pad44:20;
} sceGsTrxreg;

typedef struct {
	u_int vifcode[4];
	sceGifTag giftag;
	sceGsBitbltbuf bitbltbuf;
	long bitbltbufaddr;
	u_long trxpos;
	long trxposaddr;
	sceGsTrxreg trxreg;
	long trxregaddr;
	u_long finish;
	long finishaddr;
	u_long trxdir;
	long trxdiraddr;
} sceGsStoreImage;

#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))

int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr)
{
	static u_int init_mp3[4] __attribute__((aligned(16))) = { 0x06000000, 0, 0, 0 };
	u_long128 dummy[1];
	u_int cnt = 0;
	int rrw, rrh;
	int size;
	int total;
	int rest = 0;
	int qwc8 = 0;
	int qwc1 = 0;
	int extra = 0;
	int h = 0;
	u_long imr;
	int i;

	rrw = sp->trxreg.RRW;
	rrh = sp->trxreg.RRH;
	switch (sp->bitbltbuf.SPSM) {
	case 0x00: case 0x30:
		size = rrw * rrh * 4;
		rest = size & 0xf;
		qwc1 = (size >> 4) & 7;
		qwc8 = (size >> 4) & 0xfffffff8;
		if (rest == 0) {
			h = rrh;
			extra = 0;
		} else {
			h = (rrh + 3) & 0xfffffffc;
			total = rrw * h;
			extra = (total >> 2) - qwc8 - qwc1 - 1;
		}
		break;
	case 0x01: case 0x31:
		size = rrw * rrh * 3;
		rest = size & 0xf;
		qwc1 = (size >> 4) & 7;
		qwc8 = (size >> 4) & 0xfffffff8;
		if (rest == 0) {
			h = rrh;
			extra = 0;
		} else {
			h = (rrh + 15) & 0xfffffff0;
			total = rrw * h;
			total = ((total * 3) >> 4) - qwc8;
			extra = total - qwc1 - 1;
		}
		break;
	case 0x02: case 0x0a: case 0x32: case 0x3a:
		size = rrw * rrh * 2;
		rest = size & 0xf;
		qwc1 = (size >> 4) & 7;
		qwc8 = (size >> 4) & 0xfffffff8;
		if (rest == 0) {
			h = rrh;
			extra = 0;
		} else {
			h = (rrh + 7) & 0xfffffff8;
			total = rrw * h;
			extra = (total >> 3) - qwc8 - qwc1 - 1;
		}
		break;
	case 0x13: case 0x1b:
		size = rrw * rrh;
		rest = size & 0xf;
		qwc1 = (size >> 4) & 7;
		qwc8 = (size >> 4) & 0xfffffff8;
		if (rest == 0) {
			h = rrh;
			extra = 0;
		} else {
			h = (rrh + 7) & 0xfffffff8;
			total = rrw * h;
			extra = (total >> 4) - qwc8 - qwc1 - 1;
		}
		break;
	case 0x14: case 0x24: case 0x2c:
		size = (rrw * rrh) >> 1;
		rest = size & 0xf;
		qwc1 = (size >> 4) & 7;
		qwc8 = (size >> 4) & 0xfffffff8;
		if (rest == 0) {
			h = rrh;
			extra = 0;
		} else {
			h = (rrh + 7) & 0xfffffff8;
			total = rrw * h;
			extra = (total >> 5) - qwc8 - qwc1 - 1;
		}
		break;
	}
	if (rest)
		*(u_long *)((u_int)&sp->trxreg | 0x20000000) = SCE_GS_SET_TRXREG(sp->trxreg.RRW, h);

	while (*D1_CHCR & 0x100) {
		if (cnt++ > 0x1000000) {
			printf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
			return -1;
		}
	}
	imr = GsPutIMR(GsGetIMR() | 0x200);
	*GS_CSR = 2;
	*D1_QWC = 7;
	if (((u_int)sp & 0x70000000) == 0x70000000)
		*D1_MADR = ((u_int)sp & 0x0fffffff) | 0x80000000;
	else
		*D1_MADR = (u_int)sp & 0x0fffffff;
	*D1_CHCR = 0x101;
	while (*D1_CHCR & 0x100) {
		if (cnt++ > 0x1000000) {
			printf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
			return -1;
		}
	}
	while (!(*GS_CSR & 2)) {
		if (cnt++ > 0x1000000) {
			printf("sceGsExecStoreImage: GS does not terminate\r\n");
			*VIF1_FIFO = *(u_long128 *)init_mp3;
			return -1;
		}
	}
	*VIF1_STAT = 0x00800000;
	*GS_BUSDIR = 1;
	*D1_QWC = qwc8;
	if (((u_int)dstaddr & 0x70000000) == 0x70000000)
		*D1_MADR = ((u_int)dstaddr & 0x0fffffff) | 0x80000000;
	else
		*D1_MADR = (u_int)dstaddr & 0x0fffffff;
	*D1_CHCR = 0x100;
	while (*D1_CHCR & 0x100) {
		if (cnt++ > 0x1000000) {
			printf("sceGsExecStoreImage: DMA Ch.1 (GS->MEM) does not terminate\r\n");
			*GS_CSR = 0x100;
			*GS_BUSDIR = 0;
			*GIF_CTRL = 1;
			*VIF1_FBRST = 1;
			return -1;
		}
	}
	for (i = 0; i < qwc1; i++) {
		while (!(*VIF1_STAT & 0x1f000000)) {
			if (cnt++ > 0x1000000) {
				printf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
				*GS_CSR = 0x100;
				*GS_BUSDIR = 0;
				*GIF_CTRL = 1;
				*VIF1_FBRST = 1;
				return -1;
			}
		}
		dstaddr[qwc8 + i] = *VIF1_FIFO;
	}
	if (rest) {
		while (!(*VIF1_STAT & 0x1f000000)) {
			if (cnt++ > 0x1000000) {
				printf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
				*GS_CSR = 0x100;
				*GS_BUSDIR = 0;
				*GIF_CTRL = 1;
				*VIF1_FBRST = 1;
				return -1;
			}
		}
		dummy[0] = *VIF1_FIFO;
		for (i = 0; i < rest; i++)
			((u_char *)&dstaddr[qwc8 + qwc1])[i] = ((u_char *)dummy)[i];
		for (i = 0; i < extra; i++) {
			while (!(*VIF1_STAT & 0x1f000000)) {
				if (cnt++ > 0x1000000) {
					printf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
					*GS_CSR = 0x100;
					*GS_BUSDIR = 0;
					*GIF_CTRL = 1;
					*VIF1_FBRST = 1;
					return -1;
				}
			}
			dummy[0] = *VIF1_FIFO;
		}
	}
	*VIF1_STAT = 0;
	*GS_BUSDIR = 0;
	GsPutIMR(imr);
	*GS_CSR = 2;
	*VIF1_FIFO = *(u_long128 *)init_mp3;
	return 0;
}
