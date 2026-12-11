/* newlib libc/stdio/printf.c */
#include "newlib.h"

int
_printf_r (struct _reent *ptr, _CONST char *fmt, ...)
{
  int ret;
  va_list ap;

  va_start (ap, fmt);
  ret = _vfprintf_r (ptr, ptr->_stdout, fmt, ap);
  va_end (ap);
  return ret;
}

int
printf (_CONST char *fmt, ...)
{
  int ret;
  va_list ap;

  va_start (ap, fmt);
  _REENT->_stdout->_data = _REENT;
  ret = vfprintf (_REENT->_stdout, fmt, ap);
  va_end (ap);
  return ret;
}
