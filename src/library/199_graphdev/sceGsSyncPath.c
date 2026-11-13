#include "194_graphdev.h"
#include "ee_macros.h"

extern int printf(const char *, ...);

#define D1_CHCR   ((volatile u_int *)0x10009000)
#define D1_MADR   ((volatile u_int *)0x10009010)
#define D1_QWC    ((volatile u_int *)0x10009020)
#define D1_TADR   ((volatile u_int *)0x10009030)
#define D2_CHCR   ((volatile u_int *)0x1000a000)
#define D2_MADR   ((volatile u_int *)0x1000a010)
#define D2_QWC    ((volatile u_int *)0x1000a020)
#define D2_TADR   ((volatile u_int *)0x1000a030)
#define VIF1_STAT ((volatile u_int *)0x10003c00)
#define GIF_STAT  ((volatile u_int *)0x10003020)

/* Profile note: assembler 2.10-ee-001003-1 (volatile loads in jal/b delay slots). The register
   dump is a plain statement list expanded at every error exit and cross-jumped into one tail by
   GCC (string order in .rodata: Ch.1 message, dump formats, other messages); a do/while(0)
   wrapper leaves loop notes that 8-align the error labels. */
#define SYNC_PATH_MAX 0x1000000

#define DUMP_PATH_REGS() \
	printf("\t<D1_CHCR=%08x:", *D1_CHCR); \
	printf("D1_TADR=%08x:", *D1_TADR); \
	printf("D1_MADR=%08x:", *D1_MADR); \
	printf("D1_QWC=%08x>\r\n", *D1_QWC); \
	printf("\t<D2_CHCR=%08x:", *D2_CHCR); \
	printf("D2_TADR=%08x:", *D2_TADR); \
	printf("D2_MADR=%08x:", *D2_MADR); \
	printf("D2_QWC=%08x>\r\n", *D2_QWC); \
	printf("\t<VIF1_STAT=%08x:", *VIF1_STAT); \
	printf("GIF_STAT=%08x>\r\n", *GIF_STAT);

int sceGsSyncPath(int mode, u_short timeout)
{
	u_int cnt = 0;
	u_int vu1stat;
	int ret;

	if (mode == 0) {
		while (*D1_CHCR & 0x100) {
			if (cnt++ > SYNC_PATH_MAX)
				goto err1;
		}
		while (*D2_CHCR & 0x100) {
			if (cnt++ > SYNC_PATH_MAX)
				goto err2;
		}
		while (*VIF1_STAT & 0x1f000003) {
			if (cnt++ > SYNC_PATH_MAX)
				goto err3;
		}
		EE_CFC2_VI_POLL(vu1stat, 29);
		while (vu1stat & 0x100) {
			if (cnt++ > SYNC_PATH_MAX)
				goto err4;
			EE_CFC2_VI_POLL(vu1stat, 29);
		}
		while (*GIF_STAT & 0xc00) {
			if (cnt++ > SYNC_PATH_MAX)
				goto err5;
		}
		return 0;
err1:
	printf("sceGsSyncPath: DMA Ch.1 does not terminate\r\n");
		DUMP_PATH_REGS();
		return -1;
err2:
	printf("sceGsSyncPath: DMA Ch.2 does not terminate\r\n");
		DUMP_PATH_REGS();
		return -1;
err3:
	printf("sceGsSyncPath: VIF1 does not terminate\r\n");
		DUMP_PATH_REGS();
		return -1;
err4:
	printf("sceGsSyncPath: VU1 does not terminate\r\n");
		DUMP_PATH_REGS();
		return -1;
err5:
	printf("sceGsSyncPath: GIF does not terminate\r\n");
		DUMP_PATH_REGS();
		return -1;
	}
	ret = 0;
	if (*D1_CHCR & 0x100)
		ret |= 1;
	if (*D2_CHCR & 0x100)
		ret |= 2;
	if (*VIF1_STAT & 0x1f000003)
		ret |= 4;
	EE_CFC2_VI_POLL(vu1stat, 29);
	if (vu1stat & 0x100)
		ret |= 8;
	if (*GIF_STAT & 0xc00)
		ret |= 0x10;
	return ret;
}
