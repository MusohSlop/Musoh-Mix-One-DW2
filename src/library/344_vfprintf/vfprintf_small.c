/* newlib libc/stdio/vfprintf.c: __sprint, __sbprintf, vfprintf (the rest of the file is pending) */
#include "newlib.h"

static int
__sprint (fp, uio)
     FILE *fp;
     register struct __suio *uio;
{
  register int err;

  if (uio->uio_resid == 0)
    {
      uio->uio_iovcnt = 0;
      return (0);
    }
  err = __sfvwrite (fp, uio);
  uio->uio_resid = 0;
  uio->uio_iovcnt = 0;
  return (err);
}

static int
__sbprintf (fp, fmt, ap)
     register FILE *fp;
     _CONST char *fmt;
     va_list ap;
{
  int ret;
  FILE fake;
  unsigned char buf[BUFSIZ];

  fake._data = fp->_data;
  fake._flags = fp->_flags & ~__SNBF;
  fake._file = fp->_file;
  fake._cookie = fp->_cookie;
  fake._write = fp->_write;

  fake._bf._base = fake._p = buf;
  fake._bf._size = fake._w = sizeof (buf);
  fake._lbfsize = 0;

  ret = vfprintf (&fake, fmt, ap);
  if (ret >= 0 && fflush (&fake))
    ret = EOF;
  if (fake._flags & __SERR)
    fp->_flags |= __SERR;
  return (ret);
}

int
vfprintf (fp, fmt0, ap)
     FILE *fp;
     _CONST char *fmt0;
     va_list ap;
{
  return _vfprintf_r (fp->_data, fp, fmt0, ap);
}
