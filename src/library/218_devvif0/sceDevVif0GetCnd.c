#include "218_devvif0.h"

int sceDevVif0GetCnd(sceDevVif0Cnd *cnd)
{
	u_int cycle = VIF0_CYCLE;
	int s = sceDevVif0Sync();

	if (s != 0 && s != 1)
		return 0;
	cnd->row[0] = VIF0_R0;
	cnd->row[1] = VIF0_R1;
	cnd->row[2] = VIF0_R2;
	cnd->row[3] = VIF0_R3;
	cnd->col[0] = VIF0_C0;
	cnd->col[1] = VIF0_C1;
	cnd->col[2] = VIF0_C2;
	cnd->col[3] = VIF0_C3;
	cnd->mask = VIF0_MASK;
	cnd->code = VIF0_CODE;
	cnd->stat = VIF0_STAT;
	cnd->itop = VIF0_ITOP;
	cnd->itops = VIF0_ITOPS;
	cnd->mark = VIF0_MARK;
	cnd->num = VIF0_NUM;
	cnd->error = VIF0_ERR;
	cnd->cl = cycle;
	cnd->wl = cycle >> 8;
	cnd->cmod = VIF0_MODE;
	return 1;
}
