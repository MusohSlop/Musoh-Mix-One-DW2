#include "215_libdma.h"

/* D_CTRL field encodings per channel id */
static u_char ststbl[10] = { 0, 0, 0, 3, 0, 1, 0, 0, 2, 0 };
static u_char stdtbl[10] = { 0, 1, 2, 0, 0, 0, 3, 0, 0, 0 };
static u_char mfdtbl[10] = { 0, 2, 3, 0, 0, 0, 0, 0, 0, 0 };
sceDmaEnv sceDmaCurrentEnv = { 0 };

int sceDmaPutEnv(sceDmaEnv *env)
{
	u_int ctrl = DGET_D_CTRL();
	u_int pcr = DGET_D_PCR();
	u_int sqwc = DGET_D_SQWC();
	u_int rbor = DGET_D_RBOR();
	u_int rbsr = DGET_D_RBSR();

	if (env->sts >= 10)
		return -1;
	if (env->std >= 10)
		return -2;
	if (env->mfd >= 10)
		return -3;
	if (env->rcyc >= 7)
		return -4;
	ctrl = (ctrl & ~0x30) | (ststbl[env->sts] << 4);
	ctrl = (ctrl & ~0xc0) | (stdtbl[env->std] << 6);
	ctrl = (ctrl & ~0x0c) | (mfdtbl[env->mfd] << 2);
	if (env->rcyc) {
		ctrl |= 2;
		ctrl = (ctrl & ~0x300) | ((env->rcyc - 1) << 8);
	} else {
		ctrl &= ~2;
	}
	pcr = (env->express << 16) | env->notify;
	sqwc = (env->tqwc << 16) | env->sqwc;
	rbor = (u_int)env->rbadr;
	rbsr = env->rbmsk;
	DPUT_D_CTRL(ctrl);
	DPUT_D_PCR(pcr);
	DPUT_D_SQWC(sqwc);
	DPUT_D_RBOR(rbor);
	DPUT_D_RBSR(rbsr);
	sceDmaCurrentEnv = *env;
	return 0;
}
