#include "194_graphdev.h"

extern int printf(const char *, ...);

#define D2_CHCR (*(volatile u_int *)0x1000a000)
#define D2_MADR (*(volatile u_int *)0x1000a010)
#define D2_QWC  (*(volatile u_int *)0x1000a020)

int sceGsPutDrawEnv(sceGifTag *giftag)
{
	u_int i = 0;

	while (D2_CHCR & 0x100) {
		if (i++ > 0x1000000) {
			printf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
			return -1;
		}
	}
	D2_QWC = (int)(giftag->tag[0] & 0x7fff) + 1;
	if (((u_int)giftag & 0x70000000) == 0x70000000)
		D2_MADR = ((u_int)giftag & 0x0fffffff) | 0x80000000;
	else
		D2_MADR = (u_int)giftag & 0x0fffffff;
	D2_CHCR = 0x101;
	return 0;
}
