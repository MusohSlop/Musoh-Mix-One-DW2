/* Data of 344_vfprintf.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if DW2_REGION == DW2_REGION_FR

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   zeroes+0x18: pointer to static MKNJ_NamePkt of 072_mainknj.c (+0x16dfe)
 *   zeroes+0x210: pointer to static MKNJ_NamePkt of 072_mainknj.c (+0x16dfe)
 */
#elif DW2_REGION == DW2_REGION_DE

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   zeroes+0x18: pointer to static MKNJ_NamePkt of 072_mainknj.c (+0x169fe)
 *   zeroes+0x210: pointer to static MKNJ_NamePkt of 072_mainknj.c (+0x169fe)
 */
#elif DW2_REGION >= DW2_REGION_EU

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   zeroes+0x18: pointer to static MKNJ_NamePkt of 072_mainknj.c (+0x1a97e)
 *   zeroes+0x210: pointer to static MKNJ_NamePkt of 072_mainknj.c (+0x1a97e)
 */
#endif

extern u_char _dtoa_r[];
extern u_char _vfprintf_r[];

static const u_int blanks[4];
static const u_int zeroes[150];

/* .rodata 16 B, size from next symbol */
static const u_int blanks[4] = {
    0x20202020, 0x20202020, 0x20202020, 0x20202020
};
/* blanks.12 (.rodata, 16 B): function-local static, defined by its function source */
/* .rodata 600 B, size from next symbol */
static const u_int zeroes[150] = {
    0x30303030, 0x30303030, 0x30303030, 0x30303030,
    0x00666e49, 0x00000000, 0x004e614e, 0x00000000,
    0x33323130, 0x37363534, 0x62613938, 0x66656463,
    0x00000000, 0x00000000, 0x6c756e28, 0x0000296c,
    0x33323130, 0x37363534, 0x42413938, 0x46454443,
    0x00000000, 0x00000000, 0x20677562, 0x76206e69,
    0x69727066, 0x3a66746e, 0x64616220, 0x73616220,
    0x00000065, 0x00000000, 0x00000030, 0x00000000,
    0x0000002e, 0x00000000, 0x00000000, 0x00000000,
    (u_int)_vfprintf_r + 0x204, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x21c,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x22c, (u_int)_vfprintf_r + 0x254,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x244, (u_int)_vfprintf_r + 0x260, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x2e4, (u_int)_vfprintf_r + 0x2f4, (u_int)_vfprintf_r + 0x2f4, (u_int)_vfprintf_r + 0x2f4,
    (u_int)_vfprintf_r + 0x2f4, (u_int)_vfprintf_r + 0x2f4, (u_int)_vfprintf_r + 0x2f4, (u_int)_vfprintf_r + 0x2f4,
    (u_int)_vfprintf_r + 0x2f4, (u_int)_vfprintf_r + 0x2f4, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x3c0, (u_int)_vfprintf_r + 0x418, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x418,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x330, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x670,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x744, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x78c, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x398,
    (u_int)_vfprintf_r + 0x3cc, (u_int)_vfprintf_r + 0x418, (u_int)_vfprintf_r + 0x418, (u_int)_vfprintf_r + 0x418,
    (u_int)_vfprintf_r + 0x340, (u_int)_vfprintf_r + 0x3cc, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x350, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x61c, (u_int)_vfprintf_r + 0x67c,
    (u_int)_vfprintf_r + 0x6b8, (u_int)_vfprintf_r + 0x388, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x6e0,
    (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x750, (u_int)_vfprintf_r + 0x954, (u_int)_vfprintf_r + 0x954,
    (u_int)_vfprintf_r + 0x798, 0x00000000, 0x00000000, 0x00000000,
    0x69666e49, 0x7974696e, 0x00000000, 0x00000000,
    0x004e614e, 0x00000000, 0x00000030, 0x00000000,
    0x636f4361, 0x3fd287a7, 0x8b60c8b3, 0x3fc68a28,
    0x509f79fb, 0x3fd34413, 0x00000000, 0x00000000,
    (u_int)_dtoa_r + 0x3e4, (u_int)_dtoa_r + 0x3e4, (u_int)_dtoa_r + 0x400, (u_int)_dtoa_r + 0x424,
    (u_int)_dtoa_r + 0x404, (u_int)_dtoa_r + 0x428
};
/* zeroes.13 (.rodata, 16 B): function-local static, defined by its function source */
