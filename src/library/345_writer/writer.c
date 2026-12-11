/* newlib libc/reent/writer.c (PS2 port: calls write) */
#include "newlib.h"

extern int errno;
long write (int, const void *, size_t);

long
_write_r (ptr, fd, buf, cnt)
     struct _reent *ptr;
     int fd; _CONST _PTR buf; size_t cnt;
{
  long ret;

  errno = 0;
  if ((ret = (long) write (fd, buf, cnt)) == -1 && errno != 0)
    ptr->_errno = errno;
  return ret;
}
