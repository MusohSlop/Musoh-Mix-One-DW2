#include "215_libdma.h"

/* channels whose registers sceDmaReset clears */
static int isclr[10] = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 };

static void memclr(void *p, int size);	/* defined in memclr.c (same original file) */

/* Assembler 2.10-ee-001003-1: the original has the D_STAT store in the delay slot of jal memclr. */
int sceDmaReset(int mode)
{
	sceDmaEnv env;
	int i;
	int old = DGET_D_CTRL() & 1;

	for (i = 0; i < 10; i++) {
		if (isclr[i]) {
			sceDmaChan *d = dch[i];
			*(u_int *)&d->chcr = 0;
			d->tadr = 0;
			d->madr = 0;
			d->as1 = 0;
			d->as0 = 0;
			d->sadr = 0;
		}
	}
	DPUT_D_STAT(0xff1f);
	DPUT_D_STAT(DGET_D_STAT() & 0xff1f0000);
	memclr(&env, sizeof(env));
	sceDmaPutEnv(&env);
	if (mode == 1)
		DPUT_D_CTRL(DGET_D_CTRL() | 1);
	return old;
}
