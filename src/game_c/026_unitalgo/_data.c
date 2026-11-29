/* Data of 026_unitalgo.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

#if DW2_REGION == DW2_REGION_FR
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   battle_percentage+0x6c: pointer to static DMesPktFont of 076_demomess.c (+0xe40)
 */

extern u_char OptionScreenAdjustInput[];
extern u_char sym__10CBaseScene_m_clothArray[] __asm__("_10CBaseScene$m_clothArray");
#elif DW2_REGION == DW2_REGION_DE
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   battle_percentage+0x6c: pointer to static SMStgPkt of 074_stopmess.c (+0x440)
 */

extern u_char OptionScreenAdjustInput[];
extern u_char sym__10CBaseScene_m_clothArray[] __asm__("_10CBaseScene$m_clothArray");
#elif DW2_REGION >= DW2_REGION_EU
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   battle_percentage+0x6c: pointer to static _free_buffer of 370_sifrpc.c (+0x510)
 */

extern u_char OptionScreenAdjustLoop[];
extern u_char sym__10CBaseScene_m_clothArray[] __asm__("_10CBaseScene$m_clothArray");
#elif DW2_REGION >= DW2_REGION_US
extern u_char MakeFixOpeningInfo[];
extern u_char sym__10CBaseScene_m_stageArray[] __asm__("_10CBaseScene$m_stageArray");
#else
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   battle_percentage+0x0: pointer to static group_def_data of 016_comalgo.c (+0x1c23)
 *   battle_percentage+0x90: pointer to static group_def_data of 016_comalgo.c (+0x1f20)
 */

extern u_char OptionOpEdCommonPut[];
#endif

static u_int battle_percentage[45];
static u_int available_flag[8];
static u_int unit_attack_range[12];
static u_char tmp_key_x[8];
static u_char tmp_key_y[4];

/* .data 180 B */
static u_int battle_percentage[45] = {
    0x003c0523, 0x0f370000, 0x3707261e, 0x39000000,
    0x082a1a11, 0x00000032, 0x2e16133b, 0x00002d09,
    0x12153d0a, 0x00280a32, 0x173f1e00, 0x0714440e,
    0x373c0f05, 0x15450a23, 0x46190a00, 0x44062737,
    0x230f0011, 0x022b3750, 0x14000f41, 0x31325a28,
    0x000d3e01, 0x32642d19, 0x02080032, 0x0000005a,
    0x0c490516, 0x00005503, 0x43071a00, 0x00500410,
    0x09200000, 0x4b05143b, 0x28000000, 0x0618300c,
    0x00000046, 0x1c240e32, 0x00004107, 0x190f3c00,
    0x003c0820, 0x10400505, 0x37092414, 0x44050500,
    0x0a250f11, 0x05050530, 0x280c1246, 0x05052c0b,
    0x06144a05
};
/* .data 32 B */
static u_int available_flag[8] = {
    0x04660033, 0x0e7706cc, 0x0edd0eee, 0x0fff0ffe,
    0x04220011, 0x06330644, 0x06cc0666, 0x0fee0fdc
};
/* .data 48 B */
static u_int unit_attack_range[12] = {
    0x013600d2, 0x00eb00dc, 0x00fa00cd, 0x00c800b4,
    0x00b40104, 0x00f500bb, 0x00c80177, 0x17701770,
    0x00e800c1, 0x00e800c6, 0x011800f4, 0x010400e5
};
/* .sbss 8 B, size from next symbol */
static u_char tmp_key_x[8];
/* .sbss 4 B, size from next symbol */
static u_char tmp_key_y[4];
