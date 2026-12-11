/* newlib libc/stdlib/rand.c */
#include "newlib.h"

#define RAND_MAX 0x7fffffff

void
srand (seed)
     unsigned int seed;
{
  _REENT->_new._reent._rand_next = seed;
}

int
rand ()
{
  return ((_REENT->_new._reent._rand_next =
	   _REENT->_new._reent._rand_next * 1103515245 + 12345) & RAND_MAX);
}
