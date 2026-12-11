/* newlib libc/stdlib/abort.c */
#include "newlib.h"

#define SIGABRT 6
int raise (int);
void _exit (int);

void
abort ()
{
  while (1)
    {
      raise (SIGABRT);
      _exit (1);
    }
}
