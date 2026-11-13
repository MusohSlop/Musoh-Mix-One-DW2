// exception.cc: set_unexpected and unexpected read/write the static __unexpected_func in .data,
// which also holds this object's EH frame (FDE pointers to the other functions);
// tools/data_verify.py rejects it. Code byte-identical (diff.py similarity 1.000).
#include "exception.cpp"
