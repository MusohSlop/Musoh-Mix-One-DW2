#include "217_devvu1.h"

int sceDevVu1GetCnd(sceDevVu1Cnd *cnd)
{
	u_long128 data, mac, clip, r, ri, q, p, vi;
	u_int i;

	if (sceVuCheckBusy())
		return 0;
	for (i = 0; i < 32; i++) {
		sceVu0MemReadQ(&data, 0x400 + i);
		cnd->vf[i] = data;
	}
	sceVu0MemReadQ(&data, 0x430);
	cnd->status = *(u_int *)&data;
	sceVu0MemReadQ(&mac, 0x431);
	cnd->mac = *(u_int *)&mac;
	sceVu0MemReadQ(&clip, 0x432);
	cnd->clipping = *(u_int *)&clip;
	sceVu0MemReadQ(&r, 0x434);
	cnd->r = *(u_int *)&r;
	sceVu0MemReadQ(&ri, 0x435);
	cnd->i = *(u_int *)&ri;
	sceVu0MemReadQ(&q, 0x436);
	cnd->q = *(u_int *)&q;
	sceVu0MemReadQ(&p, 0x437);
	cnd->p = *(u_int *)&p;
	for (i = 0; i < 16; i++) {
		sceVu0MemReadQ(&vi, 0x420 + i);
		cnd->vi[i] = *(u_short *)&vi;
	}
	return 1;
}
