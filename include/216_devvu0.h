/* devvu0.c (Sony EE SDK device library, VU0), TU 216_devvu0.c.
 * Build profile: --compiler-version 2.9-ee-990721 --small-data 8 --assembler-version 2.9-ee-991111a
 * (same as the other EE SDK libraries, see include/215_libdma.h).
 * Almost every function of this file reads or writes VU0 control registers with cfc2/ctc2
 * ($vi16..$vi31): EE_CFC2_VI / EE_CTC2_VI of include/ee_macros.h (macro pass 3). Still missing:
 * vcallmsr (sceDevVu0Exec) and sqc2/lqc2 of all 32 VF registers (sceDevVu0PutCnd). */
#ifndef DEVVU0_216_H
#define DEVVU0_216_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
	u_long128 vf[32];
	u_int status;
	u_int mac;
	u_int clipping;
	u_int r;
	u_int i;
	u_int q;
	u_short vi[16];
} sceDevVu0Cnd;

int sceDevVu0Sync(void);
void sceDevVu0Exec(u_short addr);
u_short sceDevVu0GetTpc(void);
int sceDevVu0Continue(void);
int sceDevVu0CheckBusy(void);

#endif
