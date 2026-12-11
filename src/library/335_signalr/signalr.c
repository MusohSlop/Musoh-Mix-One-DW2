/* newlib libc/reent/signalr.c (PS2 port: calls kill/getpid) */
#include "newlib.h"

extern int errno;
int kill (int, int);
int getpid (void);

int
_kill_r (ptr, pid, sig)
     struct _reent *ptr;
     int pid;
     int sig;
{
  int ret;

  errno = 0;
  if ((ret = kill (pid, sig)) == -1 && errno != 0)
    ptr->_errno = errno;
  return ret;
}

int
_getpid_r (ptr)
     struct _reent *ptr;
{
  int ret;
  ret = getpid ();
  return ret;
}
