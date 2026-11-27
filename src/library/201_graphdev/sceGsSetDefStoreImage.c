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
	u_int vifcode[4];
	sceGifTagFields giftag;
	u_long bitbltbuf, bitbltbufaddr;
	u_long trxpos, trxposaddr;
	u_long trxreg, trxregaddr;
	u_long finish, finishaddr;
	u_long trxdir, trxdiraddr;
} sceGsStoreImage;

#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
	((u_long)(sbp) | ((u_long)(sbw) << 16) | ((u_long)(spsm) << 24) | \
	 ((u_long)(dbp) << 32) | ((u_long)(dbw) << 48) | ((u_long)(dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
	((u_long)(ssax) | ((u_long)(ssay) << 16) | ((u_long)(dsax) << 32) | \
	 ((u_long)(dsay) << 48) | ((u_long)(dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long)(xdr))

int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm,
	short x, short y, short w, short h)
{
	sp->vifcode[0] = 0;			/* NOP */
	sp->vifcode[1] = 0x06008000;		/* MSKPATH3 */
	sp->vifcode[2] = 0x13000000;		/* FLUSHA */
	sp->vifcode[3] = 0x50000006;		/* DIRECT 6 */
	*(u_long128 *)&sp->giftag = (u_long128){0};
	sp->giftag.NLOOP = 5;
	sp->giftag.EOP = 1;
	sp->giftag.NREG = 1;
	sp->giftag.REGS0 = 0xe;
	sp->bitbltbuf = SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, 0, 0, 0);
	sp->bitbltbufaddr = 0x50;
	sp->trxpos = SCE_GS_SET_TRXPOS(x, y, 0, 0, 0);
	sp->trxposaddr = 0x51;
	sp->trxreg = SCE_GS_SET_TRXREG(w, h);
	sp->trxregaddr = 0x52;
	sp->finish = 0;
	sp->finishaddr = 0x61;
	sp->trxdir = SCE_GS_SET_TRXDIR(1);
	sp->trxdiraddr = 0x53;
	EE_SYNC();
	return sizeof(sceGsStoreImage) >> 4;
}
