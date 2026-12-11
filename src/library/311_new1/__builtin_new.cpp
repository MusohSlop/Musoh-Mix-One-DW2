// Support routines for the -*- C++ -*- dynamic memory management (gcc/cp/new1.cc, L_op_new).
// g++ 2.9 assembles the global operator new (size_t) as __builtin_new.
#define CP_RT_NEW
#include "cp_runtime.h"

extern "C" void *malloc (size_t);
extern new_handler __new_handler;

#define WEAK(x) \
  x __attribute__ ((weak)); \
  x

WEAK (void * operator new (size_t sz) throw (bad_alloc))
{
  void *p;

  /* malloc (0) is unpredictable; avoid it.  */
  if (sz == 0)
    sz = 1;
  p = (void *) malloc (sz);
  while (p == 0)
    {
      new_handler handler = __new_handler;
      if (! handler)
	throw bad_alloc ();
      handler ();
      p = (void *) malloc (sz);
    }

  return p;
}
