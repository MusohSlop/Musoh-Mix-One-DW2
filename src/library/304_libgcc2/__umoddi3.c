/* libgcc2.c, L_umoddi3
 * umul_ppmm is longlong.h's MIPS asm (EE_UMUL_PPMM, include/ee_macros.h). */
#include "ee_macros.h"
#define umul_ppmm EE_UMUL_PPMM
#define LIBGCC2_UDIVMODDI4
#include "libgcc2.h"

UDWtype
__umoddi3 (UDWtype u, UDWtype v)
{
  UDWtype w;

  (void) __udivmoddi4 (u, v, &w);

  return w;
}
