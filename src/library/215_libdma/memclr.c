#include "215_libdma.h"

static void memclr(void *p, int size)
{
	u_char *q = (u_char *)p;

	while (size--)
		*q++ = 0;
}
