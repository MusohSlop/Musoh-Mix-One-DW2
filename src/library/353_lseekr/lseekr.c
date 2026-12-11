/* newlib libc/reent/lseekr.c (PS2 port: calls lseek) */
#include "newlib.h"

extern int errno;
off_t lseek (int, off_t, int);

off_t
_lseek_r (ptr, fd, pos, whence)
     struct _reent *ptr;
     int fd; off_t pos; int whence;
{
  off_t ret;

  errno = 0;
  if ((ret = (off_t) lseek (fd, pos, whence)) == -1 && errno != 0)
    ptr->_errno = errno;
  return ret;
}
