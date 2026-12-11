/* frame.c: extract_cie_info as an isolated unit.
 * In the full frame.c object, .rodata holds the "" and "eh" strings this function uses and,
 * after them, the switch table of execute_cfa_insn (pointers into that function), which
 * tools/data_verify.py cannot place when checking extract_cie_info. Same source, same flags;
 * only the functions after get_cie are left out (FRAME_CIE_ONLY). */
#define FRAME_CIE_ONLY
#include "frame.c"
