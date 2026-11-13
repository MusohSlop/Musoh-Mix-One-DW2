#include "219_devvif1.h"

int sceDevVif1GetCnd(sceDevVif1Cnd *cnd)
{
	u_int cycle = VIF1_CYCLE;
	int s = sceDevVif1Sync();

	if (s != 0 && s != 1)
		return 0;
	cnd->row[0] = VIF1_R0;
	cnd->row[1] = VIF1_R1;
	cnd->row[2] = VIF1_R2;
	cnd->row[3] = VIF1_R3;
	cnd->col[0] = VIF1_C0;
	cnd->col[1] = VIF1_C1;
	cnd->col[2] = VIF1_C2;
	cnd->col[3] = VIF1_C3;
	cnd->mask = VIF1_MASK;
	cnd->code = VIF1_CODE;
	cnd->stat = VIF1_STAT;
	cnd->itop = VIF1_ITOP;
	cnd->itops = VIF1_ITOPS;
	cnd->base = VIF1_BASE;
	cnd->offset = VIF1_OFST;
	cnd->top = VIF1_TOP;
	cnd->tops = VIF1_TOPS;
	cnd->mark = VIF1_MARK;
	cnd->num = VIF1_NUM;
	cnd->error = VIF1_ERR;
	cnd->cl = cycle;
	cnd->wl = cycle >> 8;
	cnd->cmod = VIF1_MODE;
	return 1;
}
