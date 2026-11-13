#include "194_graphdev.h"

void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
	long ofy = (long)centery - ((draw->scissor1.SCAY1 + 1) >> 1);
	long ofx = (long)centerx - ((draw->scissor1.SCAX1 + 1) >> 1);
	u_long y = ofy << 4;
	u_long x = ofx << 4;

	if (halfoff)
		y = (y + 8) << 32;
	else
		y <<= 32;
	draw->xyoffset1 = x | y;
}
