// Implementation file for the -*- C++ -*- dynamic memory management header (gcc/cp/new.cc).
// The original says #pragma implementation "new"; see include/cp_runtime.h.
// All six new.cc functions are claimed (EH-frame/vtable code targets resolve via checker extension 2).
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
