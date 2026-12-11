/* newlib libc/stdio/findfp.c */
#include "newlib.h"

#define NDYNAMIC 4

static void
std (fp, flags, file, ptr)
     FILE *fp;
     int flags;
     int file;
     struct _reent *ptr;
{
  fp->_p = 0;
  fp->_r = 0;
  fp->_w = 0;
  fp->_flags = flags;
  fp->_file = file;
  fp->_bf._base = 0;
  fp->_lbfsize = 0;
  fp->_cookie = fp;
  fp->_read = __sread;
  fp->_write = __swrite;
  fp->_seek = __sseek;
  fp->_close = __sclose;
  fp->_data = ptr;
}

struct _glue *
__sfmoreglue (d, n)
     struct _reent *d;
     register int n;
{
  struct _glue *g;
  FILE *p;

  g = (struct _glue *) _malloc_r (d, sizeof (*g) + n * sizeof (FILE));
  if (g == NULL)
    return NULL;
  p = (FILE *) (g + 1);
  g->_next = NULL;
  g->_niobs = n;
  g->_iobs = p;
  memset (p, 0, n * sizeof (FILE));
  return g;
}

FILE *
__sfp (d)
     struct _reent *d;
{
  FILE *fp;
  int n;
  struct _glue *g;

  if (!d->__sdidinit)
    __sinit (d);
  for (g = &d->__sglue;; g = g->_next)
    {
      for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++)
	if (fp->_flags == 0)
	  goto found;
      if (g->_next == NULL &&
	  (g->_next = __sfmoreglue (d, NDYNAMIC)) == NULL)
	break;
    }
  d->_errno = ENOMEM;
  return NULL;

found:
  fp->_flags = 1;
  fp->_p = NULL;
  fp->_w = 0;
  fp->_r = 0;
  fp->_bf._base = NULL;
  fp->_bf._size = 0;
  fp->_lbfsize = 0;
  fp->_file = -1;
  fp->_ub._base = NULL;
  fp->_ub._size = 0;
  fp->_lb._base = NULL;
  fp->_lb._size = 0;
  fp->_data = d;
  return fp;
}

void
_cleanup_r (ptr)
     struct _reent *ptr;
{
  (void) _fwalk (ptr, fflush);
}

void
_cleanup ()
{
  _cleanup_r (_REENT);
}

void
__sinit (s)
     struct _reent *s;
{
  s->__cleanup = _cleanup_r;
  s->__sdidinit = 1;

  std (&s->__sf[0], __SRD, 0, s);
  std (&s->__sf[1], __SWR | __SLBF, 1, s);
  std (&s->__sf[2], __SWR | __SNBF, 2, s);

  s->__sglue._next = NULL;
  s->__sglue._niobs = 3;
  s->__sglue._iobs = &s->__sf[0];
}
