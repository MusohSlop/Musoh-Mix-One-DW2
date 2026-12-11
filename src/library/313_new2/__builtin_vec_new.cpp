// Boilerplate support routines for -*- C++ -*- dynamic memory management (gcc/cp/new2.cc).
#define CP_RT_NEW
#include "cp_runtime.h"

extern "C" void free (void *);

#define WEAK(x) \
  x __attribute__ ((weak)); \
  x

// L_op_vnew
WEAK(void * operator new[] (size_t sz) throw (bad_alloc))
{
  return ::operator new(sz);
}
