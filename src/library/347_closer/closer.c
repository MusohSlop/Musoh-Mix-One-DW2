/* newlib libc/reent/closer.c (PS2 port: calls close) */
#include "newlib.h"

extern int errno;
int close (int);

int
_close_r (ptr, fd)
     struct _reent *ptr;
     int fd;
{
  int ret;

  errno = 0;
  if ((ret = close (fd)) == -1 && errno != 0)
    ptr->_errno = errno;
  return ret;
}
