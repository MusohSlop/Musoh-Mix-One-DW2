#include "194_graphdev.h"

void sceGsPutDispEnv(sceGsDispEnv *disp)
{
	if (sceGsVersion == 1) {
		GS_REG(0x00) = disp->pmode;
		GS_REG(0x70) = disp->dispfb;
		GS_REG(0x80) = disp->display;
		GS_REG(0xc0) = disp->bgcolor;
	} else {
		GS_REG(0x00) = disp->pmode;
		GS_REG(0x20) = disp->smode2;
		GS_REG(0x90) = disp->dispfb;
		GS_REG(0xa0) = disp->display;
		GS_REG(0xe0) = disp->bgcolor;
	}
}
