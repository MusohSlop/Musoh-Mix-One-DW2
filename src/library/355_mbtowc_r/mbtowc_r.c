/* newlib libc/stdlib/mbtowc_r.c */
#include "newlib.h"

int
_mbtowc_r (r, pwc, s, n, state)
     struct _reent *r;
     wchar_t *pwc;
     const char *s;
     size_t n;
     int *state;
{
  wchar_t dummy;
  unsigned char *t = (unsigned char *) s;

  if (pwc == NULL)
    pwc = &dummy;

  if (s != NULL && n == 0)
    return -1;

  if (s == NULL)
    return 0;

  *pwc = (wchar_t) *t;
  return (*t != '\0');
}
