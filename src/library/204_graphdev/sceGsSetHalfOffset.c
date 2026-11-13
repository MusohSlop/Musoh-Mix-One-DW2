#include "194_graphdev.h"

void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
	long ofx = (long)centerx - ((draw->scissor1.SCAX1 + 1) >> 1);
	long ofy = (long)centery - ((draw->scissor1.SCAY1 + 1) >> 1);

	if (halfoff)
		draw->xyoffset1 = (ofx << 4) | (((ofy << 4) + 8) << 32);
	else
		draw->xyoffset1 = (ofx << 4) | ((ofy << 4) << 32);
}
