#include "194_graphdev.h"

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
	unsigned long FBP:9; unsigned long FBW:6; unsigned long PSM:5; unsigned long p0:12;
	unsigned long DBX:11; unsigned long DBY:11; unsigned long p1:10;
} sceGsDispfb;

typedef struct {
	unsigned long FBP:9; unsigned long p0:7; unsigned long FBW:6; unsigned long p1:2;
	unsigned long PSM:6; unsigned long p2:2; unsigned long FBMSK:32;
} sceGsFrame;

typedef struct {
	u_long pmode;
	u_long smode2;
	sceGsDispfb dispfb;
	u_long display;
	u_long bgcolor;
} sceGsDispEnvF;

typedef struct {
	sceGsFrame frame1; u_long frame1addr;
	u_long rest[14];
} sceGsDrawEnv1F;

typedef struct {
	sceGsFrame frame2; u_long frame2addr;
	u_long rest[14];
} sceGsDrawEnv2F;

typedef struct {
	sceGsDispEnvF disp[2];
	sceGifTagFields giftag0;
	sceGsDrawEnv1F draw01;
	sceGsDrawEnv2F draw02;
	sceGsClear clear0;
	sceGifTagFields giftag1;
	sceGsDrawEnv1F draw11;
	sceGsDrawEnv2F draw12;
	sceGsClear clear1;
} sceGsDBuffDcF;

extern void sceGsSetDefDispEnv(void *disp, short psm, short w, short h, short dx, short dy);
extern int sceGsSetDefDrawEnv(void *draw, short psm, short w, short h, short ztest, short zpsm);
extern int sceGsSetDefDrawEnv2(void *draw, short psm, short w, short h, short ztest, short zpsm);
extern int sceGsSetDefClear(void *cp, short ztest, short x, short y, short w, short h,
	u_char r, u_char g, u_char b, u_char a, u_int z);
extern short sceGszbufaddr(int psm, short w, short h);

void sceGsSetDefDBuffDc(sceGsDBuffDcF *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
	int fbp;

	sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
	sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
	sceGsSetDefDrawEnv(&db->draw01, psm, w, h, ztest, zpsm);
	sceGsSetDefDrawEnv2(&db->draw02, psm, w, h, ztest, zpsm);
	sceGsSetDefDrawEnv(&db->draw11, psm, w, h, ztest, zpsm);
	sceGsSetDefDrawEnv2(&db->draw12, psm, w, h, ztest, zpsm);
	if (clear) {
		sceGsSetDefClear(&db->clear0, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
		sceGsSetDefClear(&db->clear1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
	}
	*(u_long128 *)&db->giftag0 = (u_long128){0};
	*(u_long128 *)&db->giftag1 = (u_long128){0};
	db->giftag0.NLOOP = clear ? 22 : 16;
	db->giftag0.EOP = 1;
	db->giftag0.NREG = 1;
	db->giftag0.REGS0 = 0xe;
	db->giftag1.NLOOP = clear ? 22 : 16;
	db->giftag1.EOP = 1;
	db->giftag1.NREG = 1;
	db->giftag1.REGS0 = 0xe;
	fbp = sceGszbufaddr(psm, w, h);
	if ((sceGsInterMode == 1 && sceGsFFMode == 1) || sceGsInterMode == 0) {
		short half = fbp >> 1;

		db->disp[1].dispfb.FBP = half;
		db->draw01.frame1.FBP = fbp >> 1;
		db->draw02.frame2.FBP = fbp >> 1;
	}
}
