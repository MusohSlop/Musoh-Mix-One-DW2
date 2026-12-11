/* newlib libm/common/s_matherr.c */
#include "newlib_math.h"

int
matherr (x)
     struct exception *x;
{
  int n = 0;
  if (x->arg1 != x->arg1)
    return 0;
  return n;
}
