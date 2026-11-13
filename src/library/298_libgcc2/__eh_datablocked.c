/* libgcc2.c L_eh: the functions of __eh.c that read or write __terminate_func /
 * get_eh_context. Their code is byte-identical (diff.py: similarity 1.000, only the
 * invalid penalty), but tools/data_verify.py rejects the owned .data section because it also
 * holds this object's EH frame (FDE pointers to the other functions). Checker blocker, not a
 * source one; kept as nonmatching until data_verify can place those pointers. */
#include "__eh.c"
