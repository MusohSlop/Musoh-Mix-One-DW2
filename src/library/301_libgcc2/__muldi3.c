/* libgcc2.c, L_muldi3
 * nonmatching (score 39): the original __umulsidi3 is longlong.h umul_ppmm, an asm
 * "multu %2,%3" with "=l"/"=h" outputs; the plain C widening multiply schedules differently.
 * With that asm (scratch test only) the function is byte-identical: needs an ee_macros.h macro. */
#include "libgcc2.h"

DWtype
__muldi3 (DWtype u, DWtype v)
{
  DWunion w;
  DWunion uu, vv;

  uu.ll = u,
  vv.ll = v;

  w.ll = __umulsidi3 (uu.s.low, vv.s.low);
  w.s.high += ((UWtype) uu.s.low * (UWtype) vv.s.high
	       + (UWtype) uu.s.high * (UWtype) vv.s.low);

  return w.ll;
}
