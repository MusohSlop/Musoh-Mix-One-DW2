// Implementation file for the -*- C++ -*- dynamic memory management header (gcc/cp/new.cc).
// The original says #pragma implementation "new"; see include/cp_runtime.h.
// Claimed here: __vn__FUiPv, __nw__FUiPv, _$_9bad_alloc. set_new_handler, what__C9bad_alloc
// and __tf9bad_alloc compile identically but reach .data/.rodata holding EH frames / the
// vtable (pointers into this object's code), which tools/data_verify.py rejects.
#define CP_RT_NEW
#define CP_RT_IMPL_NEW
#include "cp_runtime.h"

const nothrow_t nothrow = { };

new_handler __new_handler;

new_handler
set_new_handler (new_handler handler)
{
  new_handler prev_handler = __new_handler;
  __new_handler = handler;
  return prev_handler;
}
