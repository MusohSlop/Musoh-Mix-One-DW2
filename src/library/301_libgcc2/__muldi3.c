/* libgcc2.c, L_muldi3
 * umul_ppmm is longlong.h's MIPS asm (EE_UMUL_PPMM, include/ee_macros.h). */
#include "ee_macros.h"
#define umul_ppmm EE_UMUL_PPMM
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
