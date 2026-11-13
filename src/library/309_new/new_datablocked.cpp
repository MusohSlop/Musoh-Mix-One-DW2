// new.cc: what__C9bad_alloc and __tf9bad_alloc reach .rodata that also holds the bad_alloc
// vtable (pointers to this object's code) and __ti9bad_alloc is COMMON; tools/data_verify.py
// rejects both. Kept as nonmatching (checker blocker).
#include "new.cpp"
