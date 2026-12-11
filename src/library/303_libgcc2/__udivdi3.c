/* libgcc2.c, L_udivdi3
 * umul_ppmm is longlong.h's MIPS asm (EE_UMUL_PPMM, include/ee_macros.h). */
#include "ee_macros.h"
#define umul_ppmm EE_UMUL_PPMM
#define LIBGCC2_UDIVMODDI4
#include "libgcc2.h"

UDWtype
__udivdi3 (UDWtype n, UDWtype d)
{
  return __udivmoddi4 (n, d, (UDWtype *) 0);
}
