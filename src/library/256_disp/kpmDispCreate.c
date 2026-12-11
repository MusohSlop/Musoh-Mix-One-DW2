#include "256_disp.h"
#include "region.h"

#if DW2_REGION >= DW2_REGION_EU
#define KPM_GS_OMODE 3      /* SCE_GS_PAL */
#define KPM_DISP_HEIGHT 512
#else
#define KPM_GS_OMODE 2      /* SCE_GS_NTSC */
#define KPM_DISP_HEIGHT 448
#endif

typedef unsigned long u_long;
typedef struct {
	unsigned int DX:12; unsigned int DY:11; unsigned int MAGH:4; unsigned int MAGV:2; unsigned int p0:3;
	unsigned int DW:12; unsigned int DH:11; unsigned int p1:9;
} sceGsDisplay;
typedef struct {
	u_long FBP:9; u_long FBW:6; u_long PSM:5; u_long p0:12;
	u_long DBX:11; u_long DBY:11; u_long p1:10;
} sceGsDispfb;
typedef struct {
	u_long FBP:9; u_long p0:7; u_long FBW:6; u_long p1:2;
	u_long PSM:6; u_long p2:2; u_long FBMSK:32;
} sceGsFrame;
typedef struct {
	u_long ZBP:9; u_long p0:15; u_long PSM:4; u_long p1:4; u_long ZMSK:1; u_long p2:31;
} sceGsZbuf;
typedef struct { u_long DTHE:1; u_long p0:63; } sceGsDthe;
typedef struct {
	u_long pmode;
	u_long smode2;
	sceGsDispfb dispfb;
	sceGsDisplay display;
	u_long bgcolor;
} sceGsDispEnv;
typedef struct {
	sceGsFrame frame; u_long frameaddr;
	sceGsZbuf zbuf; u_long zbufaddr;
	u_long xyoffset, xyoffsetaddr;
	u_long scissor, scissoraddr;
	u_long prmodecont, prmodecontaddr;
	u_long colclamp, colclampaddr;
	sceGsDthe dthe; u_long dtheaddr;
	u_long test, testaddr;
} sceGsDrawEnv;
typedef struct { u_long tag[2]; } sceGifTag;
typedef struct { u_long data[12]; } sceGsClear;
typedef struct {
	sceGsDispEnv disp[2];
	sceGifTag giftag0;
	sceGsDrawEnv draw01;
	sceGsDrawEnv draw02;
	sceGsClear clear0;
	sceGifTag giftag1;
	sceGsDrawEnv draw11;
	sceGsDrawEnv draw12;
	sceGsClear clear1;
} sceGsDBuffDc;

typedef struct {
	sceGsDBuffDc db;	/* 0x000 */
	int pad330;		/* 0x330 */
	int size;		/* 0x334 */
	int width;		/* 0x338 */
	int height;		/* 0x33c */
} KpmDisp;

extern void sceGsResetPath(void);
extern void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
extern void sceGsSetDefDBuffDc(sceGsDBuffDc *db, short psm, short w, short h, short ztest, short zpsm, short clear);
extern int sceGsSyncPath(int mode, unsigned short timeout);
extern int FlushCache(int);
extern short sceGsFFMode;

void kpmDispCreate(KpmDisp *d, int width, int height, int ofx, int ofy)
{
	sceGsDBuffDc *db = &d->db;
	int zbp;

	iPlayMovIsCountVblank = 0;
	iPlayMovVblankCount = 0;
	iPlayMovFrameDropCount = 0;
	iPlayMovDisplayPage = 0;
	iPlayMovIsSwitchWait = 0;
	d->pad330 = 0;
	d->size = (width + 63) / 64 * (((height + 31) / 32) << 11) >> 11;
	d->width = width;
	d->height = height;
	sceGsResetPath();
	sceGsResetGraph(1, 1, KPM_GS_OMODE, 0);
	sceGsFFMode = 0;
	sceGsSetDefDBuffDc(db, 0, 640, KPM_DISP_HEIGHT, 0, 50, 0);
	db->draw11.dthe.DTHE = 0;
	zbp = db->draw01.zbuf.ZBP;
	db->draw01.dthe.DTHE = 0;
	db->draw12.dthe.DTHE = 0;
	db->draw02.dthe.DTHE = 0;
	db->disp[1].dispfb.FBP = (unsigned short)zbp;
	db->draw02.frame.FBP = zbp;
	db->draw01.frame.FBP = zbp;
	db->draw12.zbuf.ZBP = zbp * 2;
	db->draw02.zbuf.ZBP = zbp * 2;
	db->draw11.zbuf.ZBP = zbp * 2;
	db->draw01.zbuf.ZBP = zbp * 2;
	db->disp[0].display.DX = db->disp[1].display.DX += ofx * (db->disp[1].display.MAGH + 1);
	db->disp[0].display.DY = db->disp[1].display.DY += ofy;
	FlushCache(0);
	sceGsSwapDBuffDc(db, 0);
	sceGsSyncPath(0, 0);
	sceGsSyncPath(0, 0);
}
