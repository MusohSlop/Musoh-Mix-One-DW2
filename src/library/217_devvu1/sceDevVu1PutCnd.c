#include "217_devvu1.h"

int sceDevVu1PutCnd(sceDevVu1Cnd *cnd)
{
	u_long128 data;
	u_int i;

	if (sceVuCheckBusy())
		return 0;
	for (i = 0; i < 32; i++) {
		data = cnd->vf[i];
		sceVu0MemWriteQ(0x400 + i, &data);
	}
	data = (u_long128){0};
	*(u_long *)&data = cnd->status;
	sceVu0MemWriteQ(0x430, &data);
	*(u_long *)&data = cnd->mac;
	sceVu0MemWriteQ(0x431, &data);
	*(u_long *)&data = cnd->clipping;
	sceVu0MemWriteQ(0x432, &data);
	*(u_long *)&data = cnd->r;
	sceVu0MemWriteQ(0x434, &data);
	*(u_long *)&data = cnd->i;
	sceVu0MemWriteQ(0x435, &data);
	*(u_long *)&data = cnd->q;
	sceVu0MemWriteQ(0x436, &data);
	*(u_long *)&data = cnd->p;
	sceVu0MemWriteQ(0x437, &data);
	for (i = 0; i < 16; i++) {
		*(u_long *)&data = cnd->vi[i];
		sceVu0MemWriteQ(0x420 + i, &data);
	}
	return 1;
}
