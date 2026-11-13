// tinfo.cc: ~type_info and type_info(const char *) store _vt$9type_info, defined in this
// object's .rodata next to pointers into its code, and __tf9type_info also uses the COMMON
// __ti9type_info; tools/data_verify.py rejects both. Code byte-identical for the dtor and ctor
// (diff.py similarity 1.000); __tf9type_info is unverified (unresolved relocations).
#include "tinfo.cpp"
