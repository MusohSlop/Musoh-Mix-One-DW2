/* newlib libc/stdlib/realloc.c */
#include "newlib.h"

_PTR
realloc (ap, nbytes)
     _PTR ap;
     size_t nbytes;
{
  return _realloc_r (_REENT, ap, nbytes);
}
