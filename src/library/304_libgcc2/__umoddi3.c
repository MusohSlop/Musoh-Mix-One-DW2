/* libgcc2.c, L_umoddi3
 * nonmatching: only blocker is umul_ppmm (longlong.h asm "multu %2,%3", "=l"/"=h"); with that
 * asm in a scratch copy the function is byte-identical. Needs an ee_macros.h macro. */
#define LIBGCC2_UDIVMODDI4
#include "libgcc2.h"

UDWtype
__umoddi3 (UDWtype u, UDWtype v)
{
  UDWtype w;

  (void) __udivmoddi4 (u, v, &w);

  return w;
}
