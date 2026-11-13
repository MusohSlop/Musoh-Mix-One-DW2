/* libgcc2.c, L_moddi3
 * nonmatching: only blocker is umul_ppmm (longlong.h asm "multu %2,%3", "=l"/"=h"); with that
 * asm in a scratch copy the function is byte-identical. Needs an ee_macros.h macro. */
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
