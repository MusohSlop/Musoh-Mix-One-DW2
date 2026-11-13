#include "216_devvu0.h"
#include "ee_macros.h"

int sceDevVu0PutCnd(sceDevVu0Cnd *cnd)
{
	u_int reg;
	u_long128 *vf = cnd->vf;

	if (sceDevVu0CheckBusy())
		return 0;
	EE_SQC2_VF0_VF31(vf);
	reg = cnd->status;
	EE_CTC2_VI(reg, 16);
	reg = cnd->mac;
	EE_CTC2_VI(reg, 17);
	reg = cnd->clipping;
	EE_CTC2_VI(reg, 18);
	reg = cnd->r;
	EE_CTC2_VI(reg, 20);
	reg = cnd->i;
	EE_CTC2_VI(reg, 21);
	reg = cnd->q;
	EE_CTC2_VI(reg, 22);
	reg = cnd->vi[0];
	EE_CTC2_VI(reg, 0);
	reg = cnd->vi[1];
	EE_CTC2_VI(reg, 1);
	reg = cnd->vi[2];
	EE_CTC2_VI(reg, 2);
	reg = cnd->vi[3];
	EE_CTC2_VI(reg, 3);
	reg = cnd->vi[4];
	EE_CTC2_VI(reg, 4);
	reg = cnd->vi[5];
	EE_CTC2_VI(reg, 5);
	reg = cnd->vi[6];
	EE_CTC2_VI(reg, 6);
	reg = cnd->vi[7];
	EE_CTC2_VI(reg, 7);
	reg = cnd->vi[8];
	EE_CTC2_VI(reg, 8);
	reg = cnd->vi[9];
	EE_CTC2_VI(reg, 9);
	reg = cnd->vi[10];
	EE_CTC2_VI(reg, 10);
	reg = cnd->vi[11];
	EE_CTC2_VI(reg, 11);
	reg = cnd->vi[12];
	EE_CTC2_VI(reg, 12);
	reg = cnd->vi[13];
	EE_CTC2_VI(reg, 13);
	reg = cnd->vi[14];
	EE_CTC2_VI(reg, 14);
	reg = cnd->vi[15];
	EE_CTC2_VI(reg, 15);
	return 1;
}
