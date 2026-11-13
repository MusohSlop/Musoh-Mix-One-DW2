/* libgcc2.c, L_udivdi3
 * nonmatching: only blocker is umul_ppmm (longlong.h asm "multu %2,%3", "=l"/"=h"); with that
 * asm in a scratch copy the function is byte-identical. Needs an ee_macros.h macro. */
#define LIBGCC2_UDIVMODDI4
#include "libgcc2.h"

UDWtype
__udivdi3 (UDWtype n, UDWtype d)
{
  return __udivmoddi4 (n, d, (UDWtype *) 0);
}
