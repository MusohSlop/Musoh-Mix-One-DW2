#include "194_graphdev.h"

void sceGsSetHalfOffset2(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff)
{
	long ofy = (long)centery - ((draw->scissor2.SCAY1 + 1) >> 1);
	long ofx = (long)centerx - ((draw->scissor2.SCAX1 + 1) >> 1);
	u_long y = (u_long)ofy << 4;
	u_long x = (u_long)ofx << 4;

	/* FAKEMATCH: the empty loop is a scheduling barrier and the shifted test makes combine
	   rebuild the halfoff sll here instead of at the parameter copy, so y's dsll issues
	   before the halfoff sll as in the original. */
	do {} while (0);
	if (halfoff << 16)
		y = (y + 8) << 32;
	else
		y <<= 32;
	draw->xyoffset2 = x | y;
}
