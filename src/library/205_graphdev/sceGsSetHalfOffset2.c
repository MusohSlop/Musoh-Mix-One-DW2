#include "194_graphdev.h"

void sceGsSetHalfOffset2(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff)
{
	long ofx = (long)centerx - ((draw->scissor2.SCAX1 + 1) >> 1);
	long ofy = (long)centery - ((draw->scissor2.SCAY1 + 1) >> 1);

	if (halfoff)
		draw->xyoffset2 = (ofx << 4) | (((ofy << 4) + 8) << 32);
	else
		draw->xyoffset2 = (ofx << 4) | ((ofy << 4) << 32);
}
