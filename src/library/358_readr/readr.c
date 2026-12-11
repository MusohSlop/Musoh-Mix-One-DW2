/* newlib libc/reent/readr.c (PS2 port: calls read) */
#include "newlib.h"

extern int errno;
long read (int, void *, size_t);

long
_read_r (ptr, fd, buf, cnt)
     struct _reent *ptr;
     int fd; _PTR buf; size_t cnt;
{
  long ret;

  errno = 0;
  if ((ret = (long) read (fd, buf, cnt)) == -1 && errno != 0)
    ptr->_errno = errno;
  return ret;
}
