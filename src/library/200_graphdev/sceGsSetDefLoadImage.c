#include "194_graphdev.h"
#include "ee_macros.h"

typedef struct {
	unsigned long NLOOP:15;
	unsigned long EOP:1;
	unsigned long pad16:16;
	unsigned long id:14;
	unsigned long PRE:1;
	unsigned long PRIM:11;
	unsigned long FLG:2;
	unsigned long NREG:4;
	unsigned long REGS0:4; unsigned long REGS1:4; unsigned long REGS2:4; unsigned long REGS3:4;
	unsigned long REGS4:4; unsigned long REGS5:4; unsigned long REGS6:4; unsigned long REGS7:4;
	unsigned long REGS8:4; unsigned long REGS9:4; unsigned long REGS10:4; unsigned long REGS11:4;
	unsigned long REGS12:4; unsigned long REGS13:4; unsigned long REGS14:4; unsigned long REGS15:4;
} sceGifTagFields;

typedef struct {
	sceGifTagFields giftag0;
	u_long bitbltbuf, bitbltbufaddr;
	u_long trxpos, trxposaddr;
	u_long trxreg, trxregaddr;
	u_long trxdir, trxdiraddr;
	sceGifTagFields giftag1;
} sceGsLoadImage;

extern int printf(const char *, ...);

#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
	((u_long)(sbp) | ((u_long)(sbw) << 16) | ((u_long)(spsm) << 24) | \
	 ((u_long)(dbp) << 32) | ((u_long)(dbw) << 48) | ((u_long)(dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
	((u_long)(ssax) | ((u_long)(ssay) << 16) | ((u_long)(dsax) << 32) | \
	 ((u_long)(dsay) << 48) | ((u_long)(dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long)(xdr))

int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm,
	short x, short y, short w, short h)
{
	int size = 0;

	switch (dpsm) {
	case 0x00:	/* PSMCT32 */
	case 0x30:	/* PSMZ32 */
		size = w * h >> 2;
		break;
	case 0x01:	/* PSMCT24 */
	case 0x31:	/* PSMZ24 */
		size = w * h * 3 >> 4;
		break;
	case 0x02:	/* PSMCT16 */
	case 0x0a:	/* PSMCT16S */
	case 0x32:	/* PSMZ16 */
	case 0x3a:	/* PSMZ16S */
		size = w * h >> 3;
		break;
	case 0x13:	/* PSMT8 */
	case 0x1b:	/* PSMT8H */
		size = w * h >> 4;
		break;
	case 0x14:	/* PSMT4 */
	case 0x24:	/* PSMT4HL */
	case 0x2c:	/* PSMT4HH */
		size = w * h >> 5;
		break;
	}
	if (size > 32767) {
		printf("sceGsSetDefLoadImage: too big size\r\n");
		return 0;
	}
	*(u_long128 *)&lp->giftag0 = (u_long128){0};
	lp->giftag0.NLOOP = 4;
	lp->giftag0.NREG = 1;
	lp->giftag0.REGS0 = 0xe;
	lp->bitbltbuf = SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm);
	lp->bitbltbufaddr = 0x50;
	lp->trxpos = SCE_GS_SET_TRXPOS(0, 0, x, y, 0);
	lp->trxposaddr = 0x51;
	lp->trxreg = SCE_GS_SET_TRXREG(w, h);
	lp->trxregaddr = 0x52;
	lp->trxdir = SCE_GS_SET_TRXDIR(0);
	lp->trxdiraddr = 0x53;
	*(u_long128 *)&lp->giftag1 = (u_long128){0};
	lp->giftag1.NLOOP = size;
	lp->giftag1.EOP = 1;
	lp->giftag1.FLG = 2;
	EE_SYNC();
	return sizeof(sceGsLoadImage) >> 4;
}
