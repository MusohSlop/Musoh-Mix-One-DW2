#include "194_graphdev.h"
#include "ee_macros.h"

#define VIF1_FBRST ((volatile u_int *)0x10003c10)
#define VIF1_ERR   ((volatile u_int *)0x10003c20)
#define VIF1_FIFO  ((volatile u_long128 *)0x10005000)
#define GIF_CTRL   ((volatile u_int *)0x10003000)

/* Profile note: assembler 2.10-ee-001003-1 (the final GIF_CTRL store sits in the jr delay slot). */
void sceGsResetPath(void)
{
	static u_int init_vif_regs[8] __attribute__((aligned(16))) = {
		0x01000404,	/* STCYCL 4,4 */
		0x20000000,	/* STMASK */
		0x00000000,
		0x05000000,	/* STMOD 0 */
		0x06000000,	/* MSKPATH3 0 */
		0x03000000,	/* BASE 0 */
		0x02000000,	/* OFFSET 0 */
		0x04000000,	/* ITOP 0 */
	};
	u_int fbrst = 0;

	*VIF1_FBRST = 1;	/* RST */
	*VIF1_ERR = 2;		/* ME0: mask DMAtag mismatch */
	EE_SYNC();
	EE_VU1_FBRST_RESET(fbrst);
	*VIF1_FIFO = ((u_long128 *)init_vif_regs)[0];
	*VIF1_FIFO = ((u_long128 *)init_vif_regs)[1];
	*GIF_CTRL = 1;		/* RST */
}
