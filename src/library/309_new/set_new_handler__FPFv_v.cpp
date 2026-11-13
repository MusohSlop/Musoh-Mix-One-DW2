// gcc/cp/new.cc: __new_handler and set_new_handler, as an isolated unit.
// nonmatching (score 5, code identical): the owned .data ends with the EH frame terminator
// where the original has the next FDE of new.cc. Blocker: checker (data_verify cannot place
// FDE pointers to other functions). With --flag=-fno-exceptions it checks MATCH, but the
// original was built with exceptions (bad_alloc dtor differs without them), so not claimed.
// tools/data_verify.py compares the whole .data section a function reaches; in the full
// new.cc that section also holds the EH frame entries of the other functions, so this unit
// keeps only the first objects (nothrow names the EH frame label _GLOBAL_$F$nothrow;
// __new_handler) and the first FDE (set_new_handler's).
struct nothrow_t {};
extern const nothrow_t nothrow;
const nothrow_t nothrow = { };

typedef void (*new_handler)();
new_handler set_new_handler (new_handler);

new_handler __new_handler;

new_handler
set_new_handler (new_handler handler)
{
  new_handler prev_handler = __new_handler;
  __new_handler = handler;
  return prev_handler;
}
