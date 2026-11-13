#include "247_libvu0.h"
#include "ee_macros.h"

typedef unsigned int u_int;
typedef unsigned int u_long128 __attribute__((mode(TI)));
#define VIF0_FBRST ((volatile u_int *)0x10003810)
#define VIF0_ERR   ((volatile u_int *)0x10003820)
#define VIF0_MARK  ((volatile u_int *)0x10003830)
#define VIF0_FIFO  ((volatile u_long128 *)0x10004000)

/* C with the SDK's VU0 reset asm (not whole-function asm: the VIF0 register stores and the
   init-table copy are compiler code). Profile note: assembler 2.10-ee-001003-1 (the last sq
   sits in the jr delay slot). */
void sceVpu0Reset(void)
{
	static u_int init_vif_regs[8] __attribute__((aligned(16))) = {
		0x01000404,	/* STCYCL 4,4 */
		0x20000000,	/* STMASK */
		0x00000000,
		0x05000000,	/* STMOD 0 */
		0x04000000,	/* ITOP 0 */
		0x00000000,
		0x00000000,
		0x00000000,
	};

	*VIF0_MARK = 0;
	*VIF0_ERR = 0;
	*VIF0_FBRST = 1;	/* RST */
	EE_VU0_FBRST_RESET();
	*VIF0_FIFO = ((u_long128 *)init_vif_regs)[0];
	*VIF0_FIFO = ((u_long128 *)init_vif_regs)[1];
}
