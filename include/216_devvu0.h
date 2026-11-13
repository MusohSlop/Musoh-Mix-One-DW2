/* devvu0.c (Sony EE SDK device library, VU0), TU 216_devvu0.c.
 * Build profile: --compiler-version 2.9-ee-990721 --small-data 8 --assembler-version 2.9-ee-991111a
 * (same as the other EE SDK libraries, see include/215_libdma.h).
 * Almost every function of this file reads or writes VU0 control registers with cfc2/ctc2
 * ($vi16..$vi31), which needs COP2 primitives that include/ee_macros.h does not provide yet
 * (macro request in the lib-L1 report); only the C-only function is reconstructed here. */
#ifndef DEVVU0_216_H
#define DEVVU0_216_H

typedef unsigned int u_int;
typedef unsigned short u_short;

int sceDevVu0Sync(void);
void sceDevVu0Exec(u_short addr);
u_short sceDevVu0GetTpc(void);
int sceDevVu0Continue(void);

#endif
