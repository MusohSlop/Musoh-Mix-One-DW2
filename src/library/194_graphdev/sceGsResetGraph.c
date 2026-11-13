#include "194_graphdev.h"

extern short sceGsOutMode;
extern void *sceGsVSCfunc;
extern int sceGsVSCid;
extern u_long GsPutIMR(u_long imr);
extern void SetGsCrt(short interlace, short omode, short ffmode);
extern int DisableIntc(int cause);
extern int RemoveIntcHandler(int cause, int hid);

#define GS_CSR GS_REG(0x1000)

void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
	switch (mode) {
	case 0:
		sceGsInterMode = inter;
		sceGsOutMode = omode;
		GS_CSR = 0x200;		/* RESET */
		sceGsVersion = (u_short)((GS_CSR >> 16) & 0xff);
		GsPutIMR(0xff00);
		sceGsFFMode = ffmode != 0;
		if (sceGsVSCfunc) {
			DisableIntc(2);
			RemoveIntcHandler(2, sceGsVSCid);
			sceGsVSCfunc = 0;
			sceGsVSCid = 0;
		}
		SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
		break;
	case 1:
		GS_CSR = 0x100;		/* FLUSH */
		break;
	}
}
