/* newlib libc/stdlib/mallocr.c compiled with -DDEFINE_CALLOC: _calloc_r */
#include "newlib_mallocr.h"

/*

  calloc calls malloc, then zeroes out the allocated chunk.

*/

Void_t* cALLOc(RARG size_t n, size_t elem_size)
{
  mchunkptr p;
  INTERNAL_SIZE_T csz;

  INTERNAL_SIZE_T sz = n * elem_size;

  Void_t* mem;

  mem = mALLOc (RCALL sz);

  if (mem == 0)
    return 0;
  else
  {
    p = mem2chunk(mem);

    csz = chunksize(p);

    MALLOC_ZERO(mem, csz - SIZE_SZ);
    return mem;
  }
}
