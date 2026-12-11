/* newlib libc/stdlib/malloc.c */
#include "newlib.h"

_PTR
malloc (nbytes)
     size_t nbytes;
{
  return _malloc_r (_REENT, nbytes);
}

void
free (aptr)
     _PTR aptr;
{
  _free_r (_REENT, aptr);
}
