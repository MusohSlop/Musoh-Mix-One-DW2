/* newlib libc/reent/fstatr.c (PS2 port: calls fstat) */
#include "newlib.h"


extern int errno;
int fstat (int, struct stat *);

int
_fstat_r (ptr, fd, pst)
     struct _reent *ptr;
     int fd; struct stat *pst;
{
  int ret;

  errno = 0;
  if ((ret = (int) fstat (fd, pst)) == -1 && errno != 0)
    ptr->_errno = errno;
  return ret;
}
