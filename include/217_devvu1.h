/* devvu1.c (Sony EE SDK device library, VU1), TU 217_devvu1.c.
 * Library build profile: --compiler-version 2.9-ee-990721 --small-data 8, assembler 2.9-ee-991111a
 * or 2.10-ee-001003-1 per unit (see include/215_libdma.h).
 * Functions that read/write VU control registers directly (cfc2/ctc2, qmfc2/qmtc2, vlqi/vsqi)
 * need COP2 primitives that include/ee_macros.h does not provide yet (macro request in the lib-L1
 * report); only the C-only functions of this file are reconstructed here. */
#ifndef DEVVU1_217_H
#define DEVVU1_217_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned char u_char;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
	u_long128 vf[32];
	u_int status;
	u_int mac;
	u_int clipping;
	u_int r;
	u_int i;
	u_int q;
	u_int p;
	u_short vi[16];
} sceDevVu1Cnd;

int sceVuCheckBusy(void);
void sceVu0MemWriteQ(u_short addr, u_long128 *data);
/* declared here as the callers in devvu1.c see it (result buffer first, as with a struct return) */
void sceVu0MemReadQ(u_long128 *data, u_short addr);
void sceDevVu1Reset(void);
int sceDevVu1Pause(void);
int sceDevVu1Continue(void);
int sceDevVu1Sync(void);
void sceDevVu1Exec(u_short addr);
u_short sceDevVu1GetTpc(void);
int sceDevVu1GetCnd(sceDevVu1Cnd *cnd);
int sceDevVu1PutCnd(sceDevVu1Cnd *cnd);

#endif
