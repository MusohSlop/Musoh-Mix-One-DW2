/* newlib libc/stdlib/malign.c */
#include "newlib.h"

_PTR _memalign_r (struct _reent *, size_t, size_t);

_PTR
memalign (align, nbytes)
     size_t align;
     size_t nbytes;
{
  return _memalign_r (_REENT, align, nbytes);
}
