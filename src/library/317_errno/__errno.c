/* newlib libc/errno/errno.c */
#include "newlib.h"

int *
__errno ()
{
  return &_REENT->_errno;
}
