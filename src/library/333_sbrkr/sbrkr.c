/* newlib libc/reent/sbrkr.c (PS2 port: calls sbrk) */
#include "newlib.h"

extern int errno;
void *sbrk (size_t);

void *
_sbrk_r (ptr, incr)
     struct _reent *ptr;
     size_t incr;
{
  char *ret;

  errno = 0;
  if ((ret = (char *) (sbrk (incr))) == (void *) -1 && errno != 0)
    ptr->_errno = errno;
  return ret;
}
