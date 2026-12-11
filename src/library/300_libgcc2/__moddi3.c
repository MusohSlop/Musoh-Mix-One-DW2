/* libgcc2.c, L_moddi3
 * umul_ppmm is longlong.h's MIPS asm (EE_UMUL_PPMM, include/ee_macros.h). */
#include "ee_macros.h"
#define umul_ppmm EE_UMUL_PPMM
#define LIBGCC2_UDIVMODDI4
#define LIBGCC2_NEGDI2
#include "libgcc2.h"

DWtype
__moddi3 (DWtype u, DWtype v)
{
  word_type c = 0;
  DWunion uu, vv;
  DWtype w;

  uu.ll = u;
  vv.ll = v;

  if (uu.s.high < 0)
    c = ~c,
    uu.ll = __negdi2 (uu.ll);
  if (vv.s.high < 0)
    vv.ll = __negdi2 (vv.ll);

  (void) __udivmoddi4 (uu.ll, vv.ll, &w);
  if (c)
    w = __negdi2 (w);

  return w;
}
