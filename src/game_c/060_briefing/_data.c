/* Data of 060_briefing.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
#if DW2_REGION == DW2_REGION_FR
 *   bf_jikan_xy+0x0: pointer to static group_buff of 017_minimap.c (+0x2ae0)
 *   bf_j_xy+0x40: pointer to static group_buff of 017_minimap.c (+0x2af8)
 *   bf_j_xy+0x50: pointer to static group_buff of 017_minimap.c (+0x2af8)
 *   bf_mj_xy+0x0: pointer to static kc of 044_kanji.c (+0x4e084)
 *   bf_mj_xy+0x70: pointer to static kc of 044_kanji.c (+0x4e0d8)
 *   bf_mj_xy+0x90: pointer to static kc of 044_kanji.c (+0xdfa8)
 *   bf_s_xy+0x38: pointer to static DMesPktFont of 076_demomess.c (+0xb7c)
#elif DW2_REGION == DW2_REGION_DE
 *   bf_jikan_xy+0x0: pointer to static group_buff of 017_minimap.c (+0x2ce0)
 *   bf_j_xy+0x40: pointer to static group_buff of 017_minimap.c (+0x2cf8)
 *   bf_j_xy+0x50: pointer to static group_buff of 017_minimap.c (+0x2cf8)
 *   bf_mj_xy+0x0: pointer to static kc of 044_kanji.c (+0x4e284)
 *   bf_mj_xy+0x70: pointer to static kc of 044_kanji.c (+0x4e2d8)
 *   bf_mj_xy+0x90: pointer to static kc of 044_kanji.c (+0xe1a8)
 *   bf_s_xy+0x38: pointer to static SMStgPkt of 074_stopmess.c (+0x17c)
#elif DW2_REGION >= DW2_REGION_EU
 *   bf_jikan_xy+0x0: pointer to static group_buff of 017_minimap.c (+0x4260)
 *   bf_j_xy+0x40: pointer to static group_buff of 017_minimap.c (+0x4278)
 *   bf_j_xy+0x50: pointer to static group_buff of 017_minimap.c (+0x4278)
 *   bf_mj_xy+0x0: pointer to static kc of 044_kanji.c (+0x4f804)
 *   bf_mj_xy+0x70: pointer to static kc of 044_kanji.c (+0x4f858)
 *   bf_mj_xy+0x90: pointer to static kc of 044_kanji.c (+0xf728)
 *   bf_s_xy+0x38: pointer to static _free_buffer of 370_sifrpc.c (+0x24c)
#elif DW2_REGION >= DW2_REGION_US
 *   bf_jikan_xy+0x0: pointer to static group_buff of 017_minimap.c (+0x7c60)
 *   bf_j_xy+0x40: pointer to static group_buff of 017_minimap.c (+0x7c78)
 *   bf_j_xy+0x50: pointer to static group_buff of 017_minimap.c (+0x7c78)
 *   bf_mj_xy+0x0: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x92e4)
 *   bf_mj_xy+0x70: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x9338)
 *   bf_mj_xy+0x90: pointer to static kc of 044_kanji.c (+0x13128)
#else
 *   bf_sp_data+0x0: pointer to static group_def_data of 016_comalgo.c (+0x1906)
 *   bf_sp_data+0x24: pointer to static group_def_data of 016_comalgo.c (+0x1962)
 *   bf_menu_VS_xy+0x0: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x8d38)
 *   bf_menu_VS_xy+0x24: pointer to static unit_buff of 017_minimap.c (+0x10060)
 *   bf_menu_VS_xy+0x30: pointer to static unit_buff of 017_minimap.c (+0x10100)
 *   bf_jikan_xy+0x0: pointer to static unit_buff of 017_minimap.c (+0x10060)
 *   bf_j_xy+0x30: pointer to static unit_buff of 017_minimap.c (+0x10078)
 *   bf_j_xy+0x3c: pointer to static unit_buff of 017_minimap.c (+0x10078)
 *   bf_mj_xy+0x6c: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x8cc8)
#endif
 */

#if DW2_REGION == DW2_REGION_FR
extern u_char KPutsSeatCaution[];
extern u_char MMcLoad2Game2[];
extern u_char SearchLine[];
extern u_char Write__7CWinDibPCc[];
#elif DW2_REGION == DW2_REGION_DE
extern u_char Init__6CKzPadii[];
extern u_char KPutsSeatCaution[];
extern u_char MMcLoad2Game2[];
extern u_char SearchLine[];
#elif DW2_REGION >= DW2_REGION_EU
extern u_char KPutsSeatCaution[];
extern u_char MMcLoad2Game2[];
extern u_char SearchLine[];
extern u_char Update__6CKzPad[];
#elif DW2_REGION >= DW2_REGION_US
extern u_char GetViewClipMatrix__7CCameraR7CMatrix[];
extern u_char KPutsSeatNoClear[];
extern u_char MMcLoad2Game2[];
extern u_char SearchLine[];
#else
extern u_char CalcPolyCamera[];
extern u_char KPutsTbfSpace[];
extern u_char OptionOpEdInitAnime[];
#endif
extern u_char _start[];
#if DW2_REGION >= DW2_REGION_EU
extern u_char check_hit[];
extern u_char data_revision_for_dmg[];
extern u_char init_main_reload[];
extern u_char sym__10CBaseScene_m_clothArray[] __asm__("_10CBaseScene$m_clothArray");
#elif DW2_REGION >= DW2_REGION_US
extern u_char check_contact_group[];
extern u_char check_hit[];
extern u_char init_main_reload[];
extern u_char sym__10CBaseScene_m_stageArray[] __asm__("_10CBaseScene$m_stageArray");
#else
extern u_char draw_sheet_light[];
extern u_char reg_frame[];
extern u_char result_refrection[];
extern u_char sceDevVif1Sync[];
#endif

extern u_int bf_obj_dir[8];
extern u_int g_csel_char_table[14];
static u_int bf_sp_data[63];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *bf_menu[];
#else
static u_int bf_menu[];
#endif
#if DW2_REGION >= DW2_REGION_US
static u_int bf_stageXY[4];
static u_int bf_menu_VS_xy[24];
#else
static u_int bf_stageXY[6];
static u_int bf_menu_VS_xy[18];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *bf_gaiyo[11];
#else
static u_int bf_gaiyo[11];
#endif
static u_int bf_gaiyo_xy[];
#if DW2_REGION >= DW2_REGION_US
static u_int bf_jikan_xy[4];
#else
static u_int bf_jikan_xy[3];
#endif
static u_int bf_sh_cam[32];
static u_int bf_shohai_xy[4];
#if DW2_REGION >= DW2_REGION_US
static u_int bf_j_xy[60];
#else
static u_int bf_j_xy[45];
#endif
static u_int bf_g_xy[10];
static u_int bf_seiryoku_color[7];
#if DW2_REGION >= DW2_REGION_US
static u_int bf_mj_xy[52];
#else
static u_int bf_mj_xy[39];
#endif
extern u_int bf_s_xy[81];
static u_int bf_light0[4];
static u_int bf_light1[4];
static u_int bf_light2[4];
static u_int bf_color0[4];
static u_int bf_color1[4];
static u_int bf_color2[4];
static u_int bf_ambient[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *const bf_guntai[16];
#else
extern const u_int bf_guntai[16];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *const bf_guntaiC[16];
#else
extern const u_int bf_guntaiC[16];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_menu0[6];
#else
static const u_int bf_menu0[6];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_menu1[6];
#else
static const u_int bf_menu1[6];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_explain[14];
#else
static const u_int bf_explain[14];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_stage[8];
#else
static const u_int bf_stage[8];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_menu_VS[3];
#else
static const u_int bf_menu_VS[3];
#endif
#if DW2_REGION >= DW2_REGION_EU
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo0[30];
#else
static const u_int bf_gaiyo0[30];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo1[38];
#else
static const u_int bf_gaiyo1[38];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo2[36];
#else
static const u_int bf_gaiyo2[36];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo3[31];
#else
static const u_int bf_gaiyo3[31];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo40[37];
#else
static const u_int bf_gaiyo40[37];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo41[36];
#else
static const u_int bf_gaiyo41[36];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo5[39];
#else
static const u_int bf_gaiyo5[39];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo60[31];
#else
static const u_int bf_gaiyo60[31];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo61[28];
#else
static const u_int bf_gaiyo61[28];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo70[36];
#else
static const u_int bf_gaiyo70[36];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo71[45];
#else
static const u_int bf_gaiyo71[45];
#endif
#elif DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo0[30];
#else
static const u_int bf_gaiyo0[30];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo1[38];
#else
static const u_int bf_gaiyo1[38];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo2[36];
#else
static const u_int bf_gaiyo2[36];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo3[30];
#else
static const u_int bf_gaiyo3[30];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo40[37];
#else
static const u_int bf_gaiyo40[37];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo41[36];
#else
static const u_int bf_gaiyo41[36];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo5[39];
#else
static const u_int bf_gaiyo5[39];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo60[31];
#else
static const u_int bf_gaiyo60[31];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo61[28];
#else
static const u_int bf_gaiyo61[28];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo70[36];
#else
static const u_int bf_gaiyo70[36];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo71[45];
#else
static const u_int bf_gaiyo71[45];
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo0[18];
#else
static const u_int bf_gaiyo0[18];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo1[25];
#else
static const u_int bf_gaiyo1[25];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo2[21];
#else
static const u_int bf_gaiyo2[21];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo3[19];
#else
static const u_int bf_gaiyo3[19];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo40[24];
#else
static const u_int bf_gaiyo40[24];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo41[23];
#else
static const u_int bf_gaiyo41[23];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo5[25];
#else
static const u_int bf_gaiyo5[25];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo60[25];
#else
static const u_int bf_gaiyo60[25];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo61[18];
#else
static const u_int bf_gaiyo61[18];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo70[23];
#else
static const u_int bf_gaiyo70[23];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo71[25];
#else
static const u_int bf_gaiyo71[25];
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_gaiyo_okuri[];
#else
static const u_int bf_gaiyo_okuri[];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_jikan_moji[4];
#else
static const u_int bf_jikan_moji[4];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_shohai[80];
#else
static const u_int bf_shohai[80];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_moji[4];
#else
static const u_int bf_moji[4];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const bf_bj_moji[9];
#else
static const u_int bf_bj_moji[9];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const mode_moji[];
#else
static const u_int mode_moji[];
#endif
#if DW2_REGION >= DW2_REGION_US
static u_int voice_wait[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *bf_guntai_sonken[1];
#else
extern u_int bf_guntai_sonken[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *bf_guntai_sonkenC[1];
#else
extern u_int bf_guntai_sonkenC[1];
#endif
extern u_int bf_team[2];
static u_int bf_data_max[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *now_loading_moji[1];
#else
static u_int now_loading_moji[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int brbuf[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_int brbuf[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *sonkenJr_str[1];
#else
static u_int sonkenJr_str[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *sonkenPp_str[1];
#else
static u_int sonkenPp_str[1];
#endif
#if DW2_REGION >= DW2_REGION_EU
static u_char sym_counter_351[4] __asm__("counter.351");
#elif DW2_REGION >= DW2_REGION_US
static u_char sym_counter_348[4] __asm__("counter.348");
#else
static u_char sym_counter_345[4] __asm__("counter.345");
#endif
static u_char selgifcnt[4];

/* .data 32 B */
u_int bf_obj_dir[8] = {
    0x00000000, 0x3f490fdb, 0x3fc90fdb, 0x4016cbe4,
    0x40490fdb, 0xc016cbe4, 0xbfc90fdb, 0xbf490fdb
};
/* .data 56 B */
u_int g_csel_char_table[14] = {
    0x02010200, 0x021a0213, 0x0003020e, 0x00050004,
    0x0015000b, 0x00170016, 0x01070106, 0x010f0108,
    0x010d0110, 0x01190118, 0x070c0609, 0x03120411,
    0x020a051b, 0x02020214
};
/* .data 252 B */
static u_int bf_sp_data[63] = {
#if DW2_REGION == DW2_REGION_DE
    0x003c01da, 0x005c01e4, 0x000801e8, 0x002001f8,
    0x01e40020, 0x0268003c, 0x01f0005c, 0x01f80008,
    0x00200020, 0x003c0268, 0x005c0272, 0x000801f0,
    0x00200200, 0x00100020, 0x0030005c, 0x00e0007c,
    0x010000c0, 0x002200e0, 0x005c01c8, 0x007c01e8,
    0x00e000e0, 0x01000100, 0x01400022, 0x0150005c,
    0x02f0006c, 0x030000c0, 0x002600d0, 0x005c0150,
    0x006c0160, 0x00c002f0, 0x00d00300, 0x01600026,
    0x0170005c, 0x02f0006c, 0x030000c0, 0x002600d0,
    0x005c0170, 0x006c0180, 0x00c002f0, 0x00d00300,
    0x01800026, 0x0190005c, 0x02f0006c, 0x030000c0,
    0x002600d0, 0x005c0190, 0x006c01a0, 0x00c002f0,
    0x00d00300, 0x01a00026, 0x01b0005c, 0x02f0006c,
    0x030000c0, 0x002600d0, 0x005c01b0, 0x006c01c0,
#elif DW2_REGION >= DW2_REGION_EU
    0x003c01da, 0x005c01e4, 0x000801e8, 0x002001f8,
    0x01e40020, 0x025c003c, 0x01f0005c, 0x01f80008,
    0x00200020, 0x003c025c, 0x005c0266, 0x000801f0,
    0x00200200, 0x00100020, 0x00300058, 0x00e00078,
    0x010000c0, 0x002200e0, 0x005801c8, 0x007801e8,
    0x00e000e0, 0x01000100, 0x01400022, 0x01500058,
    0x02f00068, 0x030000c0, 0x002600d0, 0x00580150,
    0x00680160, 0x00c002f0, 0x00d00300, 0x01600026,
    0x01700058, 0x02f00068, 0x030000c0, 0x002600d0,
    0x00580170, 0x00680180, 0x00c002f0, 0x00d00300,
    0x01800026, 0x01900058, 0x02f00068, 0x030000c0,
    0x002600d0, 0x00580190, 0x006801a0, 0x00c002f0,
    0x00d00300, 0x01a00026, 0x01b00058, 0x02f00068,
    0x030000c0, 0x002600d0, 0x005801b0, 0x006801c0,
#elif DW2_REGION >= DW2_REGION_US
    0x003c01da, 0x005c01ea, 0x000801e8, 0x002001f8,
    0x01ea0020, 0x025f003c, 0x01f0005c, 0x01f80008,
    0x00200020, 0x003c025f, 0x005c026f, 0x000801f0,
    0x00200200, 0x00100020, 0x00300058, 0x00e00078,
    0x010000c0, 0x002200e0, 0x005801c8, 0x007801e8,
    0x00e000e0, 0x01000100, 0x01400022, 0x01500058,
    0x02f00068, 0x030000c0, 0x002600d0, 0x00580150,
    0x00680160, 0x00c002f0, 0x00d00300, 0x01600026,
    0x01700058, 0x02f00068, 0x030000c0, 0x002600d0,
    0x00580170, 0x00680180, 0x00c002f0, 0x00d00300,
    0x01800026, 0x01900058, 0x02f00068, 0x030000c0,
    0x002600d0, 0x00580190, 0x006801a0, 0x00c002f0,
    0x00d00300, 0x01a00026, 0x01b00058, 0x02f00068,
    0x030000c0, 0x002600d0, 0x005801b0, 0x006801c0,
#else
    0x003c0206, 0x005c0216, 0x006801a0, 0x008001b0,
    0x02160020, 0x0262003c, 0x01a8005c, 0x01b00068,
    0x00200080, 0x003c0262, 0x005c0272, 0x006801a8,
    0x008001b8, 0x00100020, 0x00300058, 0x00e00078,
    0x010000c0, 0x002200e0, 0x00580168, 0x00780188,
    0x00e000e0, 0x01000100, 0x00e00022, 0x00f00058,
    0x02f00068, 0x030000c0, 0x002600d0, 0x005800f0,
    0x00680100, 0x00c002f0, 0x00d00300, 0x01000026,
    0x01100058, 0x02f00068, 0x030000c0, 0x002600d0,
    0x00580110, 0x00680120, 0x00c002f0, 0x00d00300,
    0x01200026, 0x01300058, 0x02f00068, 0x030000c0,
    0x002600d0, 0x00580130, 0x00680140, 0x00c002f0,
    0x00d00300, 0x01400026, 0x01500058, 0x02f00068,
    0x030000c0, 0x002600d0, 0x00580150, 0x00680160,
#endif
    0x00c002f0, 0x00d00300, 0x02140026, 0x022c0060,
#if DW2_REGION >= DW2_REGION_US
    0x00c80078, 0x00e000b8, 0x002900d0
#else
    0x00c80078, 0x00e000a0, 0x002800b8
#endif
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 8 B */
static void *bf_menu[] = {
    bf_menu0, bf_menu1
};
#else
/* .data 8 B */
static u_int bf_menu[] = {
    (u_int)bf_menu0, (u_int)bf_menu1
};
#endif
#if DW2_REGION >= DW2_REGION_FR
/* .data 16 B */
static u_int bf_stageXY[4] = {
    0x00240018, 0x001c01d0, 0x0006000f, 0x001c000c
#elif DW2_REGION >= DW2_REGION_US
/* .data 16 B */
static u_int bf_stageXY[4] = {
    0x00240018, 0x001c01d0, 0x0006000f, 0x001c0010
#else
/* .data 24 B */
static u_int bf_stageXY[6] = {
    0x00180018, 0x002000c0, 0x0006000f, 0x001a001b,
    0x002000c0, 0x00080008
#endif
};
#if DW2_REGION == DW2_REGION_FR
/* .data 96 B */
static u_int bf_menu_VS_xy[24] = {
    0x00a0006c, 0x00200090, 0x000f000f, 0x00200018,
    0x00780020, 0x001000a0, 0x0006000f, 0x001c0010,
    0x00e80020, 0x001000a0, 0x0006000f, 0x001c0010,
    0x005c0020, 0x001c0120, 0x0005000f, 0x001c0010,
    0x00cc0020, 0x001c0120, 0x0004000f, 0x001c0010,
    0x01200020, 0x00180280, 0x000f000f, 0x001c0010
#elif DW2_REGION == DW2_REGION_DE
/* .data 96 B */
static u_int bf_menu_VS_xy[24] = {
    0x00a00078, 0x00200078, 0x000f000f, 0x00200018,
    0x00780020, 0x001000a0, 0x0006000f, 0x001c0010,
    0x00e80020, 0x001000a0, 0x0006000f, 0x001c0010,
    0x005c0020, 0x001c0120, 0x0005000f, 0x001c0010,
    0x00cc0020, 0x001c0120, 0x0004000f, 0x001c0010,
    0x01200020, 0x00180280, 0x000f000f, 0x001c0010
#elif DW2_REGION >= DW2_REGION_US
/* .data 96 B */
static u_int bf_menu_VS_xy[24] = {
    0x00a00084, 0x00200060, 0x000f000f, 0x00200018,
    0x00780020, 0x001000a0, 0x0006000f, 0x001c0010,
    0x00e80020, 0x001000a0, 0x0006000f, 0x001c0010,
    0x005c0020, 0x001c0120, 0x0005000f, 0x001c0010,
    0x00cc0020, 0x001c0120, 0x0004000f, 0x001c0010,
    0x01200020, 0x00180280, 0x000f000f, 0x001c0010
#else
/* .data 72 B */
static u_int bf_menu_VS_xy[18] = {
    0x00440088, 0x00180030, 0x000f000f, 0x00640038,
    0x00100030, 0x0006000f, 0x006400d8, 0x00100030,
    0x0006000f, 0x00400020, 0x00200060, 0x0005000f,
    0x004000c0, 0x00200060, 0x0004000f, 0x00a00010,
    0x00180120, 0x000f000f
#endif
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 44 B */
static void *bf_gaiyo[11] = {
    bf_gaiyo0, bf_gaiyo1, bf_gaiyo2, bf_gaiyo3,
    bf_gaiyo40, bf_gaiyo41, bf_gaiyo5, bf_gaiyo60,
    bf_gaiyo61, bf_gaiyo70, bf_gaiyo71
};
#else
/* .data 44 B */
static u_int bf_gaiyo[11] = {
    (u_int)bf_gaiyo0, (u_int)bf_gaiyo1, (u_int)bf_gaiyo2, (u_int)bf_gaiyo3,
    (u_int)bf_gaiyo40, (u_int)bf_gaiyo41, (u_int)bf_gaiyo5, (u_int)bf_gaiyo60,
    (u_int)bf_gaiyo61, (u_int)bf_gaiyo70, (u_int)bf_gaiyo71
};
#endif
/* .data 8 B */
static u_int bf_gaiyo_xy[] = {
#if DW2_REGION >= DW2_REGION_US
    0x00600020, 0x002001e0
#else
    0x00600020, 0x001c0018
#endif
};
#if DW2_REGION >= DW2_REGION_US
/* .data 16 B */
static u_int bf_jikan_xy[4] = {
    0x00400020, 0x00180150, 0x000f000f, 0x0018000d
#else
/* .data 12 B */
static u_int bf_jikan_xy[3] = {
    0x00400020, 0x00180150, 0x000f000f
#endif
};
/* .data 128 B */
static u_int bf_sh_cam[32] = {
    0x44160000, 0x440e8000, 0x3db2b884, 0xc3110000,
    0x444d0000, 0x43820000, 0xbf1d7f73, 0x41f00000,
    0x44520000, 0x441d8000, 0xbf1371fc, 0x42a00000,
    0x44458000, 0x43af0000, 0xbf413e1d, 0x42be0000,
    0x44160000, 0x43520000, 0xbf20d951, 0x41a00000,
    0x44638000, 0x43d20000, 0xbf2c04da, 0x42820000,
    0x44480000, 0x43700000, 0x3eef09fa, 0x41200000,
    0x442c8000, 0x43660000, 0xbe0609dd, 0x41200000
};
/* .data 16 B */
static u_int bf_shohai_xy[4] = {
    0x01000020, 0x01200040, 0x01400020, 0x01600040
};
#if DW2_REGION == DW2_REGION_FR
/* .data 240 B */
static u_int bf_j_xy[60] = {
    0x0060003c, 0x00100024, 0x0001000f, 0x00100009,
    0x00580104, 0x0010002d, 0x000b000f, 0x00100009,
    0x00680104, 0x0010003f, 0x000e000f, 0x00100009,
    0x00840038, 0x00100051, 0x000a000f, 0x00100009,
    0x00400038, 0x001800ea, 0x0005000f, 0x0018000d,
    0x00400038, 0x001800ea, 0x0004000f, 0x0018000d,
    0x00600060, 0x001800a5, 0x000f000f, 0x0018000b,
    0x009c0034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00b80034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00d40034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00f00034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x010c0034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01280034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01440034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01600034, 0x001800c3, 0x000f000f, 0x0018000d
#elif DW2_REGION == DW2_REGION_DE
/* .data 240 B */
static u_int bf_j_xy[60] = {
    0x0058003c, 0x00100048, 0x0001000f, 0x00100009,
    0x005c00ec, 0x0010005a, 0x000b000f, 0x00100009,
    0x006c0104, 0x0010003f, 0x000e000f, 0x00100009,
    0x008c0038, 0x00100051, 0x000a000f, 0x00100009,
    0x00400038, 0x001800ea, 0x0005000f, 0x0018000d,
    0x00400038, 0x001800ea, 0x0004000f, 0x0018000d,
    0x00680040, 0x001800a5, 0x000f000f, 0x0018000b,
    0x009c0034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00b80034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00d40034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00f00034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x010c0034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01280034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01440034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01600034, 0x001800c3, 0x000f000f, 0x0018000d
#elif DW2_REGION >= DW2_REGION_US
/* .data 240 B */
static u_int bf_j_xy[60] = {
    0x0060003c, 0x00100036, 0x0001000f, 0x00100009,
    0x00580104, 0x00100036, 0x000b000f, 0x00100009,
    0x00680104, 0x00100036, 0x000e000f, 0x00100009,
    0x00840038, 0x00100048, 0x000a000f, 0x00100009,
    0x00400038, 0x001800ea, 0x0005000f, 0x0018000d,
    0x00400038, 0x001800ea, 0x0004000f, 0x0018000d,
    0x00600060, 0x001800a5, 0x000f000f, 0x0018000b,
    0x009c0034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00b80034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00d40034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00f00034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x010c0034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01280034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01440034, 0x001800c3, 0x000f000f, 0x0018000d,
    0x01600034, 0x001800c3, 0x000f000f, 0x0018000d
#else
/* .data 180 B */
static u_int bf_j_xy[45] = {
    0x0060003c, 0x00100030, 0x0001000f, 0x005800bc,
    0x00100020, 0x000b000f, 0x006800bc, 0x00100020,
    0x000e000f, 0x00840038, 0x00100040, 0x000a000f,
    0x00400038, 0x00180048, 0x0005000f, 0x00400038,
    0x00180048, 0x0004000f, 0x005c0070, 0x00180048,
    0x000f000f, 0x009c0034, 0x00180048, 0x000f000f,
    0x00b80034, 0x00180048, 0x000f000f, 0x00d40034,
    0x00180048, 0x000f000f, 0x00f00034, 0x00180048,
    0x000f000f, 0x010c0034, 0x00180048, 0x000f000f,
    0x01280034, 0x00180048, 0x000f000f, 0x01440034,
    0x00180048, 0x000f000f, 0x01600034, 0x00180048,
    0x000f000f
#endif
};
/* .data 40 B */
static u_int bf_g_xy[10] = {
#if DW2_REGION == DW2_REGION_DE
    0x00840030, 0x008601c8, 0x00700140, 0x0078022c,
    0x00c40018, 0x00c601a8, 0x00580034, 0x008001c4,
    0x00880030, 0x00a40100
#elif DW2_REGION >= DW2_REGION_US
    0x007c0030, 0x007e01c8, 0x006c0140, 0x0074022c,
    0x00c40018, 0x00c601a8, 0x00580034, 0x007801c4,
    0x00800030, 0x009c0100
#else
    0x007c0030, 0x007e0168, 0x006c00e0, 0x00740160,
    0x00c40018, 0x00c60148, 0x00580034, 0x00780164,
    0x00800030, 0x009c0080
#endif
};
/* .data 28 B */
static u_int bf_seiryoku_color[7] = {
    0x50500000, 0x50000050, 0x50005000, 0x50400040,
    0x50004040, 0x50004040
};
#if DW2_REGION == DW2_REGION_FR
/* .data 208 B */
static u_int bf_mj_xy[52] = {
    0x004800f4, 0x00140042, 0x000a000f, 0x0014000b,
    0x00640020, 0x00140037, 0x000b000f, 0x0014000b,
    0x00d40018, 0x0018004e, 0x000f000f, 0x0018000d,
    0x00f40020, 0x00140042, 0x000e000f, 0x0014000b,
    0x01100020, 0x00140037, 0x000b000f, 0x0014000b,
    0x012c0020, 0x00140042, 0x0002000f, 0x0014000b,
    0x00f4008c, 0x0018000d, 0x000e000f, 0x0018000d,
    0x00480148, 0x00140041, 0x000f000f, 0x0014000b,
    0x00f40076, 0x0018000f, 0x000f000f, 0x0018000d,
    0x00440018, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00640074, 0x001800ea, 0x000f000f, 0x0018000d,
    0x01100074, 0x001800f7, 0x000f000f, 0x0018000d,
    0x012c0074, 0x0018008f, 0x000f000f, 0x0018000d
#elif DW2_REGION == DW2_REGION_DE
/* .data 208 B */
static u_int bf_mj_xy[52] = {
    0x004800f4, 0x00140042, 0x000a000f, 0x0014000b,
    0x00640020, 0x0014002c, 0x000b000f, 0x0014000b,
    0x00d40018, 0x0018004e, 0x000f000f, 0x0018000d,
    0x00f40020, 0x00140042, 0x000e000f, 0x0014000b,
    0x01100020, 0x0014002c, 0x000b000f, 0x0014000b,
    0x012c0020, 0x00140042, 0x0002000f, 0x0014000b,
    0x00f4008c, 0x0018000d, 0x000e000f, 0x0018000d,
    0x00480148, 0x00140041, 0x000f000f, 0x0014000b,
    0x00f40076, 0x0018000f, 0x000f000f, 0x0018000d,
    0x00440018, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00640074, 0x001800ea, 0x000f000f, 0x0018000d,
    0x01100074, 0x001800f7, 0x000f000f, 0x0018000d,
    0x012c0074, 0x00180068, 0x000f000f, 0x0018000d
#elif DW2_REGION >= DW2_REGION_US
/* .data 208 B */
static u_int bf_mj_xy[52] = {
    0x004800f4, 0x00140042, 0x000a000f, 0x0014000b,
    0x00640020, 0x0014002c, 0x000b000f, 0x0014000b,
    0x00d40018, 0x0018004e, 0x000f000f, 0x0018000d,
    0x00f40020, 0x00140042, 0x000e000f, 0x0014000b,
    0x01100020, 0x0014002c, 0x000b000f, 0x0014000b,
    0x012c0020, 0x00140037, 0x0002000f, 0x0014000b,
    0x00f4008c, 0x0018000d, 0x000e000f, 0x0018000d,
    0x00480148, 0x00140041, 0x000f000f, 0x0014000b,
    0x00f40076, 0x0018000f, 0x000f000f, 0x0018000d,
    0x00440018, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00640074, 0x001800ea, 0x000f000f, 0x0018000d,
    0x01100074, 0x001800f7, 0x000f000f, 0x0018000d,
    0x012c0074, 0x00180068, 0x000f000f, 0x0018000d
#else
/* .data 156 B */
static u_int bf_mj_xy[39] = {
    0x00480074, 0x00140050, 0x000a000f, 0x00640020,
    0x00140028, 0x000b000f, 0x00d40018, 0x00180048,
    0x000f000f, 0x00f40020, 0x00140028, 0x000e000f,
    0x01100020, 0x00140028, 0x000b000f, 0x012c0020,
    0x00140028, 0x0002000f, 0x00f4008c, 0x00180018,
    0x000e000f, 0x004800e0, 0x00140064, 0x000f000f,
    0x00f40074, 0x00180018, 0x000f000f, 0x00440018,
    0x00180048, 0x000f000f, 0x00640074, 0x00180078,
    0x000f000f, 0x01100074, 0x00180078, 0x000f000f,
    0x012c0074, 0x00180030, 0x000f000f
#endif
};
/* .data 324 B */
u_int bf_s_xy[81] = {
#if DW2_REGION >= DW2_REGION_US
    0x00840020, 0x00900050, 0x00780140, 0x00880170,
    0x00200024, 0x00680094, 0x014000a0, 0x01880088,
    0x00240098, 0x00a40020, 0x00b00068, 0x00980140,
    0x00a80188, 0x00200024, 0x0050014c, 0x01400158,
    0x01700078, 0x00240088, 0x015c0020, 0x01680068,
    0x00880140, 0x00980188, 0x00200024, 0x0068016c,
    0x01400178, 0x01880098, 0x002400a8, 0x00840078,
    0x009000f6, 0x00a80185, 0x00b40186, 0x00780025,
    0x00f60094, 0x018600a0, 0x018700a8, 0x002500b4,
    0x00a40078, 0x00b000f6, 0x00a80187, 0x00b40188,
    0x00780025, 0x00f6014c, 0x01850158, 0x018600a8,
    0x002500b4, 0x015c0078, 0x016800f6, 0x00a80186,
    0x00b40187, 0x00780025, 0x00f6016c, 0x01870178,
    0x018800a8, 0x002500b4, 0x00840074, 0x009000f9,
    0x00a80100, 0x00b40185, 0x00740025, 0x00f90094,
    0x010000a0, 0x018500a8, 0x002500b4, 0x00a40074,
    0x00b000f9, 0x00a80100, 0x00b40185, 0x00740025,
    0x00f9014c, 0x01000158, 0x018500a8, 0x002500b4,
    0x015c0074, 0x016800f9, 0x00a80100, 0x00b40185,
    0x00740025, 0x00f9016c, 0x01000178, 0x018500a8,
    0x002500b4
#else
    0x00840020, 0x00900050, 0x007001b8, 0x007c01e8,
    0x00200024, 0x00680094, 0x01b800a0, 0x02000080,
    0x0024008c, 0x00a40020, 0x00b00068, 0x009001b8,
    0x009c0200, 0x00200024, 0x0050014c, 0x01b80158,
    0x01e80070, 0x0024007c, 0x015c0020, 0x01680068,
    0x008001b8, 0x008c0200, 0x00200024, 0x0068016c,
    0x01b80178, 0x02000090, 0x0024009c, 0x00840078,
    0x009000f6, 0x00a00185, 0x00ac0186, 0x00780025,
    0x00f60094, 0x018600a0, 0x018700a0, 0x002500ac,
    0x00a40078, 0x00b000f6, 0x00a00187, 0x00ac0188,
    0x00780025, 0x00f6014c, 0x01850158, 0x018600a0,
    0x002500ac, 0x015c0078, 0x016800f6, 0x00a00186,
    0x00ac0187, 0x00780025, 0x00f6016c, 0x01870178,
    0x018800a0, 0x002500ac, 0x00840074, 0x009000f9,
    0x00a00100, 0x00ac0185, 0x00740025, 0x00f90094,
    0x010000a0, 0x018500a0, 0x002500ac, 0x00a40074,
    0x00b000f9, 0x00a00100, 0x00ac0185, 0x00740025,
    0x00f9014c, 0x01000158, 0x018500a0, 0x002500ac,
    0x015c0074, 0x016800f9, 0x00a00100, 0x00ac0185,
    0x00740025, 0x00f9016c, 0x01000178, 0x018500a0,
    0x002500ac
#endif
};
/* .data 16 B */
static u_int bf_light0[4] = {
    0x3f800000, 0x3f800000, 0x3f800000
};
/* .data 16 B */
static u_int bf_light1[4] = {
    0xbf800000, 0xbdcccccd, 0x3f800000
};
/* .data 16 B */
static u_int bf_light2[4] = {
    0x3f800000, 0xbdcccccd, 0xbf800000
};
/* .data 16 B */
static u_int bf_color0[4] = {
    0x3f8ccccd, 0x3f8ccccd, 0x3f8ccccd, 0x3f8ccccd
};
/* .data 16 B */
static u_int bf_color1[4] = {
    0x3ecccccd, 0x3ecccccd, 0x3ecccccd, 0x3f800000
};
/* .data 16 B */
static u_int bf_color2[4] = {
    0x3ecccccd, 0x3ecccccd, 0x3ecccccd, 0x3f800000
};
/* .data 16 B */
static u_int bf_ambient[4] = {
    0x3dcccccd, 0x3dcccccd, 0x3dcccccd
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 64 B */
char *const bf_guntai[16] = {
#if DW2_REGION == DW2_REGION_FR
    "Forces imp\262riales", "Turbans Jaunes", "Forces alli\262es", "Troupes de Dong Zhuo",
    "Troupes de Cao Cao", "Troupes de Yuan Shao", "Troupes de Liu Bei", "Troupes de Cao Cao",
    "Troupes de Sun Quan", "Troupes de Cao Cao", "Troupes de Sun Quan", "Troupes de Cao Cao",
    "Troupes de Sun Quan", "Troupes de Liu Bei", "Troupes de Liu Bei", "Troupes de Cao Cao"
#elif DW2_REGION == DW2_REGION_DE
    "Kaiserliche Armee", "Gelbe Turbane", "Allierte Streitkr{fte", "Armee von Dong Zhuo",
    "Armee von Cao Cao", "Armee von Yuan Shao", "Armee von Liu Bei", "Armee von Cao Cao",
    "Armee von Sun Quan", "Armee von Cao Cao", "Armee von Sun Quan", "Armee von Cao Cao",
    "Armee von Sun Quan", "Armee von Liu Bei", "Armee von Liu Bei", "Armee von Cao Cao"
#elif DW2_REGION >= DW2_REGION_US
    "Imperial Forces", "Yellow Turbans", "Allied Forces", "Dong Zhuo's Forces",
    "Cao Cao's Forces", "Yuan Shao's Forces", "Liu Bei's Forces", "Cao Cao's Forces",
    "Sun Quan's Forces", "Cao Cao's Forces", "Sun Quan's Forces", "Cao Cao's Forces",
    "Sun Quan's Forces", "Liu Bei's Forces", "Liu Bei's Forces", "Cao Cao's Forces"
#else
    "\223\242\224\260\214R", "\211\251\213\320\223}", "\230A\215\207\214R", "\223\237\221\354\214R",
    "\221\202\221\200\214R", "\345\315\217\320\214R", "\227\253\224\365\214R", "\221\202\221\200\214R",
    "\221\267\214\240\214R", "\221\202\221\200\214R", "\221\267\214\240\214R", "\221\202\221\200\214R",
    "\221\267\214\240\214R", "\227\253\224\365\214R", "\227\253\224\365\214R", "\221\202\221\200\214R"
#endif
};
#else
/* .rodata 64 B */
const u_int bf_guntai[16] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Forces imp\262riales", (u_int)"Turbans Jaunes", (u_int)"Forces alli\262es", (u_int)"Troupes de Dong Zhuo",
    (u_int)"Troupes de Cao Cao", (u_int)"Troupes de Yuan Shao", (u_int)"Troupes de Liu Bei", (u_int)"Troupes de Cao Cao",
    (u_int)"Troupes de Sun Quan", (u_int)"Troupes de Cao Cao", (u_int)"Troupes de Sun Quan", (u_int)"Troupes de Cao Cao",
    (u_int)"Troupes de Sun Quan", (u_int)"Troupes de Liu Bei", (u_int)"Troupes de Liu Bei", (u_int)"Troupes de Cao Cao"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Kaiserliche Armee", (u_int)"Gelbe Turbane", (u_int)"Allierte Streitkr{fte", (u_int)"Armee von Dong Zhuo",
    (u_int)"Armee von Cao Cao", (u_int)"Armee von Yuan Shao", (u_int)"Armee von Liu Bei", (u_int)"Armee von Cao Cao",
    (u_int)"Armee von Sun Quan", (u_int)"Armee von Cao Cao", (u_int)"Armee von Sun Quan", (u_int)"Armee von Cao Cao",
    (u_int)"Armee von Sun Quan", (u_int)"Armee von Liu Bei", (u_int)"Armee von Liu Bei", (u_int)"Armee von Cao Cao"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Imperial Forces", (u_int)"Yellow Turbans", (u_int)"Allied Forces", (u_int)"Dong Zhuo's Forces",
    (u_int)"Cao Cao's Forces", (u_int)"Yuan Shao's Forces", (u_int)"Liu Bei's Forces", (u_int)"Cao Cao's Forces",
    (u_int)"Sun Quan's Forces", (u_int)"Cao Cao's Forces", (u_int)"Sun Quan's Forces", (u_int)"Cao Cao's Forces",
    (u_int)"Sun Quan's Forces", (u_int)"Liu Bei's Forces", (u_int)"Liu Bei's Forces", (u_int)"Cao Cao's Forces"
#else
    (u_int)"\223\242\224\260\214R", (u_int)"\211\251\213\320\223}", (u_int)"\230A\215\207\214R", (u_int)"\223\237\221\354\214R",
    (u_int)"\221\202\221\200\214R", (u_int)"\345\315\217\320\214R", (u_int)"\227\253\224\365\214R", (u_int)"\221\202\221\200\214R",
    (u_int)"\221\267\214\240\214R", (u_int)"\221\202\221\200\214R", (u_int)"\221\267\214\240\214R", (u_int)"\221\202\221\200\214R",
    (u_int)"\221\267\214\240\214R", (u_int)"\227\253\224\365\214R", (u_int)"\227\253\224\365\214R", (u_int)"\221\202\221\200\214R"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 64 B */
char *const bf_guntaiC[16] = {
#if DW2_REGION == DW2_REGION_FR
    "Forces imp\262riales\033F3", "Turbans Jaunes\033F3", "Forces alli\262es\033F3", "Troupes de Dong Zhuo\033F3",
    "Troupes de Cao Cao\033F3", "Troupes de Yuan Shao\033F3", "Troupes de Liu Bei\033F3", "Troupes de Cao Cao\033F3",
    "Troupes de Sun Quan\033F3", "Troupes de Cao Cao\033F3", "Troupes de Sun Quan\033F3", "Troupes de Cao Cao\033F3",
    "Troupes de Sun Quan\033F3", "Troupes de Liu Bei\033F3", "Troupes de Liu Bei\033F3", "Troupes de Cao Cao\033F3"
#elif DW2_REGION == DW2_REGION_DE
    "Kaiserliche Armee\033F3", "Gelbe Turbane\033F3", "Allierte Streitkr{fte\033F3", "Armee von Dong Zhuo\033F3",
    "Armee von Cao Cao\033F3", "Armee von Yuan Shao\033F3", "Armee von Liu Bei\033F3", "Armee von Cao Cao\033F3",
    "Armee von Sun Quan\033F3", "Armee von Cao Cao\033F3", "Armee von Sun Quan\033F3", "Armee von Cao Cao\033F3",
    "Armee von Sun Quan\033F3", "Armee von Liu Bei\033F3", "Armee von Liu Bei\033F3", "Armee von Cao Cao\033F3"
#elif DW2_REGION >= DW2_REGION_US
    "Imperial \033F3Forces", "Yellow \033F3Turbans", "Allied \033F3Forces", "Dong Zhuo's \033F3Forces",
    "Cao Cao's \033F3Forces", "Yuan Shao's \033F3Forces", "Liu Bei's \033F3Forces", "Cao Cao's \033F3Forces",
    "Sun Quan's \033F3Forces", "Cao Cao's \033F3Forces", "Sun Quan's \033F3Forces", "Cao Cao's \033F3Forces",
    "Sun Quan's \033F3Forces", "Liu Bei's \033F3Forces", "Liu Bei's \033F3Forces", "Cao Cao's \033F3Forces"
#else
    "\223\242\224\260\033F3\214R", "\211\251\213\320\033F3\223}", "\230A\215\207\033F3\214R", "\223\237\221\354\033F3\214R",
    "\221\202\221\200\033F3\214R", "\345\315\217\320\033F3\214R", "\227\253\224\365\033F3\214R", "\221\202\221\200\033F3\214R",
    "\221\267\214\240\033F3\214R", "\221\202\221\200\033F3\214R", "\221\267\214\240\033F3\214R", "\221\202\221\200\033F3\214R",
    "\221\267\214\240\033F3\214R", "\227\253\224\365\033F3\214R", "\227\253\224\365\033F3\214R", "\221\202\221\200\033F3\214R"
#endif
};
#else
/* .rodata 64 B */
const u_int bf_guntaiC[16] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Forces imp\262riales\033F3", (u_int)"Turbans Jaunes\033F3", (u_int)"Forces alli\262es\033F3", (u_int)"Troupes de Dong Zhuo\033F3",
    (u_int)"Troupes de Cao Cao\033F3", (u_int)"Troupes de Yuan Shao\033F3", (u_int)"Troupes de Liu Bei\033F3", (u_int)"Troupes de Cao Cao\033F3",
    (u_int)"Troupes de Sun Quan\033F3", (u_int)"Troupes de Cao Cao\033F3", (u_int)"Troupes de Sun Quan\033F3", (u_int)"Troupes de Cao Cao\033F3",
    (u_int)"Troupes de Sun Quan\033F3", (u_int)"Troupes de Liu Bei\033F3", (u_int)"Troupes de Liu Bei\033F3", (u_int)"Troupes de Cao Cao\033F3"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Kaiserliche Armee\033F3", (u_int)"Gelbe Turbane\033F3", (u_int)"Allierte Streitkr{fte\033F3", (u_int)"Armee von Dong Zhuo\033F3",
    (u_int)"Armee von Cao Cao\033F3", (u_int)"Armee von Yuan Shao\033F3", (u_int)"Armee von Liu Bei\033F3", (u_int)"Armee von Cao Cao\033F3",
    (u_int)"Armee von Sun Quan\033F3", (u_int)"Armee von Cao Cao\033F3", (u_int)"Armee von Sun Quan\033F3", (u_int)"Armee von Cao Cao\033F3",
    (u_int)"Armee von Sun Quan\033F3", (u_int)"Armee von Liu Bei\033F3", (u_int)"Armee von Liu Bei\033F3", (u_int)"Armee von Cao Cao\033F3"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Imperial \033F3Forces", (u_int)"Yellow \033F3Turbans", (u_int)"Allied \033F3Forces", (u_int)"Dong Zhuo's \033F3Forces",
    (u_int)"Cao Cao's \033F3Forces", (u_int)"Yuan Shao's \033F3Forces", (u_int)"Liu Bei's \033F3Forces", (u_int)"Cao Cao's \033F3Forces",
    (u_int)"Sun Quan's \033F3Forces", (u_int)"Cao Cao's \033F3Forces", (u_int)"Sun Quan's \033F3Forces", (u_int)"Cao Cao's \033F3Forces",
    (u_int)"Sun Quan's \033F3Forces", (u_int)"Liu Bei's \033F3Forces", (u_int)"Liu Bei's \033F3Forces", (u_int)"Cao Cao's \033F3Forces"
#else
    (u_int)"\223\242\224\260\033F3\214R", (u_int)"\211\251\213\320\033F3\223}", (u_int)"\230A\215\207\033F3\214R", (u_int)"\223\237\221\354\033F3\214R",
    (u_int)"\221\202\221\200\033F3\214R", (u_int)"\345\315\217\320\033F3\214R", (u_int)"\227\253\224\365\033F3\214R", (u_int)"\221\202\221\200\033F3\214R",
    (u_int)"\221\267\214\240\033F3\214R", (u_int)"\221\202\221\200\033F3\214R", (u_int)"\221\267\214\240\033F3\214R", (u_int)"\221\202\221\200\033F3\214R",
    (u_int)"\221\267\214\240\033F3\214R", (u_int)"\227\253\224\365\033F3\214R", (u_int)"\227\253\224\365\033F3\214R", (u_int)"\221\202\221\200\033F3\214R"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 24 B */
static char *const bf_menu0[6] = {
#if DW2_REGION == DW2_REGION_FR
    "Terrain", "Conditions", "Alli\262s", "Ennemis",
    "Perso", "Combattre"
#elif DW2_REGION == DW2_REGION_DE
    "Hintergrund", "Bedingungen", "Verb|ndete", "Feinde",
    "Privat", "Kampf"
#elif DW2_REGION >= DW2_REGION_US
    "Background", "Conditions", "Allies", "Enemies",
    "Private", "Fight"
#else
    "\212T\201@\227v", "\217\237\224s\217\360\214\217", "\216\251\214R\217\356\225\361", "\223G\214R\217\356\225\361",
    "\225\224\221\340\217\356\225\361", "\220\355\223\254\212J\216n"
#endif
};
#else
/* .rodata 24 B */
static const u_int bf_menu0[6] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Terrain", (u_int)"Conditions", (u_int)"Alli\262s", (u_int)"Ennemis",
    (u_int)"Perso", (u_int)"Combattre"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Hintergrund", (u_int)"Bedingungen", (u_int)"Verb|ndete", (u_int)"Feinde",
    (u_int)"Privat", (u_int)"Kampf"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Background", (u_int)"Conditions", (u_int)"Allies", (u_int)"Enemies",
    (u_int)"Private", (u_int)"Fight"
#else
    (u_int)"\212T\201@\227v", (u_int)"\217\237\224s\217\360\214\217", (u_int)"\216\251\214R\217\356\225\361", (u_int)"\223G\214R\217\356\225\361",
    (u_int)"\225\224\221\340\217\356\225\361", (u_int)"\220\355\223\254\212J\216n"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 24 B */
static char *const bf_menu1[6] = {
#if DW2_REGION == DW2_REGION_FR
    "Conditions", "Alli\262s", "Ennemis", "Perso",
    "Revoir", "Combattre"
#elif DW2_REGION == DW2_REGION_DE
    "Bedingungen", "Verb|ndete", "Feinde", "Privat",
    "Informationen", "Kampf"
#elif DW2_REGION >= DW2_REGION_US
    "Conditions", "Allies", "Enemies", "Private",
    "Review", "Fight"
#else
    "\217\237\224s\217\360\214\217", "\216\251\214R\217\356\225\361", "\223G\214R\217\356\225\361", "\225\224\221\340\217\356\225\361",
    "\217\356\225\361\227\232\227\360", "\220\355\223\254\215\304\212J"
#endif
};
#else
/* .rodata 24 B */
static const u_int bf_menu1[6] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Conditions", (u_int)"Alli\262s", (u_int)"Ennemis", (u_int)"Perso",
    (u_int)"Revoir", (u_int)"Combattre"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Bedingungen", (u_int)"Verb|ndete", (u_int)"Feinde", (u_int)"Privat",
    (u_int)"Informationen", (u_int)"Kampf"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Conditions", (u_int)"Allies", (u_int)"Enemies", (u_int)"Private",
    (u_int)"Review", (u_int)"Fight"
#else
    (u_int)"\217\237\224s\217\360\214\217", (u_int)"\216\251\214R\217\356\225\361", (u_int)"\223G\214R\217\356\225\361", (u_int)"\225\224\221\340\217\356\225\361",
    (u_int)"\217\356\225\361\227\232\227\360", (u_int)"\220\355\223\254\215\304\212J"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 56 B */
static char *const bf_explain[14] = {
#if DW2_REGION == DW2_REGION_FR
    "Affiche les conditions de terrain de ", "Affiche les conditions de la victoire et de la d\262faite. (Touche L1: Afficher la carte ) ", "Affiche les informations sur votre commandant et ses alli\262s. (Touche L1: Afficher la carte )", "Affiche les informations sur l'ennemi. (Touche L1: Afficher la carte )",
    "Affiche les informations sur le joueur et son arm\262e. (Touche L1: Afficher la carte )", "Affiche le mouvement des diff\262rentes arm\262es depuis le d\262but. (Touche L1: Afficher la carte )", "Retourne \261 la bataille en cours. (Touche L1: Afficher la carte )", "Lance la bataille en cours. (Touche L1: Afficher la carte )",
    "Appuyez sur le touche \276 pour revenir au menu.", "Appuyez sur le touche \276 pour revenir au menu.", "Appuyez sur la touche directionnelle pour s\262lectionner les diff\262rentes unit\262s.", "Appuyez sur la touche directionnelle pour s\262lectionner les diff\262rentes unit\262s.",
    "Appuyez sur le touche \276 pour revenir au menu.", "Appuyez sur le touche \276 pour revenir au menu."
#elif DW2_REGION == DW2_REGION_DE
    "Hintergrundinformationen f|r ", "Bedingungen f|r Sieg und Niederlage (L1-Taste: Karte anzeigen.) ", "Informationen zu Ihrem Befehlshaber und Verb|ndeten (L1-Taste: Karte anzeigen.)", "Informationen zum Feind (L1-Taste: Karte anzeigen.)",
    "Informationen zum Spieler und der Armee des Spielers (L1-Taste: Karte anzeigen.)", "Bewegungen der verschiedenen Armeen seit Spielbeginn (L1-Taste: Karte anzeigen.)", "Zur|ck zur aktuellen Schlacht (L1-Taste: Karte anzeigen.)", "Aktuelle Schlacht starten (L1-Taste: Karte anzeigen.)",
    "\276-Taste dr|cken, um zum Men| zur|ckzukehren.", "\276-Taste dr|cken, um zum Men| zur|ckzukehren.", "Richtungstaste dr|cken, um die verschiedenen Einheiten durchzugehen.", "Richtungstaste dr|cken, um die verschiedenen Einheiten durchzugehen.",
    "\276-Taste dr|cken, um zum Men| zur|ckzukehren.", "\276-Taste dr|cken, um zum Men| zur|ckzukehren."
#elif DW2_REGION >= DW2_REGION_EU
    "Review the background information for ", "Review the conditions for both victory and defeat. (L1 button: View the map.)", "Review information concerning your commander and allies. (L1 button: View the map.)", "Review information concerning the enemy. (L1 button: View the map.)",
    "Review player and player's force information. (L1 button: View the map.)", "Review from the start the movement of the various armies. (L1 button: View the map.)", "Return to the battle in progress. (L1 button: View the map.)", "Begin the current battle. (L1 button: View the map.)",
    "By pressing the \276 button, you can return to the menu.", "By pressing the \276 button, you can return to the menu.", "Use the directional button to move between the various units.", "Use the directional button to move between the various units.",
    "By pressing the \276 button, you can return to the menu.", "By pressing the \276 button, you can return to the menu."
#elif DW2_REGION >= DW2_REGION_US
    "Review the background information for ", "Review the conditions for both victory and defeat. (L1 button: View the map.)", "Review information concerning your commander and allies. (L1 button: View the map.)", "Review information concerning the enemy. (L1 button: View the map.)",
    "Review player and player's force information. (L1 button: View the map.)", "Review from the start the movement of the various armies. (L1 button: View the map.)", "Return to the battle in progress. (L1 button: View the map.)", "Begin the current battle. (L1 button: View the map.)",
    "By pressing the { button, you can return to the menu.", "By pressing the { button, you can return to the menu.", "Use the directional button to move between the various units.", "Use the directional button to move between the various units.",
    "By pressing the { button, you can return to the menu.", "By pressing the { button, you can return to the menu."
#else
    "\202\314\212T\227v\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", "\217\237\227\230\217\360\214\217\201A\224s\226k\217\360\214\217\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", "\216\251\214R\202\314\214R\222c\222\267\201A\217\212\221\256\225\220\217\253\202\314\217\356\225\361\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", "\223G\214R\202\314\214R\222c\222\267\201A\217\212\221\256\225\220\217\253\202\314\217\356\225\361\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B",
    "\203v\203\214\203C\203\204\201[\202\306\214\354\211q\225\272\202\314\217\356\225\361\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", "\220\355\213\265\202\314\227\232\227\360\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", "\220\355\223\254\202\360\215\304\212J\202\265\202\334\202\267\201B", "\220\355\223\254\202\360\212J\216n\202\265\202\334\202\267\201B",
    "\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\212T\227v\202\360\217I\227\271\202\265\201A\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B", "\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B", "\225\373\214\374\203L\201[\215\266\211E\202\305\214R\222c\222\267\202\314\217\356\225\361\202\252\220\330\202\350\221\326\202\355\202\350\202\334\202\267\201B", "\225\373\214\374\203L\201[\215\266\211E\202\305\214R\222c\222\267\202\314\217\356\225\361\202\252\220\330\202\350\221\326\202\355\202\350\202\334\202\267\201B",
    "\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B", "\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B"
#endif
};
#else
/* .rodata 56 B */
static const u_int bf_explain[14] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Affiche les conditions de terrain de ", (u_int)"Affiche les conditions de la victoire et de la d\262faite. (Touche L1: Afficher la carte ) ", (u_int)"Affiche les informations sur votre commandant et ses alli\262s. (Touche L1: Afficher la carte )", (u_int)"Affiche les informations sur l'ennemi. (Touche L1: Afficher la carte )",
    (u_int)"Affiche les informations sur le joueur et son arm\262e. (Touche L1: Afficher la carte )", (u_int)"Affiche le mouvement des diff\262rentes arm\262es depuis le d\262but. (Touche L1: Afficher la carte )", (u_int)"Retourne \261 la bataille en cours. (Touche L1: Afficher la carte )", (u_int)"Lance la bataille en cours. (Touche L1: Afficher la carte )",
    (u_int)"Appuyez sur le touche \276 pour revenir au menu.", (u_int)"Appuyez sur le touche \276 pour revenir au menu.", (u_int)"Appuyez sur la touche directionnelle pour s\262lectionner les diff\262rentes unit\262s.", (u_int)"Appuyez sur la touche directionnelle pour s\262lectionner les diff\262rentes unit\262s.",
    (u_int)"Appuyez sur le touche \276 pour revenir au menu.", (u_int)"Appuyez sur le touche \276 pour revenir au menu."
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Hintergrundinformationen f|r ", (u_int)"Bedingungen f|r Sieg und Niederlage (L1-Taste: Karte anzeigen.) ", (u_int)"Informationen zu Ihrem Befehlshaber und Verb|ndeten (L1-Taste: Karte anzeigen.)", (u_int)"Informationen zum Feind (L1-Taste: Karte anzeigen.)",
    (u_int)"Informationen zum Spieler und der Armee des Spielers (L1-Taste: Karte anzeigen.)", (u_int)"Bewegungen der verschiedenen Armeen seit Spielbeginn (L1-Taste: Karte anzeigen.)", (u_int)"Zur|ck zur aktuellen Schlacht (L1-Taste: Karte anzeigen.)", (u_int)"Aktuelle Schlacht starten (L1-Taste: Karte anzeigen.)",
    (u_int)"\276-Taste dr|cken, um zum Men| zur|ckzukehren.", (u_int)"\276-Taste dr|cken, um zum Men| zur|ckzukehren.", (u_int)"Richtungstaste dr|cken, um die verschiedenen Einheiten durchzugehen.", (u_int)"Richtungstaste dr|cken, um die verschiedenen Einheiten durchzugehen.",
    (u_int)"\276-Taste dr|cken, um zum Men| zur|ckzukehren.", (u_int)"\276-Taste dr|cken, um zum Men| zur|ckzukehren."
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"Review the background information for ", (u_int)"Review the conditions for both victory and defeat. (L1 button: View the map.)", (u_int)"Review information concerning your commander and allies. (L1 button: View the map.)", (u_int)"Review information concerning the enemy. (L1 button: View the map.)",
    (u_int)"Review player and player's force information. (L1 button: View the map.)", (u_int)"Review from the start the movement of the various armies. (L1 button: View the map.)", (u_int)"Return to the battle in progress. (L1 button: View the map.)", (u_int)"Begin the current battle. (L1 button: View the map.)",
    (u_int)"By pressing the \276 button, you can return to the menu.", (u_int)"By pressing the \276 button, you can return to the menu.", (u_int)"Use the directional button to move between the various units.", (u_int)"Use the directional button to move between the various units.",
    (u_int)"By pressing the \276 button, you can return to the menu.", (u_int)"By pressing the \276 button, you can return to the menu."
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Review the background information for ", (u_int)"Review the conditions for both victory and defeat. (L1 button: View the map.)", (u_int)"Review information concerning your commander and allies. (L1 button: View the map.)", (u_int)"Review information concerning the enemy. (L1 button: View the map.)",
    (u_int)"Review player and player's force information. (L1 button: View the map.)", (u_int)"Review from the start the movement of the various armies. (L1 button: View the map.)", (u_int)"Return to the battle in progress. (L1 button: View the map.)", (u_int)"Begin the current battle. (L1 button: View the map.)",
    (u_int)"By pressing the { button, you can return to the menu.", (u_int)"By pressing the { button, you can return to the menu.", (u_int)"Use the directional button to move between the various units.", (u_int)"Use the directional button to move between the various units.",
    (u_int)"By pressing the { button, you can return to the menu.", (u_int)"By pressing the { button, you can return to the menu."
#else
    (u_int)"\202\314\212T\227v\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", (u_int)"\217\237\227\230\217\360\214\217\201A\224s\226k\217\360\214\217\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", (u_int)"\216\251\214R\202\314\214R\222c\222\267\201A\217\212\221\256\225\220\217\253\202\314\217\356\225\361\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", (u_int)"\223G\214R\202\314\214R\222c\222\267\201A\217\212\221\256\225\220\217\253\202\314\217\356\225\361\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B",
    (u_int)"\203v\203\214\203C\203\204\201[\202\306\214\354\211q\225\272\202\314\217\356\225\361\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", (u_int)"\220\355\213\265\202\314\227\232\227\360\202\360\214\251\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B", (u_int)"\220\355\223\254\202\360\215\304\212J\202\265\202\334\202\267\201B", (u_int)"\220\355\223\254\202\360\212J\216n\202\265\202\334\202\267\201B",
    (u_int)"\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\212T\227v\202\360\217I\227\271\202\265\201A\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B", (u_int)"\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B", (u_int)"\225\373\214\374\203L\201[\215\266\211E\202\305\214R\222c\222\267\202\314\217\356\225\361\202\252\220\330\202\350\221\326\202\355\202\350\202\334\202\267\201B", (u_int)"\225\373\214\374\203L\201[\215\266\211E\202\305\214R\222c\222\267\202\314\217\356\225\361\202\252\220\330\202\350\221\326\202\355\202\350\202\334\202\267\201B",
    (u_int)"\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B", (u_int)"\201~\203{\203^\203\223\202\360\211\237\202\267\202\306\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202\267\201B"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 32 B */
static char *const bf_stage[8] = {
#if DW2_REGION == DW2_REGION_FR
    "La r\262volte des Turbans Jaunes", "La bataille de la Passe de Hu Lao", "La bataille de Guan Du", "La bataille de Chang Ban",
    "La bataille de Chi Bi", "La bataille de He Fei", "La bataille de Yi Ling", "La bataille des plaines de Wu Zhang"
#elif DW2_REGION == DW2_REGION_DE
    "Der Aufstand der Gelben Turbane", "Die Schlacht am Hu-Lao-Tor", "Die Schlacht bei Guan Du", "Die Schlacht bei Chang Ban",
    "Die Schlacht bei Chi Bi", "Die Schlacht bei He Fei ", "Die Schlacht bei Yi Ling", "Die Schlacht auf der Wu-Zhang-Ebene"
#elif DW2_REGION >= DW2_REGION_US
    "The Yellow Turban Rebellion", "The Battle at Hu Lao Gate", "The Battle at Guan Du", "The Battle of Chang Ban",
    "The Battle at Chi Bi", "The Battle at He Fei", "The Battle at Yi Ling", "The Battle at Wu Zhang Plains"
#else
    "\211\251\213\320\202\314\227\220", "\214\325\230S\212\326\202\314\220\355\202\242", "\212\257\223n\202\314\220\355\202\242", "\222\267\215\342\202\314\220\355\202\242",
    "\220\324\225\307\202\314\220\355\202\242", "\215\207\224\354\202\314\220\355\202\242", "\210\316\227\313\202\314\220\355\202\242", "\214\334\217\344\214\264\202\314\220\355\202\242"
#endif
};
#else
/* .rodata 32 B */
static const u_int bf_stage[8] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"La r\262volte des Turbans Jaunes", (u_int)"La bataille de la Passe de Hu Lao", (u_int)"La bataille de Guan Du", (u_int)"La bataille de Chang Ban",
    (u_int)"La bataille de Chi Bi", (u_int)"La bataille de He Fei", (u_int)"La bataille de Yi Ling", (u_int)"La bataille des plaines de Wu Zhang"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Der Aufstand der Gelben Turbane", (u_int)"Die Schlacht am Hu-Lao-Tor", (u_int)"Die Schlacht bei Guan Du", (u_int)"Die Schlacht bei Chang Ban",
    (u_int)"Die Schlacht bei Chi Bi", (u_int)"Die Schlacht bei He Fei ", (u_int)"Die Schlacht bei Yi Ling", (u_int)"Die Schlacht auf der Wu-Zhang-Ebene"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"The Yellow Turban Rebellion", (u_int)"The Battle at Hu Lao Gate", (u_int)"The Battle at Guan Du", (u_int)"The Battle of Chang Ban",
    (u_int)"The Battle at Chi Bi", (u_int)"The Battle at He Fei", (u_int)"The Battle at Yi Ling", (u_int)"The Battle at Wu Zhang Plains"
#else
    (u_int)"\211\251\213\320\202\314\227\220", (u_int)"\214\325\230S\212\326\202\314\220\355\202\242", (u_int)"\212\257\223n\202\314\220\355\202\242", (u_int)"\222\267\215\342\202\314\220\355\202\242",
    (u_int)"\220\324\225\307\202\314\220\355\202\242", (u_int)"\215\207\224\354\202\314\220\355\202\242", (u_int)"\210\316\227\313\202\314\220\355\202\242", (u_int)"\214\334\217\344\214\264\202\314\220\355\202\242"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 12 B */
static char *const bf_menu_VS[3] = {
#if DW2_REGION == DW2_REGION_FR
    "CONTRE", "Commandant", "Commandant"
#elif DW2_REGION == DW2_REGION_DE
    "GEGEN", "Befehlshaber", "Befehlshaber"
#elif DW2_REGION >= DW2_REGION_US
    "V.S.", "Commander", "Commander"
#else
    "\202u\202r", "\221\215\221\345\217\253", "\221\215\221\345\217\253"
#endif
};
#else
/* .rodata 12 B */
static const u_int bf_menu_VS[3] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"CONTRE", (u_int)"Commandant", (u_int)"Commandant"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"GEGEN", (u_int)"Befehlshaber", (u_int)"Befehlshaber"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"V.S.", (u_int)"Commander", (u_int)"Commander"
#else
    (u_int)"\202u\202r", (u_int)"\221\215\221\345\217\253", (u_int)"\221\215\221\345\217\253"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 120 B */
static char *const bf_gaiyo0[30] = {
    "Au printemps de l'an 184,", "Zhang Jiao soul\263ve le peuple", "chinois contre la dynastie Han ", "d\262cadente et corrompue.",
    " ", " ", " ", " ",
    "Les partisans de Zhang arborent", "sur leur front un foulard jaune ", "en signe de ralliement. Ils donneront leur", "nom \261 la \"R\262volte des Turbans jaunes\".",
    " ", " ", " ", " ",
    "Assi\262g\262s, les Han lancent", "appel \261 l'aide et ordonnent", "une campagne contre les", "\"Turbans Jaunes\" qui ",
    "se comptent par centaines", "de milliers.", " ", " ",
    "De toutes les provinces de Chine,", "des hommes et des femmes r\262pondent", "\261 l'appel du devoir.", "Ici commencent leur histoire,",
    "leurs l\262gendes...", "EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 120 B */
static char *const bf_gaiyo0[30] = {
    "Im Fr|hjahr des Jahres 184 ", "f|hrt Zhang Jiao das chinesische ", "Volk in einem Aufstand gegen die ", "dekadente und korrupte Han-Dynastie. ",
    " ", " ", " ", " ",
    "Die Anh{nger von Zhang tragen ", "mit Stolz ihre gelben Kopft|cher. ", "Dies ist der Anfang des ", "Aufstands der Gelben Turbane.",
    " ", " ", " ", " ",
    "Die bedrohten Han senden ", "einen Hilferuf aus und befehlen", "einen Feldzug gegen die ", "Gelben Turbane, die schon ",
    "Hunderttausende von Anh{ngern", "gewonnen haben.", " ", " ",
    "Im ganzen Land antworten tapfere", "M{nner und Frauen diesem Hilferuf ", "und kommen Ihrer Untertanenpflicht ", "nach. Ihre Geschichten und ihre ",
    "Legenden beginnen hier...", "EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 120 B */
static char *const bf_gaiyo0[30] = {
    "In Spring of the year 184, ", "Zhang Jiao raised the Chinese ", "people against the decadent ", "and corrupt Han Dynasty.",
    " ", " ", " ", " ",
    "Followers of Zhang proudly ", "wore yellow cloths around ", "their heads. Thus was born ", "the \"Yellow Turban Rebellion.\"",
    " ", " ", " ", " ",
    "The beleaguered Han sent out ", "their call for help and ", "ordered a campaign against ", "the \"Yellow Turbans\" who ",
    "numbered in the hundreds of ", "thousands.", " ", " ",
    "From all across the country ", "brave men and women stood to ", "answer this call of duty.", "Their stories...their legends ",
    "are about to begin...", "EOF"
#else
/* .rodata 72 B */
static char *const bf_gaiyo0[18] = {
    "\222\206\225\275\214\263\224N\201i\202P\202W\202S\201j\217t\201A\222\243\212p\202\360\213\263\221c\202\306\202\267\202\351", "\213\263\222c\201E\221\276\225\275\223\271\202\252\201A\214\240\227\315\223\254\221\210\202\305\225\205\224s\202\265\201A\350\366\224p", "\202\265\202\253\202\301\202\275\222\251\222\354\202\311\225s\226\236\202\360\224\232\224\255\202\263\202\271\201A\212e\222n\202\305\210\352\220\304", "\202\311\226I\213N\202\265\202\275\201B",
    " ", "\220M\223k\202\252\223\252\202\311\211\251\220F\202\242\225z\202\360\212\252\202\242\202\304\202\242\202\275\202\261\202\306\202\251\202\347\201A", "\202\261\202\314\224\275\227\220\202\315\201u\211\251\213\320\202\314\227\220\201v\202\306\214\304\202\316\202\352\202\275\201B", "\202\273\202\314\220\250\227\315\202\315\340\231\214\264\202\314\211\316\202\314\202\262\202\306\202\255\201A\217u\202\255\212\324\202\311\221S\223y",
    "\202\326\202\306\215L\202\252\202\301\202\304\202\242\202\301\202\275\201B", " ", "\230T\224\202\202\265\202\275\222\251\222\354\202\315\201A\214R\202\360\224h\214\255\202\265\202\304\223\242\224\260\202\311\202\240\202\304\202\351", "\210\352\225\373\201A\212e\222n\202\311\236\372\202\360\224\255\202\265\202\304\213`\225\272\202\360\225\345\202\350\201A\220\224\217\\\226\234",
    "\202\311\202\340\213y\202\324\224\275\227\220\220\250\227\315\202\306\202\314\220\355\202\242\202\311\227\325\202\361\202\276\201B", " ", "\202\261\202\314\220\355\202\242\202\360\213@\202\311\201A\216O\232\240\216u\202\314\220\242\212E\202\360\215\312\202\351\220\224\221\275\202\314", "\211p\227Y\222B\202\252\227\360\216j\202\314\225\\\225\221\221\344\202\326\202\306\343\304\202\257\217\343\202\252\202\301\202\304\202\242\202\255",
    "\202\261\202\306\202\311\202\310\202\351\202\314\202\305\202\240\202\351\201c\201B", "EOF"
#endif
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 120 B */
static const u_int bf_gaiyo0[30] = {
    (u_int)"Au printemps de l'an 184,", (u_int)"Zhang Jiao soul\263ve le peuple", (u_int)"chinois contre la dynastie Han ", (u_int)"d\262cadente et corrompue.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Les partisans de Zhang arborent", (u_int)"sur leur front un foulard jaune ", (u_int)"en signe de ralliement. Ils donneront leur", (u_int)"nom \261 la \"R\262volte des Turbans jaunes\".",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Assi\262g\262s, les Han lancent", (u_int)"appel \261 l'aide et ordonnent", (u_int)"une campagne contre les", (u_int)"\"Turbans Jaunes\" qui ",
    (u_int)"se comptent par centaines", (u_int)"de milliers.", (u_int)" ", (u_int)" ",
    (u_int)"De toutes les provinces de Chine,", (u_int)"des hommes et des femmes r\262pondent", (u_int)"\261 l'appel du devoir.", (u_int)"Ici commencent leur histoire,",
    (u_int)"leurs l\262gendes...", (u_int)"EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 120 B */
static const u_int bf_gaiyo0[30] = {
    (u_int)"Im Fr|hjahr des Jahres 184 ", (u_int)"f|hrt Zhang Jiao das chinesische ", (u_int)"Volk in einem Aufstand gegen die ", (u_int)"dekadente und korrupte Han-Dynastie. ",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Die Anh{nger von Zhang tragen ", (u_int)"mit Stolz ihre gelben Kopft|cher. ", (u_int)"Dies ist der Anfang des ", (u_int)"Aufstands der Gelben Turbane.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Die bedrohten Han senden ", (u_int)"einen Hilferuf aus und befehlen", (u_int)"einen Feldzug gegen die ", (u_int)"Gelben Turbane, die schon ",
    (u_int)"Hunderttausende von Anh{ngern", (u_int)"gewonnen haben.", (u_int)" ", (u_int)" ",
    (u_int)"Im ganzen Land antworten tapfere", (u_int)"M{nner und Frauen diesem Hilferuf ", (u_int)"und kommen Ihrer Untertanenpflicht ", (u_int)"nach. Ihre Geschichten und ihre ",
    (u_int)"Legenden beginnen hier...", (u_int)"EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 120 B */
static const u_int bf_gaiyo0[30] = {
    (u_int)"In Spring of the year 184, ", (u_int)"Zhang Jiao raised the Chinese ", (u_int)"people against the decadent ", (u_int)"and corrupt Han Dynasty.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Followers of Zhang proudly ", (u_int)"wore yellow cloths around ", (u_int)"their heads. Thus was born ", (u_int)"the \"Yellow Turban Rebellion.\"",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"The beleaguered Han sent out ", (u_int)"their call for help and ", (u_int)"ordered a campaign against ", (u_int)"the \"Yellow Turbans\" who ",
    (u_int)"numbered in the hundreds of ", (u_int)"thousands.", (u_int)" ", (u_int)" ",
    (u_int)"From all across the country ", (u_int)"brave men and women stood to ", (u_int)"answer this call of duty.", (u_int)"Their stories...their legends ",
    (u_int)"are about to begin...", (u_int)"EOF"
#else
/* .rodata 72 B */
static const u_int bf_gaiyo0[18] = {
    (u_int)"\222\206\225\275\214\263\224N\201i\202P\202W\202S\201j\217t\201A\222\243\212p\202\360\213\263\221c\202\306\202\267\202\351", (u_int)"\213\263\222c\201E\221\276\225\275\223\271\202\252\201A\214\240\227\315\223\254\221\210\202\305\225\205\224s\202\265\201A\350\366\224p", (u_int)"\202\265\202\253\202\301\202\275\222\251\222\354\202\311\225s\226\236\202\360\224\232\224\255\202\263\202\271\201A\212e\222n\202\305\210\352\220\304", (u_int)"\202\311\226I\213N\202\265\202\275\201B",
    (u_int)" ", (u_int)"\220M\223k\202\252\223\252\202\311\211\251\220F\202\242\225z\202\360\212\252\202\242\202\304\202\242\202\275\202\261\202\306\202\251\202\347\201A", (u_int)"\202\261\202\314\224\275\227\220\202\315\201u\211\251\213\320\202\314\227\220\201v\202\306\214\304\202\316\202\352\202\275\201B", (u_int)"\202\273\202\314\220\250\227\315\202\315\340\231\214\264\202\314\211\316\202\314\202\262\202\306\202\255\201A\217u\202\255\212\324\202\311\221S\223y",
    (u_int)"\202\326\202\306\215L\202\252\202\301\202\304\202\242\202\301\202\275\201B", (u_int)" ", (u_int)"\230T\224\202\202\265\202\275\222\251\222\354\202\315\201A\214R\202\360\224h\214\255\202\265\202\304\223\242\224\260\202\311\202\240\202\304\202\351", (u_int)"\210\352\225\373\201A\212e\222n\202\311\236\372\202\360\224\255\202\265\202\304\213`\225\272\202\360\225\345\202\350\201A\220\224\217\\\226\234",
    (u_int)"\202\311\202\340\213y\202\324\224\275\227\220\220\250\227\315\202\306\202\314\220\355\202\242\202\311\227\325\202\361\202\276\201B", (u_int)" ", (u_int)"\202\261\202\314\220\355\202\242\202\360\213@\202\311\201A\216O\232\240\216u\202\314\220\242\212E\202\360\215\312\202\351\220\224\221\275\202\314", (u_int)"\211p\227Y\222B\202\252\227\360\216j\202\314\225\\\225\221\221\344\202\326\202\306\343\304\202\257\217\343\202\252\202\301\202\304\202\242\202\255",
    (u_int)"\202\261\202\306\202\311\202\310\202\351\202\314\202\305\202\240\202\351\201c\201B", (u_int)"EOF"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 152 B */
static char *const bf_gaiyo1[38] = {
    "Les Han l'emportent sur", "les Turbans Jaunes.", "Mais la paix durement gagn\262e", "est de courte dur\262e. L'Empereur",
    "Ling meurt et le pays est \261 nouveau", "en proie \261 la guerre.", " ", " ",
    "Un homme profite de cette p\262riode", "de trouble pour se hisser", "progressivement au pouvoir.", "Son nom est Dong Zhuo...",
    " ", " ", " ", " ",
    "Dong prend le contr\272le des", "arm\262es et engage le f\262roce", "Lu Bu comme garde du corps.", "Dong, le tout puissant,",
    "commence \261 r\262gner en", "despote.", " ", " ",
    "Les loyalistes Han d\262cident", "de mettre un terme \261 l'ignominie", "de Dong Zhuo. Ils r\262unissent", "leurs troupes, consolident leur",
    "alliance et nomment Yuan Shao", "\261 leur t\264te.", " ", " ",
    "En l'an 191, les deux camps", "s'affrontent \261 la Passe de Hu Lao.", "La bataille qui doit sauver les Han", "est \261 nouveau sur le point",
    "de se jouer...", "EOF"
};
/* .rodata 144 B */
static char *const bf_gaiyo2[36] = {
    "L'Alliance a d\262truit", "les ambitions de Dong Zhuo. ", "Mais les Han ne sont ", "toujours pas au pouvoir car ",
    "les seigneurs caressent de ", "de nouveaux r\264ves de", "conqu\264te et de pouvoir.", " ",
    "La guerre ravage \261 nouveau", "la Chine. Rong\262s par leurs", "ambitions, les seigneurs montent", "leurs troupes contre tout opposant.",
    "Une nouvelle p\262riode de guerres", "des royaumes s'annonce.", " ", " ",
    "Deux seigneurs se distinguent :", "Yuan Shao, ma\266tre des quatre", "provinces du He Bei, et", "Cao Cao, gardien de",
    "l'Empereur.", " ", " ", " ",
    "En l'an 200, ils s'affrontent", "\261 Guan Du.", "Un seul sortira vainqueur pour", "r\262gner en ma\266tre absolu sur le",
    "royaume le plus riche de Chine.", " ", " ", " ",
    "Le ciel g\262mit...", "La terre gronde...", "Le combat reprend...", "EOF"
};
/* .rodata 124 B */
static char *const bf_gaiyo3[31] = {
    "L'Alliance a d\262truit", "les ambitions de Dong Zhuo.", "Mais les Han ne sont ", "toujours pas au pouvoir car ",
    "les seigneurs caressent de ", "de nouveaux r\264ves de", "conqu\264te et de pouvoir", " ",
    "En l'an 200, Cao Cao inflige", "une d\262faite \261 Yuan Shao et", "prend le contr\272le des plaines", "centrales. Le pouvoir supr\264me",
    "est entre ses mains et il renforce", "consid\262rablement ses troupes.", " ", " ",
    "Cao Cao s'efforce de mettre", "tout le pays sous sa coupe.", "En 208, il prend la t\264te de", "troupes qu'il emm\263ne \261 Jing,",
    "au sud du pays.", " ", " ", " ",
    "Apr\263s des ann\262es d'errance,", "Liu Bei se repose enfin \261 Jing. ", "Il doit d\262sormais chercher \261", "\261 \262chapper \261 la force",
    "invincible qui le poursuit...", " ", "EOF"
};
/* .rodata 148 B */
static char *const bf_gaiyo40[37] = {
    "Cao Cao sort victorieux de", "sa bataille contre les forces", "de Yuan Shao, bien que", "sup\262rieures en nombre. Cette",
    "victoire fait de lui le seigneur", "des plaines centrales.", " ", " ",
    "D\263s l'an 208, Cao Cao prend", "le contr\272le de la majeure partie", "de la Chine du nord.", "Son int\262r\264t se porte d\262sormais",
    "sur les provinces m\262ridionales.", " ", " ", " ",
    "Cao Cao s'empare facilement de", "Jing et met en d\262route Liu Bei", "et ses hommes. Il file vers l'est", "pour essayer de prendre Yang.",
    " ", " ", " ", " ",
    "Les troupes de Sun Quan, ", "seigneur de Yang, ne font pas", "le poids. Mais la flotte de Sun", "Quan, modeste mais vaillante,",
    "est envoy\262e contre les forces de", "Cao Cao.", " ", " ",
    "Cao Cao doit affronter la flotte Wu ", "emmen\262e par son g\262n\262ral,", "Zhou Yu. Jamais il n'avait connu", "telle bataille...",
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 152 B */
static char *const bf_gaiyo1[38] = {
    "Die Kampagne gegen die ", "gelben Rebellen war erfolgreich. ", "Der hart erk{mpfte Frieden ist", "jedoch nur von kurzer Dauer.",
    "Kaiser Ling stirbt, und das Land ", "verf{llt erneut in Kriegszustand. ", " ", " ",
    "In dieser Periode der Unruhe", "arbeitet sich ein Mann ", "r|cksichtslos an die Spitze. ", "Sein Name ist Dong Zhuo...",
    " ", " ", " ", " ",
    "Dong bringt die Armee unter seine ", "Kontrolle und stellt den gef|rchteten", "Lu Bu als pers}nlichen Leibw{chter ", "ein. Nachdem er seine Macht ",
    "gesichert hat, beginnt er seine eigene", "despotische Herrschaft. ", " ", " ",
    "Anh{nger der Han-Dynastie beschliessen,", "der Verworfenheit von Dong Zhuo ein Ende", "zu machen. Sie schlie_en ihre Truppen zu", "einer starken Allianz zusammen und w{hlen",
    "Yuan Shao als ihren F|hrer. ", " ", " ", " ",
    "Im Jahr 191 treffen die beiden ", "Streitkr{fte am uneinnehmbaren", "Hu-Lao-Tor aufeinander. Der Kampf ", "um die Zukunft der Han-Dynastie ",
    "beginnt erneut...", "EOF"
};
/* .rodata 144 B */
static char *const bf_gaiyo2[36] = {
    "Die Allianz hat den ehrgeizigen", "Dong Zhuo zerst}rt. ", "Die Han-Dynastie muss jedoch ", "machtlos zusehen, wie einzelne",
    "F|rsten von Eroberungen und ", "Macht tr{umen.", " ", " ",
    "Krieg bringt neues Chaos", "f|r China. Ehrgeizige", "F|rsten bek{mpfen sich", "untereinander. Die",
    "B|rgerkriegsperiode hat", "begonnen.", " ", " ",
    "Zwei F|rsten stechen dabei ", "hervor: Yuan Shao, Herr |ber", "die vier Provinzen von He Bei, ", "und Cao Cao, der Vormund ",
    "des Kaisers. ", " ", " ", " ",
    "Im Jahr 200 treffen diese beiden ", "Gro_f|rsten bei Guan Du aufeinander. ", "Nur einer wird diesen Kampf |berleben", "und die reichsten L{nder Chinas ",
    "kontrollieren.", " ", " ", " ",
    "Der Himmel weint, ", "das Land seufzt. Die", "Schlacht beginnt erneut...", "EOF"
};
/* .rodata 124 B */
static char *const bf_gaiyo3[31] = {
    "Die Allianz hat den ehrgeizigen", "Dong Zhuo zerst}rt. Die ", "Han-Dynastie muss jedoch ", "machtlos zusehen, wie einzelne",
    "F|rsten von Eroberungen ", "und Macht tr{umen.", " ", " ",
    "Im Jahr 200 besiegt Cao Cao ", "Yuan Shao und gewinnt ", "dadurch Kontrolle |ber", "die Zentralebene. ",
    "Seine Macht w{chst ", "dadurch unerme_lich.", " ", " ",
    "Cao Cao versucht, das gesamte Land ", "unter seine Kontrolle zu bringen. Im", "Jahr 208 f|hrt er seine Soldaten ", "pers}nlich in den S|den nach Jing.",
    " ", " ", " ", " ",
    "Nach Jahren der Wanderschaft ist", "Liu Bei endlich in Jing zur Ruhe", "gekommen. Jetzt muss er jedoch ", "einen Ausweg vor der |berw{ltigenden",
    "Macht finden, die ihn einzuholen", "droht...", "EOF"
};
/* .rodata 148 B */
static char *const bf_gaiyo40[37] = {
    "Cao Cao tritt siegreich ", "aus der Schlacht mit der", "|berm{chtigen Armee von", "Yuan Shao hervor. Sein",
    "Sieg macht ihn zum F|rsten", "der Zentralebene. ", " ", " ",
    "Im Jahr 208 hat Cao Cao die Kontrolle", "|ber den gr}_ten Teil von Nordchina", "gefestigt. Jetzt widmet er seine", "Aufmerksamkeit dem S|den. ",
    " ", " ", " ", " ",
    "Cao erobert Jing ohne gr}_ere Anstrengung", "und verstreut Liu Bei und seine M{nner", "in alle Winde. Daraufhin st}_t er ostw{rts", "vor, um Yang einzunehmen.",
    " ", " ", " ", " ",
    "Sun Quan, der Herrscher |ber Yang, ", "sieht seine Truppen vielfach in der ", "Unterzahl. Er sendet seine kleine, doch", "disziplinierte Kriegsmarine gegen die ",
    "Macht von Cao Cao.", " ", " ", " ",
    "Cao Cao muss sich mit der Kriegsmarine", "von Wu und ihrem Admiral Zhou Yu in ", "einer Schlacht auseinandersetzen, ", "deresgleichen er noch nie erlebt hat...",
#elif DW2_REGION >= DW2_REGION_EU
/* .rodata 152 B */
static char *const bf_gaiyo1[38] = {
    "The campaign against the ", "Yellow rebels was successful. ", "However, the hard won peace ", "was short lived. Emperor Ling ",
    "died and the land was once ", "again plunged into war.", " ", " ",
    "One man clawed his way to the ", "top during this time of ", "turmoil. His name was Dong ", "Zhuo...",
    " ", " ", " ", " ",
    "Dong seized control of the ", "armies and enlisted as his ", "personal bodyguard the fierce ", "Lu Bu. Secure in this power, ",
    "he began his own despotic ", "rule.", " ", " ",
    "Han loyalists determined to ", "end the depravity of Dong Zhuo.", "They gathered their forces ", "into a strong alliance and ",
    "chose Yuan Shao to lead them.", " ", " ", " ",
    "In 191, the two forces met at ", "the impregnable Hu Lao Gate. ", "The battle to save the Han ", "was once again about to ",
    "begin...", "EOF"
};
/* .rodata 144 B */
static char *const bf_gaiyo2[36] = {
    "The Alliance had destroyed ", "the ambition of Dong Zhuo. ", "Still, the Han remained ", "powerless as each Lord began ",
    "to dream his own dreams of ", "conquest and power.", " ", " ",
    "War once again brings chaos ", "to China. Each Lord pitted his ", "ambition and his remaining ", "men against all comers. The ",
    "warring states period was at ", "hand.", " ", " ",
    "Two Lords stood out: Yuan ", "Shao, master of the four ", "provinces of He Bei, and ", "Cao Cao, Guardian of the ",
    "Emperor.", " ", " ", " ",
    "In the year 200, these Great ", "Lords faced off at Guan Du. ", "Only one would survive to gain ", "control of the richest land  ",
    "of China.", " ", " ", " ",
    "The Heavens weep. The Land ", "groans. Battle once again is ", "joined...", "EOF"
};
/* .rodata 124 B */
static char *const bf_gaiyo3[31] = {
    "The Alliance had destroyed ", "the ambition of Dong Zhuo.", "Still, the Han remained ", "powerless as each Lord began ",
    "to dream his own dreams of ", "conquest and power.", " ", " ",
    "In the year 200, Cao Cao ", "defeats Yuan Shao and gains ", "control over the central ", "plains. Supreme power rests ",
    "in his hands and his forces ", "grow tremendously.", " ", " ",
    "Cao Cao works to bring the ", "entire land under his control. ", "In 208, he personally leads ", "his men south to Jing.",
    " ", " ", " ", " ",
    "After years of wandering, Liu ", "Bei had finally come to rest ", "in Jing. Now he must find a ", "way to escape the overwhelming ",
    "force soon to reach him...", " ", "EOF"
};
/* .rodata 148 B */
static char *const bf_gaiyo40[37] = {
    "Cao Cao emerges victorious ", "from his battle with the ", "vastly larger forces of Yuan ", "Shao. His victory makes him ",
    "the Lord of the central ", "plains.", " ", " ",
    "By the year 208, Cao Cao had ", "consolidated his hold over ", "most of Northern China.", "He turned his attention south.",
    " ", " ", " ", " ",
    "Cao easily conquered Jing and ", "scattered Liu Bei and his men. ", "He then pushed east in an ", "attempt to take Yang.",
    " ", " ", " ", " ",
    "Sun Quan, ruler of Yang, was ", "greatly outnumbered. Still, ", "he sent his small but very ", "skilled navy out to meet the ",
    "forces of Cao Cao.", " ", " ", " ",
    "Cao Cao must face the Wu navy ", "and it's general, Zhou Yu, in ", "a battle the likes of which ", "he has never fought before...",
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 152 B */
static char *const bf_gaiyo1[38] = {
    "The campaign against the ", "Yellow rebels was successful. ", "However, the hard won peace ", "was short lived. Emperor Ling ",
    "died and the land was once ", "again plunged into war.", " ", " ",
    "One man clawed his way to the ", "top during this time of ", "turmoil. His name was Dong ", "Zhuo...",
    " ", " ", " ", " ",
    "Dong seized control of the ", "armies and enlisted as his ", "personal bodyguard the fierce ", "Lu Bu. Secure in this power, ",
    "he began his own despotic ", "rule.", " ", " ",
    "Han loyalists determined to ", "end the depravity of Dong Zhuo.", "They gathered their forces ", "into a strong alliance and ",
    "chose Yuan Shao to lead them.", " ", " ", " ",
    "In 191, the two forces met at ", "the impregnable Hu Lao Gate. ", "The battle to save the Han ", "was once again about to ",
    "begin...", "EOF"
};
/* .rodata 144 B */
static char *const bf_gaiyo2[36] = {
    "The Alliance had destroyed ", "the ambition of Dong Zhuo. ", "Still, the Han remained ", "powerless as each Lord began ",
    "to dream his own dreams of ", "conquest and power.", " ", " ",
    "War once again brings chaos ", "to China. Each Lord pitted his ", "ambition and his remaining ", "men against all comers. The ",
    "warring states period was at ", "hand.", " ", " ",
    "Two Lords stood out: Yuan ", "Shao, master of the four ", "provinces of He Bei, and ", "Cao Cao, Guardian of the ",
    "Emperor.", " ", " ", " ",
    "In the year 200, these Great ", "Lords faced off at Guan Du. ", "Only one would survive to gain ", "control of the richest land  ",
    "of China.", " ", " ", " ",
    "The Heavens weep. The Land ", "groans. Battle once again is ", "joined...", "EOF"
};
/* .rodata 120 B */
static char *const bf_gaiyo3[30] = {
    "The Alliance had destroyed ", "the ambition of Dong Zhuo.", "Still, the Han remained ", "powerless as each Lord began ",
    "to dream his own dreams of ", "conquest and power.", " ", " ",
    "In the year 200, Cao Cao ", "defeats Yuan Shao and gains ", "control over the central ", "plains. Supreme power rests ",
    "in his hands and his forces ", "grow tremendously.", " ", " ",
    "Cao Cao works to bring the ", "entire land under his control. ", "In 208, he personally leads ", "his men south to Jing.",
    " ", " ", " ", " ",
    "After years of wandering, Liu ", "Bei had finally come to rest ", "in Jing. Now he must find a ", "way to escape the overwhelming ",
    "force soon to reach him...", "EOF"
};
/* .rodata 148 B */
static char *const bf_gaiyo40[37] = {
    "Cao Cao emerges victorious ", "from his battle with the ", "vastly larger forces of Yuan ", "Shao. His victory makes him ",
    "the Lord of the central ", "plains.", " ", " ",
    "By the year 208, Cao Cao had ", "consolidated his hold over ", "most of Northern China.", "He turned his attention south.",
    " ", " ", " ", " ",
    "Cao easily conquered Jing and ", "scattered Liu Bei and his men. ", "He then pushed east in an ", "attempt to take Yang.",
    " ", " ", " ", " ",
    "Sun Quan, ruler of Yang, was ", "greatly outnumbered. Still, ", "he sent his small but very ", "skilled navy out to meet the ",
    "forces of Cao Cao.", " ", " ", " ",
    "Cao Cao must face the Wu navy ", "and it's general, Zhou Yu, in ", "a battle the likes of which ", "he has never fought before...",
#else
/* .rodata 100 B */
static char *const bf_gaiyo1[25] = {
    "\223\242\224\260\214R\202\314\225\261\223\254\202\311\202\346\202\350\201A\211\251\213\320\202\314\227\220\202\315\210\352\211\236\202\314\225\275\222\350", "\202\360\214\251\202\275\201B\202\265\202\251\202\265\201A\202\273\202\314\214\343\202\340\212e\222n\202\305\224\275\227\220\202\252\225p\224\255", "\202\265\201A\227\354\222\351\202\314\225\366\214\344\202\340\217d\202\310\202\350\201A\223V\211\272\221\345\227\220\202\314\222\233\202\265\202\315", "\202\334\202\267\202\334\202\267\221N\226\276\202\311\202\310\202\301\202\304\202\242\202\301\202\275\201B",
    " ", "\202\261\202\244\202\265\202\275\215\254\227\220\212\372\202\311\221\344\223\252\202\265\201A\202\273\202\314\225\220\210\320\202\360\202\340\202\301\202\304", "\214\240\227\315\202\360\210\254\202\301\202\275\202\314\202\252\223\237\221\354\202\305\202\240\202\301\202\275\201B", " ",
    " ", " ", "\223\237\221\354\202\315\217\255\222\351\202\360\227i\202\265\202\304\223s\201E\227\214\227z\202\311\223\374\217\351\202\267\202\351\202\306\201A", "\214R\214\240\202\360\217\266\210\254\202\267\202\351\202\306\202\306\202\340\202\311\201A\226\322\217\253\201E\230C\225z\202\360\226\241\225\373",
    "\202\311\202\302\202\257\201A\202\273\202\314\213\255\221\345\202\310\214R\216\226\227\315\202\360\224w\214i\202\311\224\361\223\271\202\310", "\213\260\225|\220\255\216\241\202\360\215s\202\301\202\275\202\314\202\305\202\240\202\351\201B", " ", "\223\237\221\354\202\314\226\\\220\255\202\311\225s\226\236\202\360\225\370\202\255\212e\222n\202\314\214Q\227Y\202\315\201A\221\202\221\200",
    "\202\314\224\255\202\265\202\275\201u\223\237\221\354\223\242\202\302\202\327\202\265\201v\202\314\236\372\225\266\202\311\211\236\202\246\210\352\220\304", "\202\311\213\223\225\272\201A\345\315\217\320\202\360\226\277\216\345\202\306\202\267\202\351\213\255\227\315\202\310\224\275\223\237\221\354\230A\215\207", "\214R\202\360\214\213\220\254\202\265\202\275\201B", " ",
    "\217\211\225\275\223\361\224N\201i\202P\202X\202P\201j\201A\227\274\214R\202\315\227\214\227z\223\214\202\305\221\316\233\263\201B", "\214R\216\226\217\343\202\314\227v\217\325\202\305\202\240\202\350\201A\223\357\215U\225s\227\216\202\360\202\244\202\275\202\355\202\352\202\351", "\372\366\220\205\212\326\201A\214\325\230S\212\326\202\360\217\204\202\351\214\203\223\254\202\252\201A\215\241\202\334\202\263\202\311\214J\202\350", "\215L\202\260\202\347\202\352\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B",
#endif
    "EOF"
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 152 B */
static const u_int bf_gaiyo1[38] = {
    (u_int)"Les Han l'emportent sur", (u_int)"les Turbans Jaunes.", (u_int)"Mais la paix durement gagn\262e", (u_int)"est de courte dur\262e. L'Empereur",
    (u_int)"Ling meurt et le pays est \261 nouveau", (u_int)"en proie \261 la guerre.", (u_int)" ", (u_int)" ",
    (u_int)"Un homme profite de cette p\262riode", (u_int)"de trouble pour se hisser", (u_int)"progressivement au pouvoir.", (u_int)"Son nom est Dong Zhuo...",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Dong prend le contr\272le des", (u_int)"arm\262es et engage le f\262roce", (u_int)"Lu Bu comme garde du corps.", (u_int)"Dong, le tout puissant,",
    (u_int)"commence \261 r\262gner en", (u_int)"despote.", (u_int)" ", (u_int)" ",
    (u_int)"Les loyalistes Han d\262cident", (u_int)"de mettre un terme \261 l'ignominie", (u_int)"de Dong Zhuo. Ils r\262unissent", (u_int)"leurs troupes, consolident leur",
    (u_int)"alliance et nomment Yuan Shao", (u_int)"\261 leur t\264te.", (u_int)" ", (u_int)" ",
    (u_int)"En l'an 191, les deux camps", (u_int)"s'affrontent \261 la Passe de Hu Lao.", (u_int)"La bataille qui doit sauver les Han", (u_int)"est \261 nouveau sur le point",
    (u_int)"de se jouer...", (u_int)"EOF"
};
/* .rodata 144 B */
static const u_int bf_gaiyo2[36] = {
    (u_int)"L'Alliance a d\262truit", (u_int)"les ambitions de Dong Zhuo. ", (u_int)"Mais les Han ne sont ", (u_int)"toujours pas au pouvoir car ",
    (u_int)"les seigneurs caressent de ", (u_int)"de nouveaux r\264ves de", (u_int)"conqu\264te et de pouvoir.", (u_int)" ",
    (u_int)"La guerre ravage \261 nouveau", (u_int)"la Chine. Rong\262s par leurs", (u_int)"ambitions, les seigneurs montent", (u_int)"leurs troupes contre tout opposant.",
    (u_int)"Une nouvelle p\262riode de guerres", (u_int)"des royaumes s'annonce.", (u_int)" ", (u_int)" ",
    (u_int)"Deux seigneurs se distinguent :", (u_int)"Yuan Shao, ma\266tre des quatre", (u_int)"provinces du He Bei, et", (u_int)"Cao Cao, gardien de",
    (u_int)"l'Empereur.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"En l'an 200, ils s'affrontent", (u_int)"\261 Guan Du.", (u_int)"Un seul sortira vainqueur pour", (u_int)"r\262gner en ma\266tre absolu sur le",
    (u_int)"royaume le plus riche de Chine.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Le ciel g\262mit...", (u_int)"La terre gronde...", (u_int)"Le combat reprend...", (u_int)"EOF"
};
/* .rodata 124 B */
static const u_int bf_gaiyo3[31] = {
    (u_int)"L'Alliance a d\262truit", (u_int)"les ambitions de Dong Zhuo.", (u_int)"Mais les Han ne sont ", (u_int)"toujours pas au pouvoir car ",
    (u_int)"les seigneurs caressent de ", (u_int)"de nouveaux r\264ves de", (u_int)"conqu\264te et de pouvoir", (u_int)" ",
    (u_int)"En l'an 200, Cao Cao inflige", (u_int)"une d\262faite \261 Yuan Shao et", (u_int)"prend le contr\272le des plaines", (u_int)"centrales. Le pouvoir supr\264me",
    (u_int)"est entre ses mains et il renforce", (u_int)"consid\262rablement ses troupes.", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao s'efforce de mettre", (u_int)"tout le pays sous sa coupe.", (u_int)"En 208, il prend la t\264te de", (u_int)"troupes qu'il emm\263ne \261 Jing,",
    (u_int)"au sud du pays.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Apr\263s des ann\262es d'errance,", (u_int)"Liu Bei se repose enfin \261 Jing. ", (u_int)"Il doit d\262sormais chercher \261", (u_int)"\261 \262chapper \261 la force",
    (u_int)"invincible qui le poursuit...", (u_int)" ", (u_int)"EOF"
};
/* .rodata 148 B */
static const u_int bf_gaiyo40[37] = {
    (u_int)"Cao Cao sort victorieux de", (u_int)"sa bataille contre les forces", (u_int)"de Yuan Shao, bien que", (u_int)"sup\262rieures en nombre. Cette",
    (u_int)"victoire fait de lui le seigneur", (u_int)"des plaines centrales.", (u_int)" ", (u_int)" ",
    (u_int)"D\263s l'an 208, Cao Cao prend", (u_int)"le contr\272le de la majeure partie", (u_int)"de la Chine du nord.", (u_int)"Son int\262r\264t se porte d\262sormais",
    (u_int)"sur les provinces m\262ridionales.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao s'empare facilement de", (u_int)"Jing et met en d\262route Liu Bei", (u_int)"et ses hommes. Il file vers l'est", (u_int)"pour essayer de prendre Yang.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Les troupes de Sun Quan, ", (u_int)"seigneur de Yang, ne font pas", (u_int)"le poids. Mais la flotte de Sun", (u_int)"Quan, modeste mais vaillante,",
    (u_int)"est envoy\262e contre les forces de", (u_int)"Cao Cao.", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao doit affronter la flotte Wu ", (u_int)"emmen\262e par son g\262n\262ral,", (u_int)"Zhou Yu. Jamais il n'avait connu", (u_int)"telle bataille...",
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 152 B */
static const u_int bf_gaiyo1[38] = {
    (u_int)"Die Kampagne gegen die ", (u_int)"gelben Rebellen war erfolgreich. ", (u_int)"Der hart erk{mpfte Frieden ist", (u_int)"jedoch nur von kurzer Dauer.",
    (u_int)"Kaiser Ling stirbt, und das Land ", (u_int)"verf{llt erneut in Kriegszustand. ", (u_int)" ", (u_int)" ",
    (u_int)"In dieser Periode der Unruhe", (u_int)"arbeitet sich ein Mann ", (u_int)"r|cksichtslos an die Spitze. ", (u_int)"Sein Name ist Dong Zhuo...",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Dong bringt die Armee unter seine ", (u_int)"Kontrolle und stellt den gef|rchteten", (u_int)"Lu Bu als pers}nlichen Leibw{chter ", (u_int)"ein. Nachdem er seine Macht ",
    (u_int)"gesichert hat, beginnt er seine eigene", (u_int)"despotische Herrschaft. ", (u_int)" ", (u_int)" ",
    (u_int)"Anh{nger der Han-Dynastie beschliessen,", (u_int)"der Verworfenheit von Dong Zhuo ein Ende", (u_int)"zu machen. Sie schlie_en ihre Truppen zu", (u_int)"einer starken Allianz zusammen und w{hlen",
    (u_int)"Yuan Shao als ihren F|hrer. ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 191 treffen die beiden ", (u_int)"Streitkr{fte am uneinnehmbaren", (u_int)"Hu-Lao-Tor aufeinander. Der Kampf ", (u_int)"um die Zukunft der Han-Dynastie ",
    (u_int)"beginnt erneut...", (u_int)"EOF"
};
/* .rodata 144 B */
static const u_int bf_gaiyo2[36] = {
    (u_int)"Die Allianz hat den ehrgeizigen", (u_int)"Dong Zhuo zerst}rt. ", (u_int)"Die Han-Dynastie muss jedoch ", (u_int)"machtlos zusehen, wie einzelne",
    (u_int)"F|rsten von Eroberungen und ", (u_int)"Macht tr{umen.", (u_int)" ", (u_int)" ",
    (u_int)"Krieg bringt neues Chaos", (u_int)"f|r China. Ehrgeizige", (u_int)"F|rsten bek{mpfen sich", (u_int)"untereinander. Die",
    (u_int)"B|rgerkriegsperiode hat", (u_int)"begonnen.", (u_int)" ", (u_int)" ",
    (u_int)"Zwei F|rsten stechen dabei ", (u_int)"hervor: Yuan Shao, Herr |ber", (u_int)"die vier Provinzen von He Bei, ", (u_int)"und Cao Cao, der Vormund ",
    (u_int)"des Kaisers. ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 200 treffen diese beiden ", (u_int)"Gro_f|rsten bei Guan Du aufeinander. ", (u_int)"Nur einer wird diesen Kampf |berleben", (u_int)"und die reichsten L{nder Chinas ",
    (u_int)"kontrollieren.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Der Himmel weint, ", (u_int)"das Land seufzt. Die", (u_int)"Schlacht beginnt erneut...", (u_int)"EOF"
};
/* .rodata 124 B */
static const u_int bf_gaiyo3[31] = {
    (u_int)"Die Allianz hat den ehrgeizigen", (u_int)"Dong Zhuo zerst}rt. Die ", (u_int)"Han-Dynastie muss jedoch ", (u_int)"machtlos zusehen, wie einzelne",
    (u_int)"F|rsten von Eroberungen ", (u_int)"und Macht tr{umen.", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 200 besiegt Cao Cao ", (u_int)"Yuan Shao und gewinnt ", (u_int)"dadurch Kontrolle |ber", (u_int)"die Zentralebene. ",
    (u_int)"Seine Macht w{chst ", (u_int)"dadurch unerme_lich.", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao versucht, das gesamte Land ", (u_int)"unter seine Kontrolle zu bringen. Im", (u_int)"Jahr 208 f|hrt er seine Soldaten ", (u_int)"pers}nlich in den S|den nach Jing.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Nach Jahren der Wanderschaft ist", (u_int)"Liu Bei endlich in Jing zur Ruhe", (u_int)"gekommen. Jetzt muss er jedoch ", (u_int)"einen Ausweg vor der |berw{ltigenden",
    (u_int)"Macht finden, die ihn einzuholen", (u_int)"droht...", (u_int)"EOF"
};
/* .rodata 148 B */
static const u_int bf_gaiyo40[37] = {
    (u_int)"Cao Cao tritt siegreich ", (u_int)"aus der Schlacht mit der", (u_int)"|berm{chtigen Armee von", (u_int)"Yuan Shao hervor. Sein",
    (u_int)"Sieg macht ihn zum F|rsten", (u_int)"der Zentralebene. ", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 208 hat Cao Cao die Kontrolle", (u_int)"|ber den gr}_ten Teil von Nordchina", (u_int)"gefestigt. Jetzt widmet er seine", (u_int)"Aufmerksamkeit dem S|den. ",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao erobert Jing ohne gr}_ere Anstrengung", (u_int)"und verstreut Liu Bei und seine M{nner", (u_int)"in alle Winde. Daraufhin st}_t er ostw{rts", (u_int)"vor, um Yang einzunehmen.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun Quan, der Herrscher |ber Yang, ", (u_int)"sieht seine Truppen vielfach in der ", (u_int)"Unterzahl. Er sendet seine kleine, doch", (u_int)"disziplinierte Kriegsmarine gegen die ",
    (u_int)"Macht von Cao Cao.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao muss sich mit der Kriegsmarine", (u_int)"von Wu und ihrem Admiral Zhou Yu in ", (u_int)"einer Schlacht auseinandersetzen, ", (u_int)"deresgleichen er noch nie erlebt hat...",
#elif DW2_REGION >= DW2_REGION_EU
/* .rodata 152 B */
static const u_int bf_gaiyo1[38] = {
    (u_int)"The campaign against the ", (u_int)"Yellow rebels was successful. ", (u_int)"However, the hard won peace ", (u_int)"was short lived. Emperor Ling ",
    (u_int)"died and the land was once ", (u_int)"again plunged into war.", (u_int)" ", (u_int)" ",
    (u_int)"One man clawed his way to the ", (u_int)"top during this time of ", (u_int)"turmoil. His name was Dong ", (u_int)"Zhuo...",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Dong seized control of the ", (u_int)"armies and enlisted as his ", (u_int)"personal bodyguard the fierce ", (u_int)"Lu Bu. Secure in this power, ",
    (u_int)"he began his own despotic ", (u_int)"rule.", (u_int)" ", (u_int)" ",
    (u_int)"Han loyalists determined to ", (u_int)"end the depravity of Dong Zhuo.", (u_int)"They gathered their forces ", (u_int)"into a strong alliance and ",
    (u_int)"chose Yuan Shao to lead them.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"In 191, the two forces met at ", (u_int)"the impregnable Hu Lao Gate. ", (u_int)"The battle to save the Han ", (u_int)"was once again about to ",
    (u_int)"begin...", (u_int)"EOF"
};
/* .rodata 144 B */
static const u_int bf_gaiyo2[36] = {
    (u_int)"The Alliance had destroyed ", (u_int)"the ambition of Dong Zhuo. ", (u_int)"Still, the Han remained ", (u_int)"powerless as each Lord began ",
    (u_int)"to dream his own dreams of ", (u_int)"conquest and power.", (u_int)" ", (u_int)" ",
    (u_int)"War once again brings chaos ", (u_int)"to China. Each Lord pitted his ", (u_int)"ambition and his remaining ", (u_int)"men against all comers. The ",
    (u_int)"warring states period was at ", (u_int)"hand.", (u_int)" ", (u_int)" ",
    (u_int)"Two Lords stood out: Yuan ", (u_int)"Shao, master of the four ", (u_int)"provinces of He Bei, and ", (u_int)"Cao Cao, Guardian of the ",
    (u_int)"Emperor.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"In the year 200, these Great ", (u_int)"Lords faced off at Guan Du. ", (u_int)"Only one would survive to gain ", (u_int)"control of the richest land  ",
    (u_int)"of China.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"The Heavens weep. The Land ", (u_int)"groans. Battle once again is ", (u_int)"joined...", (u_int)"EOF"
};
/* .rodata 124 B */
static const u_int bf_gaiyo3[31] = {
    (u_int)"The Alliance had destroyed ", (u_int)"the ambition of Dong Zhuo.", (u_int)"Still, the Han remained ", (u_int)"powerless as each Lord began ",
    (u_int)"to dream his own dreams of ", (u_int)"conquest and power.", (u_int)" ", (u_int)" ",
    (u_int)"In the year 200, Cao Cao ", (u_int)"defeats Yuan Shao and gains ", (u_int)"control over the central ", (u_int)"plains. Supreme power rests ",
    (u_int)"in his hands and his forces ", (u_int)"grow tremendously.", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao works to bring the ", (u_int)"entire land under his control. ", (u_int)"In 208, he personally leads ", (u_int)"his men south to Jing.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"After years of wandering, Liu ", (u_int)"Bei had finally come to rest ", (u_int)"in Jing. Now he must find a ", (u_int)"way to escape the overwhelming ",
    (u_int)"force soon to reach him...", (u_int)" ", (u_int)"EOF"
};
/* .rodata 148 B */
static const u_int bf_gaiyo40[37] = {
    (u_int)"Cao Cao emerges victorious ", (u_int)"from his battle with the ", (u_int)"vastly larger forces of Yuan ", (u_int)"Shao. His victory makes him ",
    (u_int)"the Lord of the central ", (u_int)"plains.", (u_int)" ", (u_int)" ",
    (u_int)"By the year 208, Cao Cao had ", (u_int)"consolidated his hold over ", (u_int)"most of Northern China.", (u_int)"He turned his attention south.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao easily conquered Jing and ", (u_int)"scattered Liu Bei and his men. ", (u_int)"He then pushed east in an ", (u_int)"attempt to take Yang.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun Quan, ruler of Yang, was ", (u_int)"greatly outnumbered. Still, ", (u_int)"he sent his small but very ", (u_int)"skilled navy out to meet the ",
    (u_int)"forces of Cao Cao.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao must face the Wu navy ", (u_int)"and it's general, Zhou Yu, in ", (u_int)"a battle the likes of which ", (u_int)"he has never fought before...",
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 152 B */
static const u_int bf_gaiyo1[38] = {
    (u_int)"The campaign against the ", (u_int)"Yellow rebels was successful. ", (u_int)"However, the hard won peace ", (u_int)"was short lived. Emperor Ling ",
    (u_int)"died and the land was once ", (u_int)"again plunged into war.", (u_int)" ", (u_int)" ",
    (u_int)"One man clawed his way to the ", (u_int)"top during this time of ", (u_int)"turmoil. His name was Dong ", (u_int)"Zhuo...",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Dong seized control of the ", (u_int)"armies and enlisted as his ", (u_int)"personal bodyguard the fierce ", (u_int)"Lu Bu. Secure in this power, ",
    (u_int)"he began his own despotic ", (u_int)"rule.", (u_int)" ", (u_int)" ",
    (u_int)"Han loyalists determined to ", (u_int)"end the depravity of Dong Zhuo.", (u_int)"They gathered their forces ", (u_int)"into a strong alliance and ",
    (u_int)"chose Yuan Shao to lead them.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"In 191, the two forces met at ", (u_int)"the impregnable Hu Lao Gate. ", (u_int)"The battle to save the Han ", (u_int)"was once again about to ",
    (u_int)"begin...", (u_int)"EOF"
};
/* .rodata 144 B */
static const u_int bf_gaiyo2[36] = {
    (u_int)"The Alliance had destroyed ", (u_int)"the ambition of Dong Zhuo. ", (u_int)"Still, the Han remained ", (u_int)"powerless as each Lord began ",
    (u_int)"to dream his own dreams of ", (u_int)"conquest and power.", (u_int)" ", (u_int)" ",
    (u_int)"War once again brings chaos ", (u_int)"to China. Each Lord pitted his ", (u_int)"ambition and his remaining ", (u_int)"men against all comers. The ",
    (u_int)"warring states period was at ", (u_int)"hand.", (u_int)" ", (u_int)" ",
    (u_int)"Two Lords stood out: Yuan ", (u_int)"Shao, master of the four ", (u_int)"provinces of He Bei, and ", (u_int)"Cao Cao, Guardian of the ",
    (u_int)"Emperor.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"In the year 200, these Great ", (u_int)"Lords faced off at Guan Du. ", (u_int)"Only one would survive to gain ", (u_int)"control of the richest land  ",
    (u_int)"of China.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"The Heavens weep. The Land ", (u_int)"groans. Battle once again is ", (u_int)"joined...", (u_int)"EOF"
};
/* .rodata 120 B */
static const u_int bf_gaiyo3[30] = {
    (u_int)"The Alliance had destroyed ", (u_int)"the ambition of Dong Zhuo.", (u_int)"Still, the Han remained ", (u_int)"powerless as each Lord began ",
    (u_int)"to dream his own dreams of ", (u_int)"conquest and power.", (u_int)" ", (u_int)" ",
    (u_int)"In the year 200, Cao Cao ", (u_int)"defeats Yuan Shao and gains ", (u_int)"control over the central ", (u_int)"plains. Supreme power rests ",
    (u_int)"in his hands and his forces ", (u_int)"grow tremendously.", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao works to bring the ", (u_int)"entire land under his control. ", (u_int)"In 208, he personally leads ", (u_int)"his men south to Jing.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"After years of wandering, Liu ", (u_int)"Bei had finally come to rest ", (u_int)"in Jing. Now he must find a ", (u_int)"way to escape the overwhelming ",
    (u_int)"force soon to reach him...", (u_int)"EOF"
};
/* .rodata 148 B */
static const u_int bf_gaiyo40[37] = {
    (u_int)"Cao Cao emerges victorious ", (u_int)"from his battle with the ", (u_int)"vastly larger forces of Yuan ", (u_int)"Shao. His victory makes him ",
    (u_int)"the Lord of the central ", (u_int)"plains.", (u_int)" ", (u_int)" ",
    (u_int)"By the year 208, Cao Cao had ", (u_int)"consolidated his hold over ", (u_int)"most of Northern China.", (u_int)"He turned his attention south.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao easily conquered Jing and ", (u_int)"scattered Liu Bei and his men. ", (u_int)"He then pushed east in an ", (u_int)"attempt to take Yang.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun Quan, ruler of Yang, was ", (u_int)"greatly outnumbered. Still, ", (u_int)"he sent his small but very ", (u_int)"skilled navy out to meet the ",
    (u_int)"forces of Cao Cao.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao must face the Wu navy ", (u_int)"and it's general, Zhou Yu, in ", (u_int)"a battle the likes of which ", (u_int)"he has never fought before...",
#else
/* .rodata 100 B */
static const u_int bf_gaiyo1[25] = {
    (u_int)"\223\242\224\260\214R\202\314\225\261\223\254\202\311\202\346\202\350\201A\211\251\213\320\202\314\227\220\202\315\210\352\211\236\202\314\225\275\222\350", (u_int)"\202\360\214\251\202\275\201B\202\265\202\251\202\265\201A\202\273\202\314\214\343\202\340\212e\222n\202\305\224\275\227\220\202\252\225p\224\255", (u_int)"\202\265\201A\227\354\222\351\202\314\225\366\214\344\202\340\217d\202\310\202\350\201A\223V\211\272\221\345\227\220\202\314\222\233\202\265\202\315", (u_int)"\202\334\202\267\202\334\202\267\221N\226\276\202\311\202\310\202\301\202\304\202\242\202\301\202\275\201B",
    (u_int)" ", (u_int)"\202\261\202\244\202\265\202\275\215\254\227\220\212\372\202\311\221\344\223\252\202\265\201A\202\273\202\314\225\220\210\320\202\360\202\340\202\301\202\304", (u_int)"\214\240\227\315\202\360\210\254\202\301\202\275\202\314\202\252\223\237\221\354\202\305\202\240\202\301\202\275\201B", (u_int)" ",
    (u_int)" ", (u_int)" ", (u_int)"\223\237\221\354\202\315\217\255\222\351\202\360\227i\202\265\202\304\223s\201E\227\214\227z\202\311\223\374\217\351\202\267\202\351\202\306\201A", (u_int)"\214R\214\240\202\360\217\266\210\254\202\267\202\351\202\306\202\306\202\340\202\311\201A\226\322\217\253\201E\230C\225z\202\360\226\241\225\373",
    (u_int)"\202\311\202\302\202\257\201A\202\273\202\314\213\255\221\345\202\310\214R\216\226\227\315\202\360\224w\214i\202\311\224\361\223\271\202\310", (u_int)"\213\260\225|\220\255\216\241\202\360\215s\202\301\202\275\202\314\202\305\202\240\202\351\201B", (u_int)" ", (u_int)"\223\237\221\354\202\314\226\\\220\255\202\311\225s\226\236\202\360\225\370\202\255\212e\222n\202\314\214Q\227Y\202\315\201A\221\202\221\200",
    (u_int)"\202\314\224\255\202\265\202\275\201u\223\237\221\354\223\242\202\302\202\327\202\265\201v\202\314\236\372\225\266\202\311\211\236\202\246\210\352\220\304", (u_int)"\202\311\213\223\225\272\201A\345\315\217\320\202\360\226\277\216\345\202\306\202\267\202\351\213\255\227\315\202\310\224\275\223\237\221\354\230A\215\207", (u_int)"\214R\202\360\214\213\220\254\202\265\202\275\201B", (u_int)" ",
    (u_int)"\217\211\225\275\223\361\224N\201i\202P\202X\202P\201j\201A\227\274\214R\202\315\227\214\227z\223\214\202\305\221\316\233\263\201B", (u_int)"\214R\216\226\217\343\202\314\227v\217\325\202\305\202\240\202\350\201A\223\357\215U\225s\227\216\202\360\202\244\202\275\202\355\202\352\202\351", (u_int)"\372\366\220\205\212\326\201A\214\325\230S\212\326\202\360\217\204\202\351\214\203\223\254\202\252\201A\215\241\202\334\202\263\202\311\214J\202\350", (u_int)"\215L\202\260\202\347\202\352\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B",
#endif
    (u_int)"EOF"
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 144 B */
static char *const bf_gaiyo41[36] = {
    "L'Alliance a d\262truit", "les ambitions de Dong Zhuo. ", "Mais les Han ne sont ", "toujours pas au pouvoir car ",
    "les seigneurs caressent de ", "de nouveaux r\264ves de", "conqu\264te et de pouvoir.", " ",
    "Cao Cao s'av\263re le plus entreprenant.", "Il soumet l'Empereur, met en", "d\262route Yuan Shao et prend", "le contr\272le de presque tout",
    "le nord de la Chine.", " ", " ", " ",
    "En l'an 208, Cao Cao lance sa", "campagne vers le sud. Il", "s'empare facilement de Jing", "et se dirige ensuite vers Yang",
    "o\270 r\263gne Sun Quan. ", " ", " ", " ",
    "Sun fait appel \261 ses forces", "navales d'\262lite pour repousser", "l'invasion. Ses troupes sont", "largement surpass\262es",
    "en nombre.", " ", " ", " ",
    "Zhou Yu m\263ne la d\262fense.", "La victoire ou la mort ! La", "d\262fense du royaume Wu s'organise...", "EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 144 B */
static char *const bf_gaiyo41[36] = {
    "Die Allianz hat den ehrgeizigen", "Dong Zhuo zerst}rt. Die ", "Han-Dynastie muss jedoch ", "machtlos zusehen, wie einzelne",
    "F|rsten von Eroberungen ", "und Macht tr{umen.", " ", " ",
    "Der Wichtigste dieser Adligen ist", "Cao Cao. Er h{lt den Kaiser in ", "seinem Bann, besiegt Yuan Shao und ", "gewinnt dadurch Kontrolle |ber den ",
    "gr}_ten Teil Nordchinas. ", " ", " ", " ",
    "Im Jahr 208 beginnt Cao Cao ", "seinen S|dfeldzug. Er erobert ", "Jing ohne Probleme und zieht ", "dann weiter gegen Yang, das",
    "Land unter Sun Quan. ", " ", " ", " ",
    "Sun verl{_t sich auf seine Marine-Elitetruppen,", "um die Invasion zur|ckzuweisen. Seine", "Truppen befinden sich jedoch scheinbar", "hoffnungslos in der Unterzahl.",
    " ", " ", " ", " ",
    "Zhou Yu ist Befehlshaber der ", "Verteidiger. Sieg oder Tod. ", "Der Kampf um Wu beginnt...", "EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 144 B */
static char *const bf_gaiyo41[36] = {
    "The Alliance had destroyed ", "the ambition of Dong Zhuo. ", "Still, the Han remained ", "powerless as each Lord began ",
    "to dream his own dreams of ", "conquest and power.", " ", " ",
    "Chief among these was Cao Cao.", "He gains control of the ", "Emperor, defeats Yuan Shao, ", "and wins control over most of ",
    "the North.", " ", " ", " ",
    "In 208, Cao Cao began his ", "southern campaign. He easily ", "gained control of Jing and ", "continued on towards Yang, ",
    "the land ruled by Sun Quan.", " ", " ", " ",
    "Sun called up his elite naval ", "forces to thwart the invasion. ", "However, he was still vastly ", "outnumbered.",
    " ", " ", " ", " ",
    "Zhou Yu commands the defense. ", "Victory or death. The defense ", "of Wu begins...", "EOF"
#else
/* .rodata 84 B */
static char *const bf_gaiyo2[21] = {
    "\214\203\223\254\202\314\226\226\202\311\223\237\221\354\202\360\224j\202\301\202\275\230A\215\207\214R\202\305\202\240\202\301\202\275\202\252\201A", "\202\340\202\315\202\342\214\343\212\277\211\244\222\251\202\315\212\256\221S\202\311\214\240\210\320\202\360\216\270\202\301\202\304\202\242\202\275\201B", "\214Q\227Y\222B\202\315\202\273\202\352\202\274\202\352\202\314\221\345\226]\202\360\213\271\202\311\225\370\202\253\201A\212e\201X\202\314", "\226{\213\222\222n\202\326\202\306\216U\202\301\202\304\202\242\202\301\202\275\201B",
    " ", "\202\251\202\255\202\265\202\304\222\206\215\221\221S\223y\202\315\201A\212e\222n\202\311\212\204\213\222\202\267\202\351\214Q\227Y\202\252", "\223V\211\272\202\314\216\345\223\261\214\240\202\306\202\273\202\352\202\274\202\352\202\314\220\266\202\253\216c\202\350\202\360\202\251\202\257\202\304", "\340\225\227\363\202\310\215R\221\210\202\360\214J\202\350\215L\202\260\202\351\201A\220\355\215\221\227\220\220\242\202\326\202\306\223\313\223\374",
    "\202\265\202\304\202\242\202\301\202\275\202\314\202\305\202\240\202\351\201B", " ", "\214Q\227Y\202\314\222\206\202\305\202\340\224\262\202\253\202\361\217o\202\304\202\242\202\275\202\314\202\252\201A\211\315\226k\216l\217B", "\202\360\211\237\202\263\202\246\202\304\210\352\221\345\220\250\227\315\202\360\214\326\202\301\202\275\345\315\217\320\202\306\201A\223V\216q\202\360",
    "\227i\202\265\202\304\211\315\223\354\202\360\216\350\202\311\202\265\202\304\202\242\202\275\221\202\221\200\202\305\202\240\202\301\202\275\201B", " ", "\211\251\211\315\202\360\211z\202\246\202\304\223\354\211\272\202\267\202\351\345\315\217\320\202\306\214}\202\246\214\202\202\302\221\202\221\200\201B", "\214\232\210\300\214\334\224N\201i\202Q\202O\202O\201j\201A\227\274\227Y\202\315\222\206\214\264\202\314\224e\214\240\202\360",
    "\202\251\202\257\201A\212\257\223n\202\314\222n\202\305\214\203\223\313\202\265\202\275\202\314\202\305\202\240\202\351\201c\201B", " ", "\223V\226S\202\332\202\267\202\314\216\236\202\310\202\350\201B", "\210\352\220\355\202\265\202\304\223V\211\272\222\350\202\334\202\347\202\361\201c\201B",
    "EOF"
#endif
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 144 B */
static const u_int bf_gaiyo41[36] = {
    (u_int)"L'Alliance a d\262truit", (u_int)"les ambitions de Dong Zhuo. ", (u_int)"Mais les Han ne sont ", (u_int)"toujours pas au pouvoir car ",
    (u_int)"les seigneurs caressent de ", (u_int)"de nouveaux r\264ves de", (u_int)"conqu\264te et de pouvoir.", (u_int)" ",
    (u_int)"Cao Cao s'av\263re le plus entreprenant.", (u_int)"Il soumet l'Empereur, met en", (u_int)"d\262route Yuan Shao et prend", (u_int)"le contr\272le de presque tout",
    (u_int)"le nord de la Chine.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"En l'an 208, Cao Cao lance sa", (u_int)"campagne vers le sud. Il", (u_int)"s'empare facilement de Jing", (u_int)"et se dirige ensuite vers Yang",
    (u_int)"o\270 r\263gne Sun Quan. ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun fait appel \261 ses forces", (u_int)"navales d'\262lite pour repousser", (u_int)"l'invasion. Ses troupes sont", (u_int)"largement surpass\262es",
    (u_int)"en nombre.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Zhou Yu m\263ne la d\262fense.", (u_int)"La victoire ou la mort ! La", (u_int)"d\262fense du royaume Wu s'organise...", (u_int)"EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 144 B */
static const u_int bf_gaiyo41[36] = {
    (u_int)"Die Allianz hat den ehrgeizigen", (u_int)"Dong Zhuo zerst}rt. Die ", (u_int)"Han-Dynastie muss jedoch ", (u_int)"machtlos zusehen, wie einzelne",
    (u_int)"F|rsten von Eroberungen ", (u_int)"und Macht tr{umen.", (u_int)" ", (u_int)" ",
    (u_int)"Der Wichtigste dieser Adligen ist", (u_int)"Cao Cao. Er h{lt den Kaiser in ", (u_int)"seinem Bann, besiegt Yuan Shao und ", (u_int)"gewinnt dadurch Kontrolle |ber den ",
    (u_int)"gr}_ten Teil Nordchinas. ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 208 beginnt Cao Cao ", (u_int)"seinen S|dfeldzug. Er erobert ", (u_int)"Jing ohne Probleme und zieht ", (u_int)"dann weiter gegen Yang, das",
    (u_int)"Land unter Sun Quan. ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun verl{_t sich auf seine Marine-Elitetruppen,", (u_int)"um die Invasion zur|ckzuweisen. Seine", (u_int)"Truppen befinden sich jedoch scheinbar", (u_int)"hoffnungslos in der Unterzahl.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Zhou Yu ist Befehlshaber der ", (u_int)"Verteidiger. Sieg oder Tod. ", (u_int)"Der Kampf um Wu beginnt...", (u_int)"EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 144 B */
static const u_int bf_gaiyo41[36] = {
    (u_int)"The Alliance had destroyed ", (u_int)"the ambition of Dong Zhuo. ", (u_int)"Still, the Han remained ", (u_int)"powerless as each Lord began ",
    (u_int)"to dream his own dreams of ", (u_int)"conquest and power.", (u_int)" ", (u_int)" ",
    (u_int)"Chief among these was Cao Cao.", (u_int)"He gains control of the ", (u_int)"Emperor, defeats Yuan Shao, ", (u_int)"and wins control over most of ",
    (u_int)"the North.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"In 208, Cao Cao began his ", (u_int)"southern campaign. He easily ", (u_int)"gained control of Jing and ", (u_int)"continued on towards Yang, ",
    (u_int)"the land ruled by Sun Quan.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun called up his elite naval ", (u_int)"forces to thwart the invasion. ", (u_int)"However, he was still vastly ", (u_int)"outnumbered.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Zhou Yu commands the defense. ", (u_int)"Victory or death. The defense ", (u_int)"of Wu begins...", (u_int)"EOF"
#else
/* .rodata 84 B */
static const u_int bf_gaiyo2[21] = {
    (u_int)"\214\203\223\254\202\314\226\226\202\311\223\237\221\354\202\360\224j\202\301\202\275\230A\215\207\214R\202\305\202\240\202\301\202\275\202\252\201A", (u_int)"\202\340\202\315\202\342\214\343\212\277\211\244\222\251\202\315\212\256\221S\202\311\214\240\210\320\202\360\216\270\202\301\202\304\202\242\202\275\201B", (u_int)"\214Q\227Y\222B\202\315\202\273\202\352\202\274\202\352\202\314\221\345\226]\202\360\213\271\202\311\225\370\202\253\201A\212e\201X\202\314", (u_int)"\226{\213\222\222n\202\326\202\306\216U\202\301\202\304\202\242\202\301\202\275\201B",
    (u_int)" ", (u_int)"\202\251\202\255\202\265\202\304\222\206\215\221\221S\223y\202\315\201A\212e\222n\202\311\212\204\213\222\202\267\202\351\214Q\227Y\202\252", (u_int)"\223V\211\272\202\314\216\345\223\261\214\240\202\306\202\273\202\352\202\274\202\352\202\314\220\266\202\253\216c\202\350\202\360\202\251\202\257\202\304", (u_int)"\340\225\227\363\202\310\215R\221\210\202\360\214J\202\350\215L\202\260\202\351\201A\220\355\215\221\227\220\220\242\202\326\202\306\223\313\223\374",
    (u_int)"\202\265\202\304\202\242\202\301\202\275\202\314\202\305\202\240\202\351\201B", (u_int)" ", (u_int)"\214Q\227Y\202\314\222\206\202\305\202\340\224\262\202\253\202\361\217o\202\304\202\242\202\275\202\314\202\252\201A\211\315\226k\216l\217B", (u_int)"\202\360\211\237\202\263\202\246\202\304\210\352\221\345\220\250\227\315\202\360\214\326\202\301\202\275\345\315\217\320\202\306\201A\223V\216q\202\360",
    (u_int)"\227i\202\265\202\304\211\315\223\354\202\360\216\350\202\311\202\265\202\304\202\242\202\275\221\202\221\200\202\305\202\240\202\301\202\275\201B", (u_int)" ", (u_int)"\211\251\211\315\202\360\211z\202\246\202\304\223\354\211\272\202\267\202\351\345\315\217\320\202\306\214}\202\246\214\202\202\302\221\202\221\200\201B", (u_int)"\214\232\210\300\214\334\224N\201i\202Q\202O\202O\201j\201A\227\274\227Y\202\315\222\206\214\264\202\314\224e\214\240\202\360",
    (u_int)"\202\251\202\257\201A\212\257\223n\202\314\222n\202\305\214\203\223\313\202\265\202\275\202\314\202\305\202\240\202\351\201c\201B", (u_int)" ", (u_int)"\223V\226S\202\332\202\267\202\314\216\236\202\310\202\350\201B", (u_int)"\210\352\220\355\202\265\202\304\223V\211\272\222\350\202\334\202\347\202\361\201c\201B",
    (u_int)"EOF"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 156 B */
static char *const bf_gaiyo5[39] = {
    "Les forces navales de Sun Quan", "infligent \261 Cao Cao une cuisante", "d\262faite. Cao Cao doit m\264me", "renoncer \261 Jing, dont il vient",
    "de s'emparer, alors que ses", "troupes sont repouss\262es vers", "le nord.", " ",
    "Liu Bei est le vrai vainqueur", "de cette bataille. Alors que les", "troupes de Cao sont refoul\262es,", "il prend le contr\272le de Jing, au sud.",
    "Plus tard, il continue sa route vers", "le royaume Shu o\270 il", "consolide ses forces.", " ",
    "En l'an 215, Sun Quan et", "Liu Bei montent une attaque", "conjointe contre Cao Cao. Ils ", "se mettent d'accord pour se diriger",
    "vers le sud ; Sun Quan se chargera", "de He Fei et Liu Bei de Han Zhong.", " ", " ",
    "Sun Quan rassemble cent mille", "mille hommes et prend lui-m\264me", "la t\264te de l'invasion.", " ",
    " ", " ", " ", " ",
    "Au royaume Wei, Cao Cao est", "inform\262 de l'offensive et prend", "la t\264te de son arm\262e pour", "repousser l'invasion. Il jure",
    "qu'il fera payer \261 Sun son", "humiliation \261 Chi Bi...", "EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 156 B */
static char *const bf_gaiyo5[39] = {
    "Die Kriegsmarine von Sun Quan", "bringt Cao Cao eine schwere", "Niederlage bei. Cao Cao zieht sich", "nach Norden zur|ck und muss ",
    "dabei selbst das neugewonnene", "Jing aufgeben. ", " ", " ",
    "Liu Bei tr{gt den gr}_ten Nutzen aus ", "dem Ergebnis dieser Schlacht. Da Cao ", "in den Norden zur|ckgetrieben wird, ", "erlangt er Kontrolle |ber den s|dlichen ",
    "Teil von Jing. Sp{ter zieht er in Shu ein ", "und baut seine Armee weiter auf.", " ", " ",
    "Im Jahr 215 planen Sun Quan und", "Liu Bei einen gemeinsamem Angriff", "auf Cao Cao. Sie einigen sich auf", "einen Nordfeldzug: Sun Quan nach ",
    "He Fei und Liu Bei nach Han Zhong.", " ", " ", " ",
    "Sun Quan sammelt hunderttausend", "Soldaten um sich und beginnt", "die Invasion.", " ",
    " ", " ", " ", " ",
    "Cao Cao erf{hrt in Wei von dem", "Angriff und f|hrt seine Armee ", "pers}nlich gegen die Eindringlinge.", "Er schw}rt sich, Sun die ",
    "schmerzliche Niederlage ", "von Chi Bi heimzuzahlen... ", "EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 156 B */
static char *const bf_gaiyo5[39] = {
    "The naval forces of Sun Quan ", "deal Cao Cao a major defeat. ", "Cao Cao is forced to ", "relinquish even his recently ",
    "won Jing as he is driven back ", "north.", " ", " ",
    "The real benefactor of this ", "battle is Liu Bei. As Cao is ", "driven back, he gains control ", "of southern Jing. He later ",
    "moves to Shu and builds his ", "forces.", " ", " ",
    "In the year 215, Sun Quan and ", "Liu Bei plan a joint attack ", "on Cao Cao. They agree to ", "move north, Sun Quan to He ",
    "Fei and Liu Bei to Han Zhong.", " ", " ", " ",
    "Sun Quan gathers a hundred ", "thousand men, and personally ", "begins the invasion.", " ",
    " ", " ", " ", " ",
    "In Wei, Cao Cao is informed ", "of the attack and personally ", "leads his army to repel the ", "invasion. He swears to repay ",
    "Sun for his humiliating ", "defeat at Chi Bi...", "EOF"
#else
/* .rodata 76 B */
static char *const bf_gaiyo3[19] = {
    "\214\203\223\254\202\314\226\226\202\311\223\237\221\354\202\360\224j\202\301\202\275\230A\215\207\214R\202\305\202\240\202\301\202\275\202\252\201A", "\202\340\202\315\202\342\214\343\212\277\211\244\222\251\202\315\212\256\221S\202\311\214\240\210\320\202\360\216\270\202\301\202\304\202\242\202\275\201B", "\222\206\215\221\221S\223y\202\315\201A\214Q\227Y\202\252\212e\222n\202\311\212\204\213\222\202\267\202\351\220\355\215\221\227\220\220\242", "\202\326\202\306\223\313\223\374\202\267\202\351\201B",
    " ", "\214\232\210\300\214\334\224N\201i\202Q\202O\202O\201j\201A\214Q\227Y\202\314\222\206\202\305\223\361\221\345\220\250\227\315\202\306", "\226\332\202\263\202\352\202\275\345\315\217\320\202\306\221\202\221\200\202\252\201A\222\206\214\264\202\314\224e\214\240\202\360\202\251\202\257\202\304", "\212\257\223n\202\314\222n\202\305\214\203\223\313\201B\217\237\227\230\202\360\216\373\202\337\202\275\221\202\221\200\202\315\224\362\226\364\223I",
    "\202\311\220\250\227\315\202\360\212g\221\345\202\265\201A\223V\211\272\202\314\216\345\223\261\214\240\202\360\210\254\202\301\202\275\201B", " ", "\221\202\221\200\202\315\223V\211\272\223\235\210\352\202\314\224e\213\306\202\360\222B\220\254\202\267\202\351\202\275\202\337\201A\214\232\210\300", "\217\\\216O\224N\201i\202Q\202O\202W\201j\201A\216\251\202\347\221\345\214R\202\360\227\246\202\242\202\304\223\354\211\272\201A",
    "\214t\217B\202\311\214\374\202\257\202\304\220N\215U\202\360\212J\216n\202\265\202\275\201B", " ", "\220\224\224N\212\324\202\314\227\254\227\243\202\314\214\343\201A\214t\217B\202\311\213\222\223_\202\360\215\\\202\246\202\304\202\242\202\275", "\227\253\224\365\202\315\201A\202\261\202\261\202\311\226\242\221\\\227L\202\314\212\353\213@\202\360\214}\202\246\201A\216E\223\236",
    "\202\267\202\351\221\345\214R\220\250\202\251\202\347\202\314\220\342\226]\223I\202\310\221\336\213p\220\355\202\360\227]\213V\202\310\202\255", "\202\263\202\352\202\275\202\314\202\305\202\240\202\351\201c\201B", "EOF"
#endif
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 156 B */
static const u_int bf_gaiyo5[39] = {
    (u_int)"Les forces navales de Sun Quan", (u_int)"infligent \261 Cao Cao une cuisante", (u_int)"d\262faite. Cao Cao doit m\264me", (u_int)"renoncer \261 Jing, dont il vient",
    (u_int)"de s'emparer, alors que ses", (u_int)"troupes sont repouss\262es vers", (u_int)"le nord.", (u_int)" ",
    (u_int)"Liu Bei est le vrai vainqueur", (u_int)"de cette bataille. Alors que les", (u_int)"troupes de Cao sont refoul\262es,", (u_int)"il prend le contr\272le de Jing, au sud.",
    (u_int)"Plus tard, il continue sa route vers", (u_int)"le royaume Shu o\270 il", (u_int)"consolide ses forces.", (u_int)" ",
    (u_int)"En l'an 215, Sun Quan et", (u_int)"Liu Bei montent une attaque", (u_int)"conjointe contre Cao Cao. Ils ", (u_int)"se mettent d'accord pour se diriger",
    (u_int)"vers le sud ; Sun Quan se chargera", (u_int)"de He Fei et Liu Bei de Han Zhong.", (u_int)" ", (u_int)" ",
    (u_int)"Sun Quan rassemble cent mille", (u_int)"mille hommes et prend lui-m\264me", (u_int)"la t\264te de l'invasion.", (u_int)" ",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Au royaume Wei, Cao Cao est", (u_int)"inform\262 de l'offensive et prend", (u_int)"la t\264te de son arm\262e pour", (u_int)"repousser l'invasion. Il jure",
    (u_int)"qu'il fera payer \261 Sun son", (u_int)"humiliation \261 Chi Bi...", (u_int)"EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 156 B */
static const u_int bf_gaiyo5[39] = {
    (u_int)"Die Kriegsmarine von Sun Quan", (u_int)"bringt Cao Cao eine schwere", (u_int)"Niederlage bei. Cao Cao zieht sich", (u_int)"nach Norden zur|ck und muss ",
    (u_int)"dabei selbst das neugewonnene", (u_int)"Jing aufgeben. ", (u_int)" ", (u_int)" ",
    (u_int)"Liu Bei tr{gt den gr}_ten Nutzen aus ", (u_int)"dem Ergebnis dieser Schlacht. Da Cao ", (u_int)"in den Norden zur|ckgetrieben wird, ", (u_int)"erlangt er Kontrolle |ber den s|dlichen ",
    (u_int)"Teil von Jing. Sp{ter zieht er in Shu ein ", (u_int)"und baut seine Armee weiter auf.", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 215 planen Sun Quan und", (u_int)"Liu Bei einen gemeinsamem Angriff", (u_int)"auf Cao Cao. Sie einigen sich auf", (u_int)"einen Nordfeldzug: Sun Quan nach ",
    (u_int)"He Fei und Liu Bei nach Han Zhong.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun Quan sammelt hunderttausend", (u_int)"Soldaten um sich und beginnt", (u_int)"die Invasion.", (u_int)" ",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao erf{hrt in Wei von dem", (u_int)"Angriff und f|hrt seine Armee ", (u_int)"pers}nlich gegen die Eindringlinge.", (u_int)"Er schw}rt sich, Sun die ",
    (u_int)"schmerzliche Niederlage ", (u_int)"von Chi Bi heimzuzahlen... ", (u_int)"EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 156 B */
static const u_int bf_gaiyo5[39] = {
    (u_int)"The naval forces of Sun Quan ", (u_int)"deal Cao Cao a major defeat. ", (u_int)"Cao Cao is forced to ", (u_int)"relinquish even his recently ",
    (u_int)"won Jing as he is driven back ", (u_int)"north.", (u_int)" ", (u_int)" ",
    (u_int)"The real benefactor of this ", (u_int)"battle is Liu Bei. As Cao is ", (u_int)"driven back, he gains control ", (u_int)"of southern Jing. He later ",
    (u_int)"moves to Shu and builds his ", (u_int)"forces.", (u_int)" ", (u_int)" ",
    (u_int)"In the year 215, Sun Quan and ", (u_int)"Liu Bei plan a joint attack ", (u_int)"on Cao Cao. They agree to ", (u_int)"move north, Sun Quan to He ",
    (u_int)"Fei and Liu Bei to Han Zhong.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun Quan gathers a hundred ", (u_int)"thousand men, and personally ", (u_int)"begins the invasion.", (u_int)" ",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"In Wei, Cao Cao is informed ", (u_int)"of the attack and personally ", (u_int)"leads his army to repel the ", (u_int)"invasion. He swears to repay ",
    (u_int)"Sun for his humiliating ", (u_int)"defeat at Chi Bi...", (u_int)"EOF"
#else
/* .rodata 76 B */
static const u_int bf_gaiyo3[19] = {
    (u_int)"\214\203\223\254\202\314\226\226\202\311\223\237\221\354\202\360\224j\202\301\202\275\230A\215\207\214R\202\305\202\240\202\301\202\275\202\252\201A", (u_int)"\202\340\202\315\202\342\214\343\212\277\211\244\222\251\202\315\212\256\221S\202\311\214\240\210\320\202\360\216\270\202\301\202\304\202\242\202\275\201B", (u_int)"\222\206\215\221\221S\223y\202\315\201A\214Q\227Y\202\252\212e\222n\202\311\212\204\213\222\202\267\202\351\220\355\215\221\227\220\220\242", (u_int)"\202\326\202\306\223\313\223\374\202\267\202\351\201B",
    (u_int)" ", (u_int)"\214\232\210\300\214\334\224N\201i\202Q\202O\202O\201j\201A\214Q\227Y\202\314\222\206\202\305\223\361\221\345\220\250\227\315\202\306", (u_int)"\226\332\202\263\202\352\202\275\345\315\217\320\202\306\221\202\221\200\202\252\201A\222\206\214\264\202\314\224e\214\240\202\360\202\251\202\257\202\304", (u_int)"\212\257\223n\202\314\222n\202\305\214\203\223\313\201B\217\237\227\230\202\360\216\373\202\337\202\275\221\202\221\200\202\315\224\362\226\364\223I",
    (u_int)"\202\311\220\250\227\315\202\360\212g\221\345\202\265\201A\223V\211\272\202\314\216\345\223\261\214\240\202\360\210\254\202\301\202\275\201B", (u_int)" ", (u_int)"\221\202\221\200\202\315\223V\211\272\223\235\210\352\202\314\224e\213\306\202\360\222B\220\254\202\267\202\351\202\275\202\337\201A\214\232\210\300", (u_int)"\217\\\216O\224N\201i\202Q\202O\202W\201j\201A\216\251\202\347\221\345\214R\202\360\227\246\202\242\202\304\223\354\211\272\201A",
    (u_int)"\214t\217B\202\311\214\374\202\257\202\304\220N\215U\202\360\212J\216n\202\265\202\275\201B", (u_int)" ", (u_int)"\220\224\224N\212\324\202\314\227\254\227\243\202\314\214\343\201A\214t\217B\202\311\213\222\223_\202\360\215\\\202\246\202\304\202\242\202\275", (u_int)"\227\253\224\365\202\315\201A\202\261\202\261\202\311\226\242\221\\\227L\202\314\212\353\213@\202\360\214}\202\246\201A\216E\223\236",
    (u_int)"\202\267\202\351\221\345\214R\220\250\202\251\202\347\202\314\220\342\226]\223I\202\310\221\336\213p\220\355\202\360\227]\213V\202\310\202\255", (u_int)"\202\263\202\352\202\275\202\314\202\305\202\240\202\351\201c\201B", (u_int)"EOF"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 124 B */
static char *const bf_gaiyo60[31] = {
    "A Chang Ban, Liu Bei \262chappe", "de justesse \261 la mort. ", "Il joint ses forces \261 celles de", "Sun Quan et r\262ussit \261 mettre \261",
    "mal la poursuite de Cao Cao.", "En m\264me temps, il reprend ", "le contr\272le de Jing. La bataille", "de Chi Bi entre dans l'histoire.",
    "Depuis sa base \261 Jing, Liu Bei", "se dirige vers le royaume Shu,", "\261 l'ouest. Avec cette victoire,", "il peut commencer \261 former",
    "le Triangle divin de Zhuge Liang.", " ", " ", " ",
    "Sun s'inqui\263te du pouvoir", "grandissant de Bei. Il s'allie", "\261 Wei et, ensemble, ils", "prennent le contr\272le de Jing.",
    "Furieux, Bei crie vengeance.", " ", " ", " ",
    "En 221, cela fait un an que", "l'arm\262e de Bei assi\263ge le", "ch\274teau de Yi Ling. Les troupes", "sont \262puis\262es et si lasses qu'elles",
    "ne remarquent pas tout de suite", "la contre-attaque de Wu.", "EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 124 B */
static char *const bf_gaiyo60[31] = {
    "In Chang Ban entkommt Liu Bei nur ", "knapp mit seinem Leben. Durch einen ", "Zusammenschluss mit der Armee von Sun Quan ", "kann er die Verfolgertruppen aufreiben, die ",
    "Cao Cao ihm nachgeschickt hat. ", "Gleichzeitig erreicht er dadurch ", "Kontrolle |ber Jing. Dies wird als die", "Schlacht von Chi Bi bezeichnet.",
    "Mit Jing als St|tzpunkt wendet Liu Bei ", "sich westw{rts nach Shu. Nachdem er", "Kontrolle |ber Shu gewonnen hat, ", "kann er endlich das himmlische ",
    "Dreieck von Zhuge Liang angehen.", " ", " ", " ",
    "Sun f|hlt sich jedoch durch die ", "wachsende Machtstellung Beis bedroht.", "Er schlie_t sich mit Wei zusammen, ", "und gemeinsam erobern sie Jing. ",
    "Der w|tende Bei schw}rt Rache.", " ", " ", " ",
    "Im Jahr 221 belagern die Truppen", "von Bei schon seit einem Jahr ", "die Burg Yi Ling. Seine Soldaten", "sind so ersch}pft, dass sie den",
    "Gegenangriff von Wu zun{chst ", "gar nicht wahrnehmen...", "EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 124 B */
static char *const bf_gaiyo60[31] = {
    "At Chang Ban, Liu Bei barely ", "escapes with his life. ", "Joining forces with Sun Quan, ", "he manages to destroy Cao ",
    "Cao's pursuit. At the same ", "time, he regains control of ", "Jing. They call this the ", "Battle of Chi Bi.",
    "With Jing as a base, Liu Bei ", "turns west to Shu. Winning ", "control of Shu, he is finally ", "in a position to begin Zhuge ",
    "Liang's Heavenly Triangle.", " ", " ", " ",
    "However, Sun feels threatened ", "by Bei's growth. He allies ", "with Wei and together they ", "seize control of Jing. A ",
    "furious Bei swears revenge.", " ", " ", " ",
    "By 221, Bei's army had been ", "attacking Yi Ling castle for ", "a year. The men are exhausted ", "and so worn out that at first ",
    "they don't notice Wu's ", "counter-attack...", "EOF"
#else
/* .rodata 96 B */
static char *const bf_gaiyo40[24] = {
    "\221\202\221\200\202\315\201A\212\257\223n\202\305\202\314\220\355\202\242\202\311\202\250\202\242\202\304\210\263\223|\223I\202\310\220\355\227\315", "\215\267\202\360\225\242\202\265\201A\217\237\227\230\202\360\216\373\202\337\202\275\201B\202\261\202\352\202\360\213@\202\311\345\315\217\320\202\314", "\220\250\227\315\202\315\212\242\211\360\201A\221\202\221\200\202\315\222\206\214\264\202\314\224e\216\322\202\306\202\265\202\304\202\314\222n\210\312", "\202\360\212m\202\275\202\351\202\340\202\314\202\311\202\265\202\275\202\314\202\305\202\240\202\351\201B",
    " ", "\214\232\210\300\217\\\216O\224N\201i\202Q\202O\202W\201j\201A\222\206\214\264\202\251\202\347\211\315\226k\202\314\202\331\202\332", "\221S\210\346\202\311\202\334\202\305\220\250\227\315\202\360\212g\202\260\202\275\221\202\221\200\202\315\201A\223V\211\272\223\235\210\352\202\360", "\211\312\202\275\202\267\202\327\202\255\223\354\220\252\202\360\212J\216n\201B\216\251\202\347\221\345\214R\202\360\227\246\202\242\202\304\201A",
    "\214t\217B\202\311\220N\215U\202\265\202\275\201B", " ", "\221\202\221\200\202\315\214t\217B\202\360\346\370\347W\202\265\201A\227\253\224\365\202\360\202\275\202\342\202\267\202\255\217R\216U\202\347", "\202\267\202\306\201A\202\273\202\314\220\250\202\242\202\305\227g\217B\202\334\202\305\202\340\222D\202\355\202\361\202\306\220i\230H\202\360",
    "\223\214\202\311\223]\202\266\202\275\201B", " ", "\227g\217B\202\360\226{\213\222\202\306\202\267\202\351\221\267\214\240\202\315\225\272\227\315\202\311\202\250\202\242\202\304\221\202\221\200\202\311", "\221\345\202\253\202\255\227\362\202\301\202\304\202\242\202\275\202\252\201A\211\307\225\272\202\310\202\252\202\347\202\340\220\270\213\255\202\310",
    "\220\205\214R\202\360\213\354\202\301\202\304\202\261\202\352\202\360\214}\202\246\214\202\202\301\202\275\202\314\202\305\202\240\202\301\202\275\201B", " ", " ", " ",
    "\220\205\220\355\202\311\225s\212\265\202\352\202\310\221\202\221\200\202\315\201A\214\340\202\314\220\205\214R\202\306\201A\202\273\202\314", "\221\215\216i\227\337\212\257\201E\216\374\340\357\202\314\202\275\202\337\202\311\201A\227\\\221z\212O\202\314\213\352\220\355\202\360", "\213\255\202\242\202\347\202\352\202\351\202\261\202\306\202\311\202\310\202\351\202\314\202\305\202\240\202\351\201c\201B", "EOF"
#endif
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 124 B */
static const u_int bf_gaiyo60[31] = {
    (u_int)"A Chang Ban, Liu Bei \262chappe", (u_int)"de justesse \261 la mort. ", (u_int)"Il joint ses forces \261 celles de", (u_int)"Sun Quan et r\262ussit \261 mettre \261",
    (u_int)"mal la poursuite de Cao Cao.", (u_int)"En m\264me temps, il reprend ", (u_int)"le contr\272le de Jing. La bataille", (u_int)"de Chi Bi entre dans l'histoire.",
    (u_int)"Depuis sa base \261 Jing, Liu Bei", (u_int)"se dirige vers le royaume Shu,", (u_int)"\261 l'ouest. Avec cette victoire,", (u_int)"il peut commencer \261 former",
    (u_int)"le Triangle divin de Zhuge Liang.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun s'inqui\263te du pouvoir", (u_int)"grandissant de Bei. Il s'allie", (u_int)"\261 Wei et, ensemble, ils", (u_int)"prennent le contr\272le de Jing.",
    (u_int)"Furieux, Bei crie vengeance.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"En 221, cela fait un an que", (u_int)"l'arm\262e de Bei assi\263ge le", (u_int)"ch\274teau de Yi Ling. Les troupes", (u_int)"sont \262puis\262es et si lasses qu'elles",
    (u_int)"ne remarquent pas tout de suite", (u_int)"la contre-attaque de Wu.", (u_int)"EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 124 B */
static const u_int bf_gaiyo60[31] = {
    (u_int)"In Chang Ban entkommt Liu Bei nur ", (u_int)"knapp mit seinem Leben. Durch einen ", (u_int)"Zusammenschluss mit der Armee von Sun Quan ", (u_int)"kann er die Verfolgertruppen aufreiben, die ",
    (u_int)"Cao Cao ihm nachgeschickt hat. ", (u_int)"Gleichzeitig erreicht er dadurch ", (u_int)"Kontrolle |ber Jing. Dies wird als die", (u_int)"Schlacht von Chi Bi bezeichnet.",
    (u_int)"Mit Jing als St|tzpunkt wendet Liu Bei ", (u_int)"sich westw{rts nach Shu. Nachdem er", (u_int)"Kontrolle |ber Shu gewonnen hat, ", (u_int)"kann er endlich das himmlische ",
    (u_int)"Dreieck von Zhuge Liang angehen.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Sun f|hlt sich jedoch durch die ", (u_int)"wachsende Machtstellung Beis bedroht.", (u_int)"Er schlie_t sich mit Wei zusammen, ", (u_int)"und gemeinsam erobern sie Jing. ",
    (u_int)"Der w|tende Bei schw}rt Rache.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 221 belagern die Truppen", (u_int)"von Bei schon seit einem Jahr ", (u_int)"die Burg Yi Ling. Seine Soldaten", (u_int)"sind so ersch}pft, dass sie den",
    (u_int)"Gegenangriff von Wu zun{chst ", (u_int)"gar nicht wahrnehmen...", (u_int)"EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 124 B */
static const u_int bf_gaiyo60[31] = {
    (u_int)"At Chang Ban, Liu Bei barely ", (u_int)"escapes with his life. ", (u_int)"Joining forces with Sun Quan, ", (u_int)"he manages to destroy Cao ",
    (u_int)"Cao's pursuit. At the same ", (u_int)"time, he regains control of ", (u_int)"Jing. They call this the ", (u_int)"Battle of Chi Bi.",
    (u_int)"With Jing as a base, Liu Bei ", (u_int)"turns west to Shu. Winning ", (u_int)"control of Shu, he is finally ", (u_int)"in a position to begin Zhuge ",
    (u_int)"Liang's Heavenly Triangle.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"However, Sun feels threatened ", (u_int)"by Bei's growth. He allies ", (u_int)"with Wei and together they ", (u_int)"seize control of Jing. A ",
    (u_int)"furious Bei swears revenge.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"By 221, Bei's army had been ", (u_int)"attacking Yi Ling castle for ", (u_int)"a year. The men are exhausted ", (u_int)"and so worn out that at first ",
    (u_int)"they don't notice Wu's ", (u_int)"counter-attack...", (u_int)"EOF"
#else
/* .rodata 96 B */
static const u_int bf_gaiyo40[24] = {
    (u_int)"\221\202\221\200\202\315\201A\212\257\223n\202\305\202\314\220\355\202\242\202\311\202\250\202\242\202\304\210\263\223|\223I\202\310\220\355\227\315", (u_int)"\215\267\202\360\225\242\202\265\201A\217\237\227\230\202\360\216\373\202\337\202\275\201B\202\261\202\352\202\360\213@\202\311\345\315\217\320\202\314", (u_int)"\220\250\227\315\202\315\212\242\211\360\201A\221\202\221\200\202\315\222\206\214\264\202\314\224e\216\322\202\306\202\265\202\304\202\314\222n\210\312", (u_int)"\202\360\212m\202\275\202\351\202\340\202\314\202\311\202\265\202\275\202\314\202\305\202\240\202\351\201B",
    (u_int)" ", (u_int)"\214\232\210\300\217\\\216O\224N\201i\202Q\202O\202W\201j\201A\222\206\214\264\202\251\202\347\211\315\226k\202\314\202\331\202\332", (u_int)"\221S\210\346\202\311\202\334\202\305\220\250\227\315\202\360\212g\202\260\202\275\221\202\221\200\202\315\201A\223V\211\272\223\235\210\352\202\360", (u_int)"\211\312\202\275\202\267\202\327\202\255\223\354\220\252\202\360\212J\216n\201B\216\251\202\347\221\345\214R\202\360\227\246\202\242\202\304\201A",
    (u_int)"\214t\217B\202\311\220N\215U\202\265\202\275\201B", (u_int)" ", (u_int)"\221\202\221\200\202\315\214t\217B\202\360\346\370\347W\202\265\201A\227\253\224\365\202\360\202\275\202\342\202\267\202\255\217R\216U\202\347", (u_int)"\202\267\202\306\201A\202\273\202\314\220\250\202\242\202\305\227g\217B\202\334\202\305\202\340\222D\202\355\202\361\202\306\220i\230H\202\360",
    (u_int)"\223\214\202\311\223]\202\266\202\275\201B", (u_int)" ", (u_int)"\227g\217B\202\360\226{\213\222\202\306\202\267\202\351\221\267\214\240\202\315\225\272\227\315\202\311\202\250\202\242\202\304\221\202\221\200\202\311", (u_int)"\221\345\202\253\202\255\227\362\202\301\202\304\202\242\202\275\202\252\201A\211\307\225\272\202\310\202\252\202\347\202\340\220\270\213\255\202\310",
    (u_int)"\220\205\214R\202\360\213\354\202\301\202\304\202\261\202\352\202\360\214}\202\246\214\202\202\301\202\275\202\314\202\305\202\240\202\301\202\275\201B", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"\220\205\220\355\202\311\225s\212\265\202\352\202\310\221\202\221\200\202\315\201A\214\340\202\314\220\205\214R\202\306\201A\202\273\202\314", (u_int)"\221\215\216i\227\337\212\257\201E\216\374\340\357\202\314\202\275\202\337\202\311\201A\227\\\221z\212O\202\314\213\352\220\355\202\360", (u_int)"\213\255\202\242\202\347\202\352\202\351\202\261\202\306\202\311\202\310\202\351\202\314\202\305\202\240\202\351\201c\201B", (u_int)"EOF"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 112 B */
static char *const bf_gaiyo61[28] = {
    "Sun Quan parvient \261 s'emparer", "de He Fei. Liu Bei crie aussi", "victoire et prend le contr\272le de", "Han Zhong. Les trois royaumes",
    "sont d\262sormais de m\264me taille", "et de m\264me force.", " ", " ",
    "Alors que rien ne les oblige", "encore \261 s'allier contre le puissant", "royaume Wei, les royaumes Shu et", "Wu voient leurs relations se",
    "d\262grader. Une bataille \262clate", "brutalement entre eux...", " ", " ",
    "En l'an 221, Liu Bei prend", "la t\264te d'une grande arm\262e", "\261 l'est du ch\274teau de Yi Ling ", "et installe son camp sur l'une",
    "des rives du Chang Jiang.", "Sun Quan profite de l'obscurit\262", "pour lancer une attaque surprise.", " ",
    "L'avenir des royaumes Wu et Shu ", "est en jeu, la bataille", "commence...", "EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 112 B */
static char *const bf_gaiyo61[28] = {
    "Sun Quan erobert He Fei.", "Liu Bei erobert gleichzeitig", "Han Zhong. Dadurch stehen", "die drei L{nder gleich",
    "in Gr}_e und ", "Kampfkraft. ", " ", " ",
    "Ohne die Bedrohung eines m{chtigen", "Wei verschlechtern sich jedoch die", "Beziehungen zwischen Shu und Wu.", "Pl}tzlich und ohne Warnung ",
    "bricht Krieg zwischen den beiden", "Parteien aus.", " ", " ",
    "Im Jahr 221 f|hrt Liu Bei", "eine gro_e Armee ostw{rts", "gegen die Burg Yi Ling und", "lagert am Chang-Jiang-Fluss. ",
    "Sun Quan plant einen", "^berraschungsangriff unter dem", "Schutz der Dunkelheit.", " ",
    "Die Schlacht beginnt, und ", "die Schicksale von Wu und Shu", "h{ngen in der Waage.", "EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 112 B */
static char *const bf_gaiyo61[28] = {
    "Sun Quan manages to capture ", "He Fei. Liu Bei is also ", "successful in capturing Han ", "Zhong. With this the three ",
    "countries stand equal in size ", "and strength.", " ", " ",
    "However, without the common ", "threat of a powerful Wei to ", "unite them, relations between ", "Shu and Wu sour. Without ",
    "warning, battle erupts ", "between the two.", " ", " ",
    "In the year 221, Liu Bei ", "leads a large force east to ", "Yi Ling Castle and makes his ", "camp beside the Chang Jiang ",
    "river. Sun Quan, under cover ", "of darkness, plans a surprise ", "attack.", " ",
    "With the fates of Wu and Shu ", "hanging in the balance, the ", "battle begins...", "EOF"
#else
/* .rodata 92 B */
static char *const bf_gaiyo41[23] = {
    "\214\203\223\254\202\314\226\226\202\311\223\237\221\354\202\360\224j\202\301\202\275\230A\215\207\214R\202\305\202\240\202\301\202\275\202\252\201A", "\202\340\202\315\202\342\214\343\212\277\211\244\222\251\202\315\212\256\221S\202\311\214\240\210\320\202\360\216\270\202\301\202\304\202\242\202\275\201B", "\222\206\215\221\221S\223y\202\315\201A\214Q\227Y\202\252\212e\222n\202\311\212\204\213\222\202\267\202\351\220\355\215\221\227\220\220\242", "\202\326\202\306\223\313\223\374\202\267\202\351\201B",
    " ", "\202\261\202\314\222\206\202\305\221\344\223\252\202\265\202\304\202\253\202\275\202\314\202\252\221\202\221\200\202\305\202\240\202\351\201B\221\202\221\200", "\202\315\223V\216q\202\360\227i\202\265\201A\223\226\216\236\215\305\221\345\220\250\227\315\202\305\202\240\202\301\202\275\345\315\217\320\202\360", "\224j\202\301\202\304\201A\222\206\214\264\202\251\202\347\211\315\226k\202\314\202\331\202\332\221S\210\346\202\360\216x\224z\211\272\202\306",
    "\202\267\202\351\202\334\202\305\202\311\202\310\202\301\202\304\202\242\202\275\201B", " ", "\214\232\210\300\217\\\216O\224N\201i\202Q\202O\202W\201j\201A\221\202\221\200\202\315\216\251\202\347\221\345\214R\202\360", "\227\246\202\242\202\304\223\354\220\252\202\360\212J\216n\201B\217u\202\255\212\324\202\311\214t\217B\202\360\346\370\347W\202\265\201A",
    "\220\250\202\242\202\311\217\255\202\265\202\314\220\212\202\246\202\340\214\251\202\271\202\312\202\334\202\334\221\267\214\240\202\314\220\250\227\315\214\227", "\202\305\202\240\202\351\227g\217B\202\311\220N\215U\202\265\202\346\202\244\202\306\202\267\202\351\201B", " ", "\221\267\214\240\202\315\220\270\213\255\202\310\220\205\214R\202\360\213\354\202\301\202\304\202\261\202\352\202\311\211\236\202\266\202\351\202\252\201A",
    "\220\224\224{\202\314\225\272\227\315\202\360\227L\202\267\202\351\221\202\221\200\214R\202\306\202\314\220\355\227\315\215\267\202\315\201A", "\226\276\202\347\202\251\202\276\202\301\202\275\201B", " ", " ",
    "\214}\202\246\214\202\202\302\202\315\201A\221\215\216i\227\337\212\257\202\314\216\374\340\357\201B\214\210\216\200\202\314\212o\214\345\202\305", "\214\340\202\314\226\275\211^\202\360\202\251\202\257\202\275\226h\211q\220\355\202\326\202\306\227\325\202\336\201c\201B", "EOF"
#endif
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 112 B */
static const u_int bf_gaiyo61[28] = {
    (u_int)"Sun Quan parvient \261 s'emparer", (u_int)"de He Fei. Liu Bei crie aussi", (u_int)"victoire et prend le contr\272le de", (u_int)"Han Zhong. Les trois royaumes",
    (u_int)"sont d\262sormais de m\264me taille", (u_int)"et de m\264me force.", (u_int)" ", (u_int)" ",
    (u_int)"Alors que rien ne les oblige", (u_int)"encore \261 s'allier contre le puissant", (u_int)"royaume Wei, les royaumes Shu et", (u_int)"Wu voient leurs relations se",
    (u_int)"d\262grader. Une bataille \262clate", (u_int)"brutalement entre eux...", (u_int)" ", (u_int)" ",
    (u_int)"En l'an 221, Liu Bei prend", (u_int)"la t\264te d'une grande arm\262e", (u_int)"\261 l'est du ch\274teau de Yi Ling ", (u_int)"et installe son camp sur l'une",
    (u_int)"des rives du Chang Jiang.", (u_int)"Sun Quan profite de l'obscurit\262", (u_int)"pour lancer une attaque surprise.", (u_int)" ",
    (u_int)"L'avenir des royaumes Wu et Shu ", (u_int)"est en jeu, la bataille", (u_int)"commence...", (u_int)"EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 112 B */
static const u_int bf_gaiyo61[28] = {
    (u_int)"Sun Quan erobert He Fei.", (u_int)"Liu Bei erobert gleichzeitig", (u_int)"Han Zhong. Dadurch stehen", (u_int)"die drei L{nder gleich",
    (u_int)"in Gr}_e und ", (u_int)"Kampfkraft. ", (u_int)" ", (u_int)" ",
    (u_int)"Ohne die Bedrohung eines m{chtigen", (u_int)"Wei verschlechtern sich jedoch die", (u_int)"Beziehungen zwischen Shu und Wu.", (u_int)"Pl}tzlich und ohne Warnung ",
    (u_int)"bricht Krieg zwischen den beiden", (u_int)"Parteien aus.", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 221 f|hrt Liu Bei", (u_int)"eine gro_e Armee ostw{rts", (u_int)"gegen die Burg Yi Ling und", (u_int)"lagert am Chang-Jiang-Fluss. ",
    (u_int)"Sun Quan plant einen", (u_int)"^berraschungsangriff unter dem", (u_int)"Schutz der Dunkelheit.", (u_int)" ",
    (u_int)"Die Schlacht beginnt, und ", (u_int)"die Schicksale von Wu und Shu", (u_int)"h{ngen in der Waage.", (u_int)"EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 112 B */
static const u_int bf_gaiyo61[28] = {
    (u_int)"Sun Quan manages to capture ", (u_int)"He Fei. Liu Bei is also ", (u_int)"successful in capturing Han ", (u_int)"Zhong. With this the three ",
    (u_int)"countries stand equal in size ", (u_int)"and strength.", (u_int)" ", (u_int)" ",
    (u_int)"However, without the common ", (u_int)"threat of a powerful Wei to ", (u_int)"unite them, relations between ", (u_int)"Shu and Wu sour. Without ",
    (u_int)"warning, battle erupts ", (u_int)"between the two.", (u_int)" ", (u_int)" ",
    (u_int)"In the year 221, Liu Bei ", (u_int)"leads a large force east to ", (u_int)"Yi Ling Castle and makes his ", (u_int)"camp beside the Chang Jiang ",
    (u_int)"river. Sun Quan, under cover ", (u_int)"of darkness, plans a surprise ", (u_int)"attack.", (u_int)" ",
    (u_int)"With the fates of Wu and Shu ", (u_int)"hanging in the balance, the ", (u_int)"battle begins...", (u_int)"EOF"
#else
/* .rodata 92 B */
static const u_int bf_gaiyo41[23] = {
    (u_int)"\214\203\223\254\202\314\226\226\202\311\223\237\221\354\202\360\224j\202\301\202\275\230A\215\207\214R\202\305\202\240\202\301\202\275\202\252\201A", (u_int)"\202\340\202\315\202\342\214\343\212\277\211\244\222\251\202\315\212\256\221S\202\311\214\240\210\320\202\360\216\270\202\301\202\304\202\242\202\275\201B", (u_int)"\222\206\215\221\221S\223y\202\315\201A\214Q\227Y\202\252\212e\222n\202\311\212\204\213\222\202\267\202\351\220\355\215\221\227\220\220\242", (u_int)"\202\326\202\306\223\313\223\374\202\267\202\351\201B",
    (u_int)" ", (u_int)"\202\261\202\314\222\206\202\305\221\344\223\252\202\265\202\304\202\253\202\275\202\314\202\252\221\202\221\200\202\305\202\240\202\351\201B\221\202\221\200", (u_int)"\202\315\223V\216q\202\360\227i\202\265\201A\223\226\216\236\215\305\221\345\220\250\227\315\202\305\202\240\202\301\202\275\345\315\217\320\202\360", (u_int)"\224j\202\301\202\304\201A\222\206\214\264\202\251\202\347\211\315\226k\202\314\202\331\202\332\221S\210\346\202\360\216x\224z\211\272\202\306",
    (u_int)"\202\267\202\351\202\334\202\305\202\311\202\310\202\301\202\304\202\242\202\275\201B", (u_int)" ", (u_int)"\214\232\210\300\217\\\216O\224N\201i\202Q\202O\202W\201j\201A\221\202\221\200\202\315\216\251\202\347\221\345\214R\202\360", (u_int)"\227\246\202\242\202\304\223\354\220\252\202\360\212J\216n\201B\217u\202\255\212\324\202\311\214t\217B\202\360\346\370\347W\202\265\201A",
    (u_int)"\220\250\202\242\202\311\217\255\202\265\202\314\220\212\202\246\202\340\214\251\202\271\202\312\202\334\202\334\221\267\214\240\202\314\220\250\227\315\214\227", (u_int)"\202\305\202\240\202\351\227g\217B\202\311\220N\215U\202\265\202\346\202\244\202\306\202\267\202\351\201B", (u_int)" ", (u_int)"\221\267\214\240\202\315\220\270\213\255\202\310\220\205\214R\202\360\213\354\202\301\202\304\202\261\202\352\202\311\211\236\202\266\202\351\202\252\201A",
    (u_int)"\220\224\224{\202\314\225\272\227\315\202\360\227L\202\267\202\351\221\202\221\200\214R\202\306\202\314\220\355\227\315\215\267\202\315\201A", (u_int)"\226\276\202\347\202\251\202\276\202\301\202\275\201B", (u_int)" ", (u_int)" ",
    (u_int)"\214}\202\246\214\202\202\302\202\315\201A\221\215\216i\227\337\212\257\202\314\216\374\340\357\201B\214\210\216\200\202\314\212o\214\345\202\305", (u_int)"\214\340\202\314\226\275\211^\202\360\202\251\202\257\202\275\226h\211q\220\355\202\326\202\306\227\325\202\336\201c\201B", (u_int)"EOF"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 144 B */
static char *const bf_gaiyo70[36] = {
    "Apr\263s avoir remport\262 la bataille", "de Chi Bi, Cao Cao poursuit sa", "conqu\264te des principales cit\262s", "de Wu et de Jian Ye. La totalit\262",
    "du pays lui appartient", "maintenant.", " ", " ",
    "Liu Bei s'enfuit vers l'est,", "en direction du royaume Shu.", "Il en prend le contr\272le et", "soigne ses troupes. Il repart",
    "ensuite s'emparer de Jing.", " ", " ", " ",
    "Apr\263s avoir repris ses forces,", "Liu Bei tente de fr\262quentes", "incursions sur les terres de", "Cao Cao.",
    " ", " ", " ", " ",
    "En 234, Liu Bei, guid\262 par", "Zhuge Liang, se met en route", "avec une arm\262e forte de plus ", "de 100 000 hommes vers les",
    "plaines de Wu Zhang. Cao Cao,", "avec le soutien de Sima Yi,", "intervient pour l'arr\264ter.", " ",
    "Deux brillants strat\263ges, ", "mais une seule issue... Le destin", "de la Chine est sur le point de se jouer", "EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 144 B */
static char *const bf_gaiyo70[36] = {
    "Nach seinem Sieg in der Schlacht", "von Chi Bi erobert Cao Cao ", "die wichtigen St{dte Wu und", "Jian Ye. Der Gro_teil des",
    "Landes liegt jetzt unter", "seiner Kontrolle.", " ", " ",
    "Liu Bei flieht ostw{rts nach Shu. ", "Hier erobert er die die Kontrolle ", "und verst{rkt seine Truppen. ", "Er zieht daraufhin gegen Jing ",
    "und erobert dies ebenfalls. ", " ", " ", " ",
    "Nachdem er seine Position gesichert ", "hat, f|hrt  Liu Bei h{ufige Angriffe ", "gegen L{nder durch, die von Cao Cao", "gehalten werden.",
    " ", " ", " ", " ",
    "Im Jahr 234 zieht Liu Bei unter ", "F|hrung von Zhuge Liang mit ", "einer Armee von 100.000 Soldaten ", "auf die Ebene von Wu Zhang. ",
    "Cao Cao, unterst|tzt von Sima Yi, ", "tritt ihm entgegen. ", " ", " ",
    "Zwei brilliante Strategen und ", "nur ein m}glicher Gewinner. ", "Chinas Schicksal h{ngt in der Waage...", "EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 144 B */
static char *const bf_gaiyo70[36] = {
    "Victorious at the battle of ", "Chi Bi, Cao Cao goes on to ", "take the major cities of Wu ", "and Jian Ye. The majority of ",
    "the land now lies in his ", "control.", " ", " ",
    "Liu Bei flees east to the ", "land of Shu. There he takes ", "control and nurses his ", "strength. He moves to take ",
    "control of Jing as well.", " ", " ", " ",
    "After gathering strength, Liu ", "Bei begins to make frequent ", "forays into the lands held by ", "Cao Cao.",
    " ", " ", " ", " ",
    "In 234, Liu Bei, guided by ", "Zhuge Liang, moves with an ", "army of over 100,000 to the ", "plains of Wu Zhang. Cao Cao, ",
    "backed by Sima Yi, moves to ", "stop him.", " ", " ",
    "Two brilliant strategists, ", "only one outcome. The fate of ", "China is about to be decided...", "EOF"
#else
/* .rodata 100 B */
static char *const bf_gaiyo5[25] = {
    "\221\267\214\240\214R\202\315\201A\211\316\214v\202\360\202\340\202\301\202\304\221\202\221\200\202\314\220\205\214R\202\360\217\304\202\253", "\225\245\202\242\201A\214\202\221\336\202\267\202\351\202\261\202\306\202\311\220\254\214\367\202\265\202\275\201B", "\221\202\221\200\202\315\202\261\202\314\224s\220\355\202\311\202\346\202\301\202\304\201A\223\276\202\275\202\316\202\251\202\350\202\314\214t\217B", "\202\360\202\340\216\270\202\301\202\275\202\314\202\305\202\240\202\301\202\275\201B",
    " ", "\202\261\202\314\217\237\227\230\202\305\215\305\202\340\227\230\202\360\223\276\202\275\202\314\202\315\201A\221\202\221\200\202\360\222\307\214\202", "\202\265\202\304\214t\217B\223\354\225\224\202\360\216\350\202\311\223\374\202\352\202\275\227\253\224\365\202\305\202\240\202\351\201B", "\227\253\224\365\202\315\214\343\202\311\345\206\202\314\222n\202\360\202\340\216\350\202\311\223\374\202\352\201A\202\273\202\314\224\305\220}\202\360",
    "\212g\202\260\202\304\202\242\202\301\202\275\201B", " ", "\214\232\210\300\223\361\217\\\224N\201i\202Q\202P\202T\201j\201A\221\267\214\240\202\315\227\253\224\365\202\346\202\350\213\244\223\257", "\215\354\220\355\202\314\220\\\202\265\223\374\202\352\202\360\216\363\202\257\202\275\201B\202\273\202\352\202\274\202\352\226k\217\343\202\265\202\304",
    "\221\202\221\200\202\360\215U\202\337\201A\221\267\214\240\202\315\215\207\224\354\202\360\201A\227\253\224\365\202\315\212\277\222\206\202\360", "\222D\202\244\202\306\202\242\202\244\202\340\202\314\202\305\202\240\202\351\201B", " ", "\202\261\202\352\202\311\211\236\202\266\202\275\221\267\214\240\202\315\201A\216\251\202\347\217\\\226\234\202\314\225\272\202\360\227\246\202\242\202\304",
    "\215\207\224\354\202\326\202\314\220N\215U\202\360\212J\216n\202\267\202\351\201B", " ", " ", " ",
    "\210\352\225\373\201A\215\207\224\354\221\276\216\347\202\314\222\243\227\311\202\346\202\350\221\267\214\240\220N\223\374\202\314\225\361\202\360", "\216\363\202\257\202\275\221\202\221\200\202\315\201A\225\272\202\360\227\246\202\242\202\304\215\207\224\354\217\351\202\311\223\374\217\351\201B", "\220\324\225\307\202\305\202\314\220\341\220J\202\360\220\213\202\260\202\351\202\327\202\255\201A\221\215\227\315\202\360\202\340\202\301\202\304", "\221\267\214\240\202\360\214}\202\246\214\202\202\302\202\314\202\305\202\240\202\301\202\275\201c\201B",
    "EOF"
#endif
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 144 B */
static const u_int bf_gaiyo70[36] = {
    (u_int)"Apr\263s avoir remport\262 la bataille", (u_int)"de Chi Bi, Cao Cao poursuit sa", (u_int)"conqu\264te des principales cit\262s", (u_int)"de Wu et de Jian Ye. La totalit\262",
    (u_int)"du pays lui appartient", (u_int)"maintenant.", (u_int)" ", (u_int)" ",
    (u_int)"Liu Bei s'enfuit vers l'est,", (u_int)"en direction du royaume Shu.", (u_int)"Il en prend le contr\272le et", (u_int)"soigne ses troupes. Il repart",
    (u_int)"ensuite s'emparer de Jing.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Apr\263s avoir repris ses forces,", (u_int)"Liu Bei tente de fr\262quentes", (u_int)"incursions sur les terres de", (u_int)"Cao Cao.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"En 234, Liu Bei, guid\262 par", (u_int)"Zhuge Liang, se met en route", (u_int)"avec une arm\262e forte de plus ", (u_int)"de 100 000 hommes vers les",
    (u_int)"plaines de Wu Zhang. Cao Cao,", (u_int)"avec le soutien de Sima Yi,", (u_int)"intervient pour l'arr\264ter.", (u_int)" ",
    (u_int)"Deux brillants strat\263ges, ", (u_int)"mais une seule issue... Le destin", (u_int)"de la Chine est sur le point de se jouer", (u_int)"EOF"
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 144 B */
static const u_int bf_gaiyo70[36] = {
    (u_int)"Nach seinem Sieg in der Schlacht", (u_int)"von Chi Bi erobert Cao Cao ", (u_int)"die wichtigen St{dte Wu und", (u_int)"Jian Ye. Der Gro_teil des",
    (u_int)"Landes liegt jetzt unter", (u_int)"seiner Kontrolle.", (u_int)" ", (u_int)" ",
    (u_int)"Liu Bei flieht ostw{rts nach Shu. ", (u_int)"Hier erobert er die die Kontrolle ", (u_int)"und verst{rkt seine Truppen. ", (u_int)"Er zieht daraufhin gegen Jing ",
    (u_int)"und erobert dies ebenfalls. ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Nachdem er seine Position gesichert ", (u_int)"hat, f|hrt  Liu Bei h{ufige Angriffe ", (u_int)"gegen L{nder durch, die von Cao Cao", (u_int)"gehalten werden.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 234 zieht Liu Bei unter ", (u_int)"F|hrung von Zhuge Liang mit ", (u_int)"einer Armee von 100.000 Soldaten ", (u_int)"auf die Ebene von Wu Zhang. ",
    (u_int)"Cao Cao, unterst|tzt von Sima Yi, ", (u_int)"tritt ihm entgegen. ", (u_int)" ", (u_int)" ",
    (u_int)"Zwei brilliante Strategen und ", (u_int)"nur ein m}glicher Gewinner. ", (u_int)"Chinas Schicksal h{ngt in der Waage...", (u_int)"EOF"
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 144 B */
static const u_int bf_gaiyo70[36] = {
    (u_int)"Victorious at the battle of ", (u_int)"Chi Bi, Cao Cao goes on to ", (u_int)"take the major cities of Wu ", (u_int)"and Jian Ye. The majority of ",
    (u_int)"the land now lies in his ", (u_int)"control.", (u_int)" ", (u_int)" ",
    (u_int)"Liu Bei flees east to the ", (u_int)"land of Shu. There he takes ", (u_int)"control and nurses his ", (u_int)"strength. He moves to take ",
    (u_int)"control of Jing as well.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"After gathering strength, Liu ", (u_int)"Bei begins to make frequent ", (u_int)"forays into the lands held by ", (u_int)"Cao Cao.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"In 234, Liu Bei, guided by ", (u_int)"Zhuge Liang, moves with an ", (u_int)"army of over 100,000 to the ", (u_int)"plains of Wu Zhang. Cao Cao, ",
    (u_int)"backed by Sima Yi, moves to ", (u_int)"stop him.", (u_int)" ", (u_int)" ",
    (u_int)"Two brilliant strategists, ", (u_int)"only one outcome. The fate of ", (u_int)"China is about to be decided...", (u_int)"EOF"
#else
/* .rodata 100 B */
static const u_int bf_gaiyo5[25] = {
    (u_int)"\221\267\214\240\214R\202\315\201A\211\316\214v\202\360\202\340\202\301\202\304\221\202\221\200\202\314\220\205\214R\202\360\217\304\202\253", (u_int)"\225\245\202\242\201A\214\202\221\336\202\267\202\351\202\261\202\306\202\311\220\254\214\367\202\265\202\275\201B", (u_int)"\221\202\221\200\202\315\202\261\202\314\224s\220\355\202\311\202\346\202\301\202\304\201A\223\276\202\275\202\316\202\251\202\350\202\314\214t\217B", (u_int)"\202\360\202\340\216\270\202\301\202\275\202\314\202\305\202\240\202\301\202\275\201B",
    (u_int)" ", (u_int)"\202\261\202\314\217\237\227\230\202\305\215\305\202\340\227\230\202\360\223\276\202\275\202\314\202\315\201A\221\202\221\200\202\360\222\307\214\202", (u_int)"\202\265\202\304\214t\217B\223\354\225\224\202\360\216\350\202\311\223\374\202\352\202\275\227\253\224\365\202\305\202\240\202\351\201B", (u_int)"\227\253\224\365\202\315\214\343\202\311\345\206\202\314\222n\202\360\202\340\216\350\202\311\223\374\202\352\201A\202\273\202\314\224\305\220}\202\360",
    (u_int)"\212g\202\260\202\304\202\242\202\301\202\275\201B", (u_int)" ", (u_int)"\214\232\210\300\223\361\217\\\224N\201i\202Q\202P\202T\201j\201A\221\267\214\240\202\315\227\253\224\365\202\346\202\350\213\244\223\257", (u_int)"\215\354\220\355\202\314\220\\\202\265\223\374\202\352\202\360\216\363\202\257\202\275\201B\202\273\202\352\202\274\202\352\226k\217\343\202\265\202\304",
    (u_int)"\221\202\221\200\202\360\215U\202\337\201A\221\267\214\240\202\315\215\207\224\354\202\360\201A\227\253\224\365\202\315\212\277\222\206\202\360", (u_int)"\222D\202\244\202\306\202\242\202\244\202\340\202\314\202\305\202\240\202\351\201B", (u_int)" ", (u_int)"\202\261\202\352\202\311\211\236\202\266\202\275\221\267\214\240\202\315\201A\216\251\202\347\217\\\226\234\202\314\225\272\202\360\227\246\202\242\202\304",
    (u_int)"\215\207\224\354\202\326\202\314\220N\215U\202\360\212J\216n\202\267\202\351\201B", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"\210\352\225\373\201A\215\207\224\354\221\276\216\347\202\314\222\243\227\311\202\346\202\350\221\267\214\240\220N\223\374\202\314\225\361\202\360", (u_int)"\216\363\202\257\202\275\221\202\221\200\202\315\201A\225\272\202\360\227\246\202\242\202\304\215\207\224\354\217\351\202\311\223\374\217\351\201B", (u_int)"\220\324\225\307\202\305\202\314\220\341\220J\202\360\220\213\202\260\202\351\202\327\202\255\201A\221\215\227\315\202\360\202\340\202\301\202\304", (u_int)"\221\267\214\240\202\360\214}\202\246\214\202\202\302\202\314\202\305\202\240\202\301\202\275\201c\201B",
    (u_int)"EOF"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION == DW2_REGION_FR
/* .rodata 180 B */
static char *const bf_gaiyo71[45] = {
    "Liu Bei parvient \261 battre les forces", "de Sun Quan \261 Yi Ling et \261 ", "reprendre Jing. Il poursuit sur", "sa lanc\262e pour conqu\262rir tout",
    "le royaume Wu. Il ne reste plus", "que deux forces en pr\262sence.", " ", " ",
    "En 227, Bei lance une offensive", "contre le tra\266tre qui a d\262truit", "les Han, Cao Cao et le royaume", "Wei.",
    " ", " ", " ", " ",
    "La brillante strat\262gie", "offensive de Zhuge Liang du", "royaume Shu est contrecarr\262e", "par le plan d\262fensif habile de",
    "Sima Yi du royaume Wei.", "Ni l'un ni l'autre ne peuvent", "garder l'avantage longtemps.", " ",
    "En 234, Liu Bei intervient", "pour d\262nouer la situation. Sur ", "les conseils de Zhuge Liang,", "il entra\266ne ses troupes vers",
    "les plaines de Wu Zhang.", " ", " ", " ",
    "Cao Cao intervient \261 nouveau", "pour arr\264ter l'avance de Liu", "Bei. Il se dirige avec Sima Yi", "vers Wu Zhang.",
    " ", " ", " ", " ",
    "Deux arm\262es, deux brillants", "strat\263ges, mais une seule issue...", "Le destin de la Chine est sur le", "le point de se jouer...",
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 180 B */
static char *const bf_gaiyo71[45] = {
    "Liu Bei besiegt Sun Quans ", "Armee bei Yi Ling und erobert", "Jing zur|ck. Daraufhin erobert ", "er ebenfalls das gesamte Wu.",
    "Jetzt gibt es nur noch zwei ", "M{chte im Land. ", " ", " ",
    "Im Jahr 227 beginnt Bei einen ", "Feldzug gegen den Verr{ter, ", "der die Han-Dynastie zerst}rt hat,", "Cao Cao und seine Wei.",
    " ", " ", " ", " ",
    "Die brillianten Offensivstrategien von ", "Zhuge Liang f|r die Shus werden ", "jedoch durch hervorragende defensive ", "Planung von Sima Yi f|r die Wei ",
    "gekontert. Keiner kann f|r l{ngere Zeit ", "die Oberhand gewinnen.", " ", " ",
    "Im Jahr 234 versucht Liu Bei,", "den Gleichstand zu durchbrechen.", "Auf den Rat von Zhuge f|hrt", "er seine Truppen auf die",
    "Wu-Zhang-Ebene.", " ", " ", " ",
    "Cao Cao versucht erneut, ", "Liu Beis Vorsto_ zu begegnen.  ", "Er begibt sich mit Sima Yi ", "nach Wu Zhang.",
    " ", " ", " ", " ",
    "Zwei brilliante Strategen", "und nur ein m}glicher ", "Gewinner. Chinas Schicksal ", "h{ngt in der Waage...",
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 180 B */
static char *const bf_gaiyo71[45] = {
    "Liu Bei manages to defeat the ", "forces of Sun Quan at Yi Ling ", "and retake Jing. He goes on ", "to take all of Wu. Now there ",
    "are only two forces in the ", "land.", " ", " ",
    "In 227, Bei begins a campaign ", "against the traitor who ", "destroyed the Han, Cao Cao ", "and his Wei.",
    " ", " ", " ", " ",
    "However, the brilliant ", "offensive strategies of Shu's ", "Zhuge Liang are countered by ", "the superb defensive planning ",
    "of Wei's Sima Yi. Neither can ", "hold an advantage for very long.", " ", " ",
    "In 234, Liu Bei moves to ", "break the deadlock. Following ", "Zhuge's advice, he moves his ", "forces to the plains of Wu ",
    "Zhang.", " ", " ", " ",
    "Cao Cao moves once again to ", "stop Liu Bei's advance. He ", "heads with Sima Yi to Wu ", "Zhang.",
    " ", " ", " ", " ",
    "Two armies, two brilliant ", "strategists, only one outcome. ", "The fate of China is about to ", "be decided...",
#else
/* .rodata 100 B */
static char *const bf_gaiyo60[25] = {
    "\222\267\215\342\202\311\202\304\201A\227\253\224\365\202\315\220h\202\255\202\340\214\325\214\373\202\360\223\246\202\352\202\275\201B", " ", "\202\310\202\250\202\340\222\307\202\242\202\267\202\252\202\351\221\202\221\200\214R\202\311\221\316\202\265\201A\227\253\224\365\202\315\221\267\214\240", "\202\306\214\213\202\361\202\305\202\261\202\352\202\360\214\202\221\336\202\267\202\351\201B\223\257\216\236\202\311\214t\217B\223\354\225\224\202\360",
    "\222D\212\322\202\267\202\351\202\261\202\306\202\311\202\340\220\254\214\367\202\265\202\275\202\314\202\305\202\240\202\301\202\275\201B", "\220\242\202\311\214\276\202\244\201u\220\324\225\307\202\314\220\355\202\242\201v\202\305\202\240\202\351\201B", " ", " ",
    " ", " ", "\212\356\224\325\202\306\202\265\202\304\226L\202\251\202\310\214t\217B\202\360\216\350\202\311\223\374\202\352\202\275\227\253\224\365\202\315\201A", "\214\232\210\300\217\\\213\343\224N\201i\202Q\202P\202X\201j\201A\202\263\202\347\202\311\345\206\202\314\222n\202\360\223\276\202\304",
    "\224\305\220}\202\360\212g\221\345\201B\217\224\212\213\227\272\202\314\201u\223V\211\272\216O\225\252\202\314\214v\201v\202\314", "\216\300\214\273\202\311\214\374\202\257\202\304\222\205\216\300\202\311\220i\202\361\202\305\202\242\202\275\201B", " ", "\202\265\202\251\202\265\201A\212g\221\345\202\267\202\351\227\253\224\365\202\360\213\272\210\320\202\311\212\264\202\266\202\275\214\340\202\315\201A",
    "\351\260\202\306\214\213\202\361\202\305\214t\217B\202\360\213\262\214\202\202\265\201A\202\261\202\352\202\360\222D\216\346\202\267\202\351\201B", "\214\203\223{\202\265\202\275\227\253\224\365\202\315\201A\225\361\225\234\202\306\214t\217B\222D\212\322\202\360\214\210\210\323\202\265\201A", "\221\345\214R\202\360\202\340\202\301\202\304\223\214\220i\202\360\212J\216n\202\265\202\275\202\314\202\305\202\240\202\301\202\275\201B", " ",
    "\217\315\225\220\214\263\224N\201i\202Q\202Q\202P\201j\201A\227\253\224\365\214R\202\252\210\316\227\313\217\351\202\311\224\227\202\350", "\222\267\215]\211\210\202\242\202\311\225z\220w\202\265\202\304\202\251\202\347\202P\224N\202\252\214o\202\301\202\304\202\242\202\275\201B", "\222\267\202\242\221\330\220w\202\311\202\346\202\351\224\346\230J\202\315\220[\202\251\202\301\202\275\201B\214\340\202\314\214R\220\250\202\252", "\210\305\202\311\217\346\202\266\202\304\224E\202\321\212\361\202\351\202\314\202\311\213C\225t\202\251\202\312\202\331\202\307\201c\201B",
    "EOF"
};
/* .rodata 72 B */
static char *const bf_gaiyo61[18] = {
    "\221\267\214\240\202\315\201A\222\243\227\311\202\314\213@\223\256\225\224\221\340\202\311\216\350\202\360\217\304\202\253\202\310\202\252\202\347\202\340", "\215\207\224\354\202\360\227\216\202\306\202\267\202\261\202\306\202\311\220\254\214\367\202\267\202\351\201B\210\352\225\373\201A\227\253\224\365\202\340", "\202\334\202\275\212\277\222\206\202\314\222D\216\346\202\311\220\254\214\367\201B\202\306\202\340\202\311\226k\225\373\202\326\202\306\214R\202\360", "\220i\202\337\201A\221\202\221\200\220\250\227\315\202\360\213\354\222\200\202\265\202\304\202\242\202\301\202\275\201B",
    " ", "\202\265\202\251\202\265\201A\214\340\345\206\202\252\212g\221\345\202\267\202\351\202\311\217]\202\301\202\304\227\274\216\322\202\314\226\200\216C", "\202\315\215\202\202\334\202\350\201A\202\302\202\242\202\311\202\315\214t\217B\202\314\227\314\227L\202\360\217\204\202\301\202\304\212\326\214W", "\202\252\214\210\227\364\201B\221S\226\312\221\316\214\210\202\360\224\227\202\347\202\352\202\351\202\334\202\305\202\311\216\212\202\301\202\275\202\314",
    "\202\305\202\240\202\301\202\275\201B", " ", "\217\315\225\220\214\263\224N\201i\202Q\202Q\202P\201j\201A\227\253\224\365\214R\202\315\221\345\214R\202\360\227\246\202\242\202\304", "\223\214\220i\201A\210\316\227\313\217\351\202\360\227\325\202\361\202\305\222\267\215]\211\210\202\242\202\311\225z\220w\202\267\202\351\201B",
    "\221\316\202\267\202\351\221\267\214\240\214R\202\315\201A\345\206\214R\202\314\225s\210\323\202\360\223\313\202\255\202\327\202\255\210\305\202\311", "\217\346\202\266\202\304\212\357\217P\225\224\221\340\202\360\213\337\202\303\202\257\202\304\202\242\202\275\201B", " ", "\214\340\345\206\202\314\221\266\226S\202\360\223q\202\265\202\275\220\355\202\242\202\314\211\316\212W\202\315\201A\215\241\202\334\202\263\202\311",
    "\220\330\202\347\202\352\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B", "EOF"
};
/* .rodata 92 B */
static char *const bf_gaiyo70[23] = {
    "\220\324\225\307\202\311\202\304\221\267\214\240\202\314\214R\220\250\202\360\221\305\202\277\224j\202\301\202\275\221\202\221\200\214R\202\315\201A", "\202\273\202\314\202\334\202\334\214\340\223s\201E\214\232\213\306\202\360\212\327\227\216\202\271\202\265\202\337\202\351\201B\210\310\214\343\201A", "\217\231\201X\202\311\214\340\220\250\227\315\202\360\225\271\223\333\202\265\202\304\202\242\202\253\201A\223V\211\272\202\314\221\345\224\274\202\360", "\216\350\222\206\202\311\216\373\202\337\202\275\202\314\202\305\202\240\202\301\202\275\201B",
    " ", "\210\352\225\373\201A\216c\202\351\220\250\227\315\202\314\227\253\224\365\202\315\201A\221\202\221\200\202\252\214\340\202\314\225\275\222\350\202\311", "\226\332\202\360\214\374\202\257\202\304\202\242\202\351\214\204\202\311\345\206\202\314\222n\202\360\216\350\202\311\223\374\202\352\201A\213N\216\200", "\211\361\220\266\202\360\211\312\202\275\202\267\202\306\201A\202\263\202\347\202\311\214t\217B\225\373\226\312\202\314\221O\220\374\212\356\222n",
    "\201E\236\346\217\351\202\334\202\305\202\340\220\250\202\242\202\360\212g\202\260\202\275\201B", " ", "\222\205\216\300\202\311\227\315\202\360\222~\202\246\202\304\202\242\202\301\202\275\227\253\224\365\202\315\201A\202\342\202\252\202\304\212\277\216\272", "\202\360\220N\202\265\202\275\215\221\221\257\202\360\223\242\226\305\202\267\202\351\202\306\202\242\202\244\221\345\213`\202\360\214f\202\260\201A",
    "\351\260\202\311\221\316\202\265\202\304\202\275\202\321\202\275\202\321\220N\215U\202\267\202\351\202\334\202\305\202\311\202\310\202\351\201B", " ", "\214\232\213\273\217\\\223\361\224N\201i\202Q\202R\202S\201j\201A\227\253\224\365\202\315\217\224\212\213\227\272\202\314\214\243\215\364", "\202\360\227e\202\352\217\\\226\234\202\314\225\272\202\360\227\246\202\242\202\304\214\334\217\344\214\264\202\311\225z\220w\202\265\202\275\201B",
    "\202\261\202\352\202\311\221\316\202\265\202\304\221\202\221\200\202\315\201A\237\200\211\272\215\305\215\202\202\314\222m\217\253\201E\216i\224n", "\234\362\202\360\224\272\202\242\221\345\214R\202\360\227\246\202\242\202\304\214}\202\246\214\202\202\302\201B", " ", " ",
    "\351\260\345\206\202\252\201A\202\273\202\265\202\304\223\361\220l\202\314\212\357\215\313\202\252\201A\202\261\202\261\202\311\216\223\227Y\202\360", "\214\210\202\265\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B", "EOF"
};
/* .rodata 100 B */
static char *const bf_gaiyo71[25] = {
    "\227\253\224\365\214R\202\315\201A\210\316\227\313\202\305\221\267\214\240\214R\202\360\224j\202\350\214t\217B\202\360\222D\212\322\201B", "\202\263\202\347\202\311\223\214\220i\202\360\221\261\202\257\202\304\201A\214\340\202\360\225\271\223\333\202\265\202\304\202\242\202\301\202\275\201B", "\202\261\202\261\202\311\223V\211\272\202\315\223\361\225\252\202\263\202\352\202\275\202\314\202\305\202\240\202\351\201B", " ",
    "\214\232\213\273\214\334\224N\201i\202Q\202Q\202V\201j\201A\345\206\202\315\226k\224\260\202\360\212J\216n\202\267\202\351\201B", "\212\277\216\272\202\360\220N\202\265\202\275\221\257\215\221\201E\351\260\202\360\223\242\226\305\202\271\202\361\202\306\201A\221\345\213`\202\360", "\214f\202\260\202\304\202\302\202\242\202\311\223\256\202\253\216n\202\337\202\275\201B", " ",
    " ", " ", "\202\265\202\251\202\265\201A\227\274\227Y\214\335\202\242\202\311\217\367\202\347\202\270\201B\217\224\212\213\227\272\202\252\220\224\223x\202\311", "\202\355\202\275\202\350\211\223\220\252\202\360\216\216\202\335\202\351\202\252\201A\351\260\202\314\222m\217\253\201E\216i\224n\234\362\202\311",
    "\221j\202\334\202\352\220\355\213\265\202\315\210\352\220i\210\352\221\336\201B\202\310\202\251\202\310\202\251\211\371\220[\202\255\202\334\202\305", "\202\315\220H\202\242\215\236\202\336\202\261\202\306\202\252\202\305\202\253\202\310\202\251\202\301\202\275\201B", " ", "\214\232\213\273\217\\\223\361\224N\201i\202Q\202R\202S\201j\201A\227\253\224\365\202\315\344P\222\205\202\265\202\275\217\363\213\265",
    "\202\360\221\305\224j\202\267\202\327\202\255\201A\217\224\212\213\227\272\202\314\221\345\222_\202\310\215\364\202\360\215\314\202\301\202\275\201B", "\214\257\221j\202\305\222m\202\347\202\352\202\351\220`\227\344\216R\226\254\202\360\211z\202\246\201A\222\267\210\300\202\314\224w\214\343", "\202\311\202\240\202\351\214\334\217\344\214\264\202\311\213\222\223_\202\360\222z\202\261\202\244\202\306\202\242\202\244\202\314\202\276\201B", " ",
    "\221\202\221\200\202\315\201A\345\206\202\314\211\223\220\252\214R\202\360\202\261\202\352\202\334\202\305\212\364\223x\202\306\202\310\202\255\221\336", "\202\257\202\304\202\242\202\351\216i\224n\234\362\202\360\224\272\202\242\201A\214\334\217\344\214\264\202\311\214}\202\246\214\202\202\302\201B", "\351\260\345\206\202\314\201A\202\273\202\265\202\304\223\361\220l\202\314\212\357\215\313\202\314\216\223\227Y\202\252\201A\202\261\202\261\202\311", "\214\210\202\265\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B",
#endif
    "EOF"
};
#else
#if DW2_REGION == DW2_REGION_FR
/* .rodata 180 B */
static const u_int bf_gaiyo71[45] = {
    (u_int)"Liu Bei parvient \261 battre les forces", (u_int)"de Sun Quan \261 Yi Ling et \261 ", (u_int)"reprendre Jing. Il poursuit sur", (u_int)"sa lanc\262e pour conqu\262rir tout",
    (u_int)"le royaume Wu. Il ne reste plus", (u_int)"que deux forces en pr\262sence.", (u_int)" ", (u_int)" ",
    (u_int)"En 227, Bei lance une offensive", (u_int)"contre le tra\266tre qui a d\262truit", (u_int)"les Han, Cao Cao et le royaume", (u_int)"Wei.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"La brillante strat\262gie", (u_int)"offensive de Zhuge Liang du", (u_int)"royaume Shu est contrecarr\262e", (u_int)"par le plan d\262fensif habile de",
    (u_int)"Sima Yi du royaume Wei.", (u_int)"Ni l'un ni l'autre ne peuvent", (u_int)"garder l'avantage longtemps.", (u_int)" ",
    (u_int)"En 234, Liu Bei intervient", (u_int)"pour d\262nouer la situation. Sur ", (u_int)"les conseils de Zhuge Liang,", (u_int)"il entra\266ne ses troupes vers",
    (u_int)"les plaines de Wu Zhang.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao intervient \261 nouveau", (u_int)"pour arr\264ter l'avance de Liu", (u_int)"Bei. Il se dirige avec Sima Yi", (u_int)"vers Wu Zhang.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Deux arm\262es, deux brillants", (u_int)"strat\263ges, mais une seule issue...", (u_int)"Le destin de la Chine est sur le", (u_int)"le point de se jouer...",
#elif DW2_REGION == DW2_REGION_DE
/* .rodata 180 B */
static const u_int bf_gaiyo71[45] = {
    (u_int)"Liu Bei besiegt Sun Quans ", (u_int)"Armee bei Yi Ling und erobert", (u_int)"Jing zur|ck. Daraufhin erobert ", (u_int)"er ebenfalls das gesamte Wu.",
    (u_int)"Jetzt gibt es nur noch zwei ", (u_int)"M{chte im Land. ", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 227 beginnt Bei einen ", (u_int)"Feldzug gegen den Verr{ter, ", (u_int)"der die Han-Dynastie zerst}rt hat,", (u_int)"Cao Cao und seine Wei.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Die brillianten Offensivstrategien von ", (u_int)"Zhuge Liang f|r die Shus werden ", (u_int)"jedoch durch hervorragende defensive ", (u_int)"Planung von Sima Yi f|r die Wei ",
    (u_int)"gekontert. Keiner kann f|r l{ngere Zeit ", (u_int)"die Oberhand gewinnen.", (u_int)" ", (u_int)" ",
    (u_int)"Im Jahr 234 versucht Liu Bei,", (u_int)"den Gleichstand zu durchbrechen.", (u_int)"Auf den Rat von Zhuge f|hrt", (u_int)"er seine Truppen auf die",
    (u_int)"Wu-Zhang-Ebene.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao versucht erneut, ", (u_int)"Liu Beis Vorsto_ zu begegnen.  ", (u_int)"Er begibt sich mit Sima Yi ", (u_int)"nach Wu Zhang.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Zwei brilliante Strategen", (u_int)"und nur ein m}glicher ", (u_int)"Gewinner. Chinas Schicksal ", (u_int)"h{ngt in der Waage...",
#elif DW2_REGION >= DW2_REGION_US
/* .rodata 180 B */
static const u_int bf_gaiyo71[45] = {
    (u_int)"Liu Bei manages to defeat the ", (u_int)"forces of Sun Quan at Yi Ling ", (u_int)"and retake Jing. He goes on ", (u_int)"to take all of Wu. Now there ",
    (u_int)"are only two forces in the ", (u_int)"land.", (u_int)" ", (u_int)" ",
    (u_int)"In 227, Bei begins a campaign ", (u_int)"against the traitor who ", (u_int)"destroyed the Han, Cao Cao ", (u_int)"and his Wei.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"However, the brilliant ", (u_int)"offensive strategies of Shu's ", (u_int)"Zhuge Liang are countered by ", (u_int)"the superb defensive planning ",
    (u_int)"of Wei's Sima Yi. Neither can ", (u_int)"hold an advantage for very long.", (u_int)" ", (u_int)" ",
    (u_int)"In 234, Liu Bei moves to ", (u_int)"break the deadlock. Following ", (u_int)"Zhuge's advice, he moves his ", (u_int)"forces to the plains of Wu ",
    (u_int)"Zhang.", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Cao Cao moves once again to ", (u_int)"stop Liu Bei's advance. He ", (u_int)"heads with Sima Yi to Wu ", (u_int)"Zhang.",
    (u_int)" ", (u_int)" ", (u_int)" ", (u_int)" ",
    (u_int)"Two armies, two brilliant ", (u_int)"strategists, only one outcome. ", (u_int)"The fate of China is about to ", (u_int)"be decided...",
#else
/* .rodata 100 B */
static const u_int bf_gaiyo60[25] = {
    (u_int)"\222\267\215\342\202\311\202\304\201A\227\253\224\365\202\315\220h\202\255\202\340\214\325\214\373\202\360\223\246\202\352\202\275\201B", (u_int)" ", (u_int)"\202\310\202\250\202\340\222\307\202\242\202\267\202\252\202\351\221\202\221\200\214R\202\311\221\316\202\265\201A\227\253\224\365\202\315\221\267\214\240", (u_int)"\202\306\214\213\202\361\202\305\202\261\202\352\202\360\214\202\221\336\202\267\202\351\201B\223\257\216\236\202\311\214t\217B\223\354\225\224\202\360",
    (u_int)"\222D\212\322\202\267\202\351\202\261\202\306\202\311\202\340\220\254\214\367\202\265\202\275\202\314\202\305\202\240\202\301\202\275\201B", (u_int)"\220\242\202\311\214\276\202\244\201u\220\324\225\307\202\314\220\355\202\242\201v\202\305\202\240\202\351\201B", (u_int)" ", (u_int)" ",
    (u_int)" ", (u_int)" ", (u_int)"\212\356\224\325\202\306\202\265\202\304\226L\202\251\202\310\214t\217B\202\360\216\350\202\311\223\374\202\352\202\275\227\253\224\365\202\315\201A", (u_int)"\214\232\210\300\217\\\213\343\224N\201i\202Q\202P\202X\201j\201A\202\263\202\347\202\311\345\206\202\314\222n\202\360\223\276\202\304",
    (u_int)"\224\305\220}\202\360\212g\221\345\201B\217\224\212\213\227\272\202\314\201u\223V\211\272\216O\225\252\202\314\214v\201v\202\314", (u_int)"\216\300\214\273\202\311\214\374\202\257\202\304\222\205\216\300\202\311\220i\202\361\202\305\202\242\202\275\201B", (u_int)" ", (u_int)"\202\265\202\251\202\265\201A\212g\221\345\202\267\202\351\227\253\224\365\202\360\213\272\210\320\202\311\212\264\202\266\202\275\214\340\202\315\201A",
    (u_int)"\351\260\202\306\214\213\202\361\202\305\214t\217B\202\360\213\262\214\202\202\265\201A\202\261\202\352\202\360\222D\216\346\202\267\202\351\201B", (u_int)"\214\203\223{\202\265\202\275\227\253\224\365\202\315\201A\225\361\225\234\202\306\214t\217B\222D\212\322\202\360\214\210\210\323\202\265\201A", (u_int)"\221\345\214R\202\360\202\340\202\301\202\304\223\214\220i\202\360\212J\216n\202\265\202\275\202\314\202\305\202\240\202\301\202\275\201B", (u_int)" ",
    (u_int)"\217\315\225\220\214\263\224N\201i\202Q\202Q\202P\201j\201A\227\253\224\365\214R\202\252\210\316\227\313\217\351\202\311\224\227\202\350", (u_int)"\222\267\215]\211\210\202\242\202\311\225z\220w\202\265\202\304\202\251\202\347\202P\224N\202\252\214o\202\301\202\304\202\242\202\275\201B", (u_int)"\222\267\202\242\221\330\220w\202\311\202\346\202\351\224\346\230J\202\315\220[\202\251\202\301\202\275\201B\214\340\202\314\214R\220\250\202\252", (u_int)"\210\305\202\311\217\346\202\266\202\304\224E\202\321\212\361\202\351\202\314\202\311\213C\225t\202\251\202\312\202\331\202\307\201c\201B",
    (u_int)"EOF"
};
/* .rodata 72 B */
static const u_int bf_gaiyo61[18] = {
    (u_int)"\221\267\214\240\202\315\201A\222\243\227\311\202\314\213@\223\256\225\224\221\340\202\311\216\350\202\360\217\304\202\253\202\310\202\252\202\347\202\340", (u_int)"\215\207\224\354\202\360\227\216\202\306\202\267\202\261\202\306\202\311\220\254\214\367\202\267\202\351\201B\210\352\225\373\201A\227\253\224\365\202\340", (u_int)"\202\334\202\275\212\277\222\206\202\314\222D\216\346\202\311\220\254\214\367\201B\202\306\202\340\202\311\226k\225\373\202\326\202\306\214R\202\360", (u_int)"\220i\202\337\201A\221\202\221\200\220\250\227\315\202\360\213\354\222\200\202\265\202\304\202\242\202\301\202\275\201B",
    (u_int)" ", (u_int)"\202\265\202\251\202\265\201A\214\340\345\206\202\252\212g\221\345\202\267\202\351\202\311\217]\202\301\202\304\227\274\216\322\202\314\226\200\216C", (u_int)"\202\315\215\202\202\334\202\350\201A\202\302\202\242\202\311\202\315\214t\217B\202\314\227\314\227L\202\360\217\204\202\301\202\304\212\326\214W", (u_int)"\202\252\214\210\227\364\201B\221S\226\312\221\316\214\210\202\360\224\227\202\347\202\352\202\351\202\334\202\305\202\311\216\212\202\301\202\275\202\314",
    (u_int)"\202\305\202\240\202\301\202\275\201B", (u_int)" ", (u_int)"\217\315\225\220\214\263\224N\201i\202Q\202Q\202P\201j\201A\227\253\224\365\214R\202\315\221\345\214R\202\360\227\246\202\242\202\304", (u_int)"\223\214\220i\201A\210\316\227\313\217\351\202\360\227\325\202\361\202\305\222\267\215]\211\210\202\242\202\311\225z\220w\202\267\202\351\201B",
    (u_int)"\221\316\202\267\202\351\221\267\214\240\214R\202\315\201A\345\206\214R\202\314\225s\210\323\202\360\223\313\202\255\202\327\202\255\210\305\202\311", (u_int)"\217\346\202\266\202\304\212\357\217P\225\224\221\340\202\360\213\337\202\303\202\257\202\304\202\242\202\275\201B", (u_int)" ", (u_int)"\214\340\345\206\202\314\221\266\226S\202\360\223q\202\265\202\275\220\355\202\242\202\314\211\316\212W\202\315\201A\215\241\202\334\202\263\202\311",
    (u_int)"\220\330\202\347\202\352\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B", (u_int)"EOF"
};
/* .rodata 92 B */
static const u_int bf_gaiyo70[23] = {
    (u_int)"\220\324\225\307\202\311\202\304\221\267\214\240\202\314\214R\220\250\202\360\221\305\202\277\224j\202\301\202\275\221\202\221\200\214R\202\315\201A", (u_int)"\202\273\202\314\202\334\202\334\214\340\223s\201E\214\232\213\306\202\360\212\327\227\216\202\271\202\265\202\337\202\351\201B\210\310\214\343\201A", (u_int)"\217\231\201X\202\311\214\340\220\250\227\315\202\360\225\271\223\333\202\265\202\304\202\242\202\253\201A\223V\211\272\202\314\221\345\224\274\202\360", (u_int)"\216\350\222\206\202\311\216\373\202\337\202\275\202\314\202\305\202\240\202\301\202\275\201B",
    (u_int)" ", (u_int)"\210\352\225\373\201A\216c\202\351\220\250\227\315\202\314\227\253\224\365\202\315\201A\221\202\221\200\202\252\214\340\202\314\225\275\222\350\202\311", (u_int)"\226\332\202\360\214\374\202\257\202\304\202\242\202\351\214\204\202\311\345\206\202\314\222n\202\360\216\350\202\311\223\374\202\352\201A\213N\216\200", (u_int)"\211\361\220\266\202\360\211\312\202\275\202\267\202\306\201A\202\263\202\347\202\311\214t\217B\225\373\226\312\202\314\221O\220\374\212\356\222n",
    (u_int)"\201E\236\346\217\351\202\334\202\305\202\340\220\250\202\242\202\360\212g\202\260\202\275\201B", (u_int)" ", (u_int)"\222\205\216\300\202\311\227\315\202\360\222~\202\246\202\304\202\242\202\301\202\275\227\253\224\365\202\315\201A\202\342\202\252\202\304\212\277\216\272", (u_int)"\202\360\220N\202\265\202\275\215\221\221\257\202\360\223\242\226\305\202\267\202\351\202\306\202\242\202\244\221\345\213`\202\360\214f\202\260\201A",
    (u_int)"\351\260\202\311\221\316\202\265\202\304\202\275\202\321\202\275\202\321\220N\215U\202\267\202\351\202\334\202\305\202\311\202\310\202\351\201B", (u_int)" ", (u_int)"\214\232\213\273\217\\\223\361\224N\201i\202Q\202R\202S\201j\201A\227\253\224\365\202\315\217\224\212\213\227\272\202\314\214\243\215\364", (u_int)"\202\360\227e\202\352\217\\\226\234\202\314\225\272\202\360\227\246\202\242\202\304\214\334\217\344\214\264\202\311\225z\220w\202\265\202\275\201B",
    (u_int)"\202\261\202\352\202\311\221\316\202\265\202\304\221\202\221\200\202\315\201A\237\200\211\272\215\305\215\202\202\314\222m\217\253\201E\216i\224n", (u_int)"\234\362\202\360\224\272\202\242\221\345\214R\202\360\227\246\202\242\202\304\214}\202\246\214\202\202\302\201B", (u_int)" ", (u_int)" ",
    (u_int)"\351\260\345\206\202\252\201A\202\273\202\265\202\304\223\361\220l\202\314\212\357\215\313\202\252\201A\202\261\202\261\202\311\216\223\227Y\202\360", (u_int)"\214\210\202\265\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B", (u_int)"EOF"
};
/* .rodata 100 B */
static const u_int bf_gaiyo71[25] = {
    (u_int)"\227\253\224\365\214R\202\315\201A\210\316\227\313\202\305\221\267\214\240\214R\202\360\224j\202\350\214t\217B\202\360\222D\212\322\201B", (u_int)"\202\263\202\347\202\311\223\214\220i\202\360\221\261\202\257\202\304\201A\214\340\202\360\225\271\223\333\202\265\202\304\202\242\202\301\202\275\201B", (u_int)"\202\261\202\261\202\311\223V\211\272\202\315\223\361\225\252\202\263\202\352\202\275\202\314\202\305\202\240\202\351\201B", (u_int)" ",
    (u_int)"\214\232\213\273\214\334\224N\201i\202Q\202Q\202V\201j\201A\345\206\202\315\226k\224\260\202\360\212J\216n\202\267\202\351\201B", (u_int)"\212\277\216\272\202\360\220N\202\265\202\275\221\257\215\221\201E\351\260\202\360\223\242\226\305\202\271\202\361\202\306\201A\221\345\213`\202\360", (u_int)"\214f\202\260\202\304\202\302\202\242\202\311\223\256\202\253\216n\202\337\202\275\201B", (u_int)" ",
    (u_int)" ", (u_int)" ", (u_int)"\202\265\202\251\202\265\201A\227\274\227Y\214\335\202\242\202\311\217\367\202\347\202\270\201B\217\224\212\213\227\272\202\252\220\224\223x\202\311", (u_int)"\202\355\202\275\202\350\211\223\220\252\202\360\216\216\202\335\202\351\202\252\201A\351\260\202\314\222m\217\253\201E\216i\224n\234\362\202\311",
    (u_int)"\221j\202\334\202\352\220\355\213\265\202\315\210\352\220i\210\352\221\336\201B\202\310\202\251\202\310\202\251\211\371\220[\202\255\202\334\202\305", (u_int)"\202\315\220H\202\242\215\236\202\336\202\261\202\306\202\252\202\305\202\253\202\310\202\251\202\301\202\275\201B", (u_int)" ", (u_int)"\214\232\213\273\217\\\223\361\224N\201i\202Q\202R\202S\201j\201A\227\253\224\365\202\315\344P\222\205\202\265\202\275\217\363\213\265",
    (u_int)"\202\360\221\305\224j\202\267\202\327\202\255\201A\217\224\212\213\227\272\202\314\221\345\222_\202\310\215\364\202\360\215\314\202\301\202\275\201B", (u_int)"\214\257\221j\202\305\222m\202\347\202\352\202\351\220`\227\344\216R\226\254\202\360\211z\202\246\201A\222\267\210\300\202\314\224w\214\343", (u_int)"\202\311\202\240\202\351\214\334\217\344\214\264\202\311\213\222\223_\202\360\222z\202\261\202\244\202\306\202\242\202\244\202\314\202\276\201B", (u_int)" ",
    (u_int)"\221\202\221\200\202\315\201A\345\206\202\314\211\223\220\252\214R\202\360\202\261\202\352\202\334\202\305\212\364\223x\202\306\202\310\202\255\221\336", (u_int)"\202\257\202\304\202\242\202\351\216i\224n\234\362\202\360\224\272\202\242\201A\214\334\217\344\214\264\202\311\214}\202\246\214\202\202\302\201B", (u_int)"\351\260\345\206\202\314\201A\202\273\202\265\202\304\223\361\220l\202\314\212\357\215\313\202\314\216\223\227Y\202\252\201A\202\261\202\261\202\311", (u_int)"\214\210\202\265\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c\201B",
#endif
    (u_int)"EOF"
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 8 B */
static char *const bf_gaiyo_okuri[] = {
#if DW2_REGION == DW2_REGION_FR
    "Suivant", "Fin"
#elif DW2_REGION == DW2_REGION_DE
    "Weiter", "Ende"
#elif DW2_REGION >= DW2_REGION_US
    "Next", "End"
#else
    "\216\237\202\326", "\217I\227\271"
#endif
};
#else
/* .rodata 8 B */
static const u_int bf_gaiyo_okuri[] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Suivant", (u_int)"Fin"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Weiter", (u_int)"Ende"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Next", (u_int)"End"
#else
    (u_int)"\216\237\202\326", (u_int)"\217I\227\271"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 16 B */
static char *const bf_jikan_moji[4] = {
#if DW2_REGION == DW2_REGION_FR
    "Temps maximal ", " Minutes", "'", "\""
#elif DW2_REGION == DW2_REGION_DE
    "H}chstdauer ", " Minuten", "'", "\""
#elif DW2_REGION >= DW2_REGION_US
    "Maximum time ", " Minutes", "'", "\""
#else
    "\220\247\214\300\216\236\212\324", "\225\252", "\201f", "\201h"
#endif
};
#else
/* .rodata 16 B */
static const u_int bf_jikan_moji[4] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Temps maximal ", (u_int)" Minutes", (u_int)"'", (u_int)"\""
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"H}chstdauer ", (u_int)" Minuten", (u_int)"'", (u_int)"\""
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Maximum time ", (u_int)" Minutes", (u_int)"'", (u_int)"\""
#else
    (u_int)"\220\247\214\300\216\236\212\324", (u_int)"\225\252", (u_int)"\201f", (u_int)"\201h"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 320 B */
static char *const bf_shohai[80] = {
#if DW2_REGION == DW2_REGION_FR
    "Conditions de la victoire", "La d\262faite de \033F4Zhang Jiao\033FF", "Conditions de la d\262faite", "La d\262faite de \033F5He Jin\033FF",
    "EOF", "Conditions de la victoire", "La d\262faite de \033F4He Jin\033FF", "Conditions de la d\262faite",
    "La d\262faite de \033F5Zhang Jiao\033FF", "EOF", "Conditions de la victoire", "La d\262faite de \033F4Dong Zhuo\033FF",
    "Conditions de la d\262faite", "La d\262faite de \033F5Yuan Shao\033FF", "EOF", "Conditions de la victoire",
    "La d\262faite de \033F4Yuan Shao\033FF", "Conditions de la d\262faite", "La d\262faite de \033F5Dong Zhuo\033FF", "EOF",
    "Conditions de la victoire", "La d\262faite de \033F4Yuan Shao\033FF", "Conditions de la d\262faite", "La d\262faite de \033F5Cao Cao\033FF",
    "EOF", "Conditions de la victoire", "La d\262faite de \033F4Cao Cao\033FF", "Conditions de la d\262faite",
    "La d\262faite de \033F5Yuan Shao\033FF", "EOF", "Conditions de la victoire", "La d\262faite de \033F4Cao Cao\033FF",
    "Conditions de la d\262faite", "La d\262faite de \033F5Liu Bei\033FF", "EOF", "Conditions de la victoire",
    "Le retrait de \033F4Liu Bei\033FF de la bataille", "Conditions de la d\262faite", "La d\262faite de \033F5Cao Cao\033FF", "EOF",
    "Conditions de la victoire", "La d\262faite de \033F4Cao Cao\033FF", "Conditions de la d\262faite", "La d\262faite de \033F5Sun Quan\033FF",
    "EOF", "Conditions de la victoire", "La d\262faite de \033F4Sun Quan\033FF", "Conditions de la d\262faite",
    "La d\262faite de \033F5Cao Cao\033FF", "EOF", "Conditions de la victoire", "La d\262faite de \033F4Cao Cao\033FF",
    "Conditions de la d\262faite", "La d\262faite de \033F5Sun Quan\033FF", "EOF", "Conditions de la victoire",
    "La d\262faite de \033F4Sun Quan\033FF", "Conditions de la d\262faite", "La d\262faite de \033F5Cao Cao\033FF", "EOF",
    "Conditions de la victoire", "La d\262faite de \033F4Liu Bei\033FF", "Conditions de la d\262faite", "La d\262faite de \033F5Sun Quan\033FF",
    "EOF", "Conditions de la victoire", "La d\262faite de \033F4Sun Quan\033FF", "Conditions de la d\262faite",
    "La d\262faite de \033F5Liu Bei\033FF", "EOF", "Conditions de la victoire", "La d\262faite de \033F4Cao Cao\033FF",
    "Conditions de la d\262faite", "La d\262faite de \033F5Liu Bei\033FF", "EOF", "Conditions de la victoire",
    "La d\262faite de \033F4Liu Bei\033FF", "Conditions de la d\262faite", "La d\262faite de \033F5Cao Cao\033FF", "EOF"
#elif DW2_REGION == DW2_REGION_DE
    "Bedingungen f|r Sieg", "Niederlage von \033F4Zhang Jiao\033FF", "Bedingungen f|r Niederlage", "Niederlage von \033F5He Jin\033FF",
    "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4He Jin\033FF", "Bedingungen f|r Niederlage",
    "Niederlage von \033F5Zhang Jiao\033FF", "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4Dong Zhuo\033FF",
    "Bedingungen f|r Niederlage", "Niederlage von \033F5Yuan Shao\033FF", "EOF", "Bedingungen f|r Sieg",
    "Niederlage von \033F4Yuan Shao\033FF", "Bedingungen f|r Niederlage", "Niederlage von \033F5Dong Zhuo\033FF", "EOF",
    "Bedingungen f|r Sieg", "Niederlage von \033F4Yuan Shao\033FF", "Bedingungen f|r Niederlage", "Niederlage von \033F5Cao Cao\033FF",
    "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4Cao Cao\033FF", "Bedingungen f|r Niederlage",
    "Niederlage von \033F5Yuan Shao\033FF", "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4Cao Cao\033FF",
    "Bedingungen f|r Niederlage", "Niederlage von \033F5Liu Bei\033FF", "EOF", "Bedingungen f|r Sieg",
    "\033F4Liu Beis\033FF R|ckzug von der Schlacht", "Bedingungen f|r Niederlage", "Niederlage von \033F5Cao Cao\033FF", "EOF",
    "Bedingungen f|r Sieg", "Niederlage von \033F4Cao Cao\033FF", "Bedingungen f|r Niederlage", "Niederlage von \033F5Sun Quan\033FF",
    "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4Sun Quan\033FF", "Bedingungen f|r Niederlage",
    "Niederlage von \033F5Cao Cao\033FF", "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4Cao Cao\033FF",
    "Bedingungen f|r Niederlage", "Niederlage von \033F5Sun Quan\033FF", "EOF", "Bedingungen f|r Sieg",
    "Niederlage von \033F4Sun Quan\033FF", "Bedingungen f|r Niederlage", "Niederlage von \033F5Cao Cao\033FF", "EOF",
    "Bedingungen f|r Sieg", "Niederlage von \033F4Liu Bei\033FF", "Bedingungen f|r Niederlage", "Niederlage von \033F5Sun Quan\033FF",
    "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4Sun Quan\033FF", "Bedingungen f|r Niederlage",
    "Niederlage von \033F5Liu Bei\033FF", "EOF", "Bedingungen f|r Sieg", "Niederlage von \033F4Cao Cao\033FF",
    "Bedingungen f|r Niederlage", "Niederlage von \033F5Liu Bei\033FF", "EOF", "Bedingungen f|r Sieg",
    "Niederlage von \033F4Liu Bei\033FF", "Bedingungen f|r Niederlage", "Niederlage von \033F5Cao Cao\033FF", "EOF"
#elif DW2_REGION >= DW2_REGION_US
    "Conditions for Victory", "The defeat of \033F4Zhang Jiao\033FF", "Conditions for Defeat", "The defeat of \033F5He Jin\033FF",
    "EOF", "Conditions for Victory", "The defeat of \033F4He Jin\033FF", "Conditions for Defeat",
    "The defeat of \033F5Zhang Jiao\033FF", "EOF", "Conditions for Victory", "The defeat of \033F4Dong Zhuo\033FF",
    "Conditions for Defeat", "The defeat of \033F5Yuan Shao\033FF", "EOF", "Conditions for Victory",
    "The defeat of \033F4Yuan Shao\033FF", "Conditions for Defeat", "The defeat of \033F5Dong Zhuo\033FF", "EOF",
    "Conditions for Victory", "The defeat of \033F4Yuan Shao\033FF", "Conditions for Defeat", "The defeat of \033F5Cao Cao\033FF",
    "EOF", "Conditions for Victory", "The defeat of \033F4Cao Cao\033FF", "Conditions for Defeat",
    "The defeat of \033F5Yuan Shao\033FF", "EOF", "Conditions for Victory", "The defeat of \033F4Cao Cao\033FF",
    "Conditions for Defeat", "The defeat of \033F5Liu Bei\033FF", "EOF", "Conditions for Victory",
    "\033F4Liu Bei\033FF retreat from battle", "Conditions for Defeat", "The defeat of \033F5Cao Cao\033FF", "EOF",
    "Conditions for Victory", "The defeat of \033F4Cao Cao\033FF", "Conditions for Defeat", "The defeat of \033F5Sun Quan\033FF",
    "EOF", "Conditions for Victory", "The defeat of \033F4Sun Quan\033FF", "Conditions for Defeat",
    "The defeat of \033F5Cao Cao\033FF", "EOF", "Conditions for Victory", "The defeat of \033F4Cao Cao\033FF",
    "Conditions for Defeat", "The defeat of \033F5Sun Quan\033FF", "EOF", "Conditions for Victory",
    "The defeat of \033F4Sun Quan\033FF", "Conditions for Defeat", "The defeat of \033F5Cao Cao\033FF", "EOF",
    "Conditions for Victory", "The defeat of \033F4Liu Bei\033FF", "Conditions for Defeat", "The defeat of \033F5Sun Quan\033FF",
    "EOF", "Conditions for Victory", "The defeat of \033F4Sun Quan\033FF", "Conditions for Defeat",
    "The defeat of \033F5Liu Bei\033FF", "EOF", "Conditions for Victory", "The defeat of \033F4Cao Cao\033FF",
    "Conditions for Defeat", "The defeat of \033F5Liu Bei\033FF", "EOF", "Conditions for Victory",
    "The defeat of \033F4Liu Bei\033FF", "Conditions for Defeat", "The defeat of \033F5Cao Cao\033FF", "EOF"
#else
    "\217\237\227\230\217\360\214\217", "\033F4\222\243\212p\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F5\211\275\220i\033FF\202\314\224s\226k",
    "EOF", "\217\237\227\230\217\360\214\217", "\033F4\211\275\220i\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217",
    "\033F5\222\243\212p\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217", "\033F4\223\237\221\354\033FF\202\314\224s\226k",
    "\224s\226k\217\360\214\217", "\033F5\345\315\217\320\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217",
    "\033F4\345\315\217\320\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F5\223\237\221\354\033FF\202\314\224s\226k", "EOF",
    "\217\237\227\230\217\360\214\217", "\033F4\345\315\217\320\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F5\221\202\221\200\033FF\202\314\224s\226k",
    "EOF", "\217\237\227\230\217\360\214\217", "\033F4\221\202\221\200\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217",
    "\033F5\345\315\217\320\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217", "\033F4\221\202\221\200\033FF\202\314\224s\226k",
    "\224s\226k\217\360\214\217", "\033F5\227\253\224\365\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217",
    "\033F4\227\253\224\365\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F4\227\253\224\365\033FF\202\314\221\336\213p\201A\213y\202\321\201A\033F5\221\202\221\200\033FF\202\314\224s\226k", "EOF",
    "\217\237\227\230\217\360\214\217", "\033F4\221\202\221\200\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F5\221\267\214\240\033FF\202\314\224s\226k",
    "EOF", "\217\237\227\230\217\360\214\217", "\033F4\221\267\214\240\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217",
    "\033F5\221\202\221\200\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217", "\033F4\221\202\221\200\033FF\202\314\224s\226k",
    "\224s\226k\217\360\214\217", "\033F5\221\267\214\240\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217",
    "\033F4\221\267\214\240\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F5\221\202\221\200\033FF\202\314\224s\226k", "EOF",
    "\217\237\227\230\217\360\214\217", "\033F4\227\253\224\365\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F5\221\267\214\240\033FF\202\314\224s\226k",
    "EOF", "\217\237\227\230\217\360\214\217", "\033F4\221\267\214\240\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217",
    "\033F5\227\253\224\365\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217", "\033F4\221\202\221\200\033FF\202\314\224s\226k",
    "\224s\226k\217\360\214\217", "\033F5\227\253\224\365\033FF\202\314\224s\226k", "EOF", "\217\237\227\230\217\360\214\217",
    "\033F4\227\253\224\365\033FF\202\314\224s\226k", "\224s\226k\217\360\214\217", "\033F5\221\202\221\200\033FF\202\314\224s\226k", "EOF"
#endif
};
#else
/* .rodata 320 B */
static const u_int bf_shohai[80] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Zhang Jiao\033FF", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5He Jin\033FF",
    (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4He Jin\033FF", (u_int)"Conditions de la d\262faite",
    (u_int)"La d\262faite de \033F5Zhang Jiao\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Dong Zhuo\033FF",
    (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Yuan Shao\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire",
    (u_int)"La d\262faite de \033F4Yuan Shao\033FF", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Dong Zhuo\033FF", (u_int)"EOF",
    (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Yuan Shao\033FF", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Cao Cao\033FF",
    (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Cao Cao\033FF", (u_int)"Conditions de la d\262faite",
    (u_int)"La d\262faite de \033F5Yuan Shao\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Cao Cao\033FF",
    (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire",
    (u_int)"Le retrait de \033F4Liu Bei\033FF de la bataille", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Cao Cao\033FF", (u_int)"EOF",
    (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Cao Cao\033FF", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Sun Quan\033FF",
    (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Sun Quan\033FF", (u_int)"Conditions de la d\262faite",
    (u_int)"La d\262faite de \033F5Cao Cao\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Cao Cao\033FF",
    (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Sun Quan\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire",
    (u_int)"La d\262faite de \033F4Sun Quan\033FF", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Cao Cao\033FF", (u_int)"EOF",
    (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Liu Bei\033FF", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Sun Quan\033FF",
    (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Sun Quan\033FF", (u_int)"Conditions de la d\262faite",
    (u_int)"La d\262faite de \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire", (u_int)"La d\262faite de \033F4Cao Cao\033FF",
    (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Conditions de la victoire",
    (u_int)"La d\262faite de \033F4Liu Bei\033FF", (u_int)"Conditions de la d\262faite", (u_int)"La d\262faite de \033F5Cao Cao\033FF", (u_int)"EOF"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Zhang Jiao\033FF", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5He Jin\033FF",
    (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4He Jin\033FF", (u_int)"Bedingungen f|r Niederlage",
    (u_int)"Niederlage von \033F5Zhang Jiao\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Dong Zhuo\033FF",
    (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Yuan Shao\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg",
    (u_int)"Niederlage von \033F4Yuan Shao\033FF", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Dong Zhuo\033FF", (u_int)"EOF",
    (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Yuan Shao\033FF", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Cao Cao\033FF",
    (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Cao Cao\033FF", (u_int)"Bedingungen f|r Niederlage",
    (u_int)"Niederlage von \033F5Yuan Shao\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Cao Cao\033FF",
    (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg",
    (u_int)"\033F4Liu Beis\033FF R|ckzug von der Schlacht", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Cao Cao\033FF", (u_int)"EOF",
    (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Cao Cao\033FF", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Sun Quan\033FF",
    (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Sun Quan\033FF", (u_int)"Bedingungen f|r Niederlage",
    (u_int)"Niederlage von \033F5Cao Cao\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Cao Cao\033FF",
    (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Sun Quan\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg",
    (u_int)"Niederlage von \033F4Sun Quan\033FF", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Cao Cao\033FF", (u_int)"EOF",
    (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Liu Bei\033FF", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Sun Quan\033FF",
    (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Sun Quan\033FF", (u_int)"Bedingungen f|r Niederlage",
    (u_int)"Niederlage von \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg", (u_int)"Niederlage von \033F4Cao Cao\033FF",
    (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Bedingungen f|r Sieg",
    (u_int)"Niederlage von \033F4Liu Bei\033FF", (u_int)"Bedingungen f|r Niederlage", (u_int)"Niederlage von \033F5Cao Cao\033FF", (u_int)"EOF"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Zhang Jiao\033FF", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5He Jin\033FF",
    (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4He Jin\033FF", (u_int)"Conditions for Defeat",
    (u_int)"The defeat of \033F5Zhang Jiao\033FF", (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Dong Zhuo\033FF",
    (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Yuan Shao\033FF", (u_int)"EOF", (u_int)"Conditions for Victory",
    (u_int)"The defeat of \033F4Yuan Shao\033FF", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Dong Zhuo\033FF", (u_int)"EOF",
    (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Yuan Shao\033FF", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Cao Cao\033FF",
    (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Cao Cao\033FF", (u_int)"Conditions for Defeat",
    (u_int)"The defeat of \033F5Yuan Shao\033FF", (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Cao Cao\033FF",
    (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Conditions for Victory",
    (u_int)"\033F4Liu Bei\033FF retreat from battle", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Cao Cao\033FF", (u_int)"EOF",
    (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Cao Cao\033FF", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Sun Quan\033FF",
    (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Sun Quan\033FF", (u_int)"Conditions for Defeat",
    (u_int)"The defeat of \033F5Cao Cao\033FF", (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Cao Cao\033FF",
    (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Sun Quan\033FF", (u_int)"EOF", (u_int)"Conditions for Victory",
    (u_int)"The defeat of \033F4Sun Quan\033FF", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Cao Cao\033FF", (u_int)"EOF",
    (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Liu Bei\033FF", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Sun Quan\033FF",
    (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Sun Quan\033FF", (u_int)"Conditions for Defeat",
    (u_int)"The defeat of \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Conditions for Victory", (u_int)"The defeat of \033F4Cao Cao\033FF",
    (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Liu Bei\033FF", (u_int)"EOF", (u_int)"Conditions for Victory",
    (u_int)"The defeat of \033F4Liu Bei\033FF", (u_int)"Conditions for Defeat", (u_int)"The defeat of \033F5Cao Cao\033FF", (u_int)"EOF"
#else
    (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\222\243\212p\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\211\275\220i\033FF\202\314\224s\226k",
    (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\211\275\220i\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217",
    (u_int)"\033F5\222\243\212p\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\223\237\221\354\033FF\202\314\224s\226k",
    (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\345\315\217\320\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217",
    (u_int)"\033F4\345\315\217\320\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\223\237\221\354\033FF\202\314\224s\226k", (u_int)"EOF",
    (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\345\315\217\320\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\221\202\221\200\033FF\202\314\224s\226k",
    (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\221\202\221\200\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217",
    (u_int)"\033F5\345\315\217\320\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\221\202\221\200\033FF\202\314\224s\226k",
    (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\227\253\224\365\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217",
    (u_int)"\033F4\227\253\224\365\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F4\227\253\224\365\033FF\202\314\221\336\213p\201A\213y\202\321\201A\033F5\221\202\221\200\033FF\202\314\224s\226k", (u_int)"EOF",
    (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\221\202\221\200\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\221\267\214\240\033FF\202\314\224s\226k",
    (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\221\267\214\240\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217",
    (u_int)"\033F5\221\202\221\200\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\221\202\221\200\033FF\202\314\224s\226k",
    (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\221\267\214\240\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217",
    (u_int)"\033F4\221\267\214\240\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\221\202\221\200\033FF\202\314\224s\226k", (u_int)"EOF",
    (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\227\253\224\365\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\221\267\214\240\033FF\202\314\224s\226k",
    (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\221\267\214\240\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217",
    (u_int)"\033F5\227\253\224\365\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217", (u_int)"\033F4\221\202\221\200\033FF\202\314\224s\226k",
    (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\227\253\224\365\033FF\202\314\224s\226k", (u_int)"EOF", (u_int)"\217\237\227\230\217\360\214\217",
    (u_int)"\033F4\227\253\224\365\033FF\202\314\224s\226k", (u_int)"\224s\226k\217\360\214\217", (u_int)"\033F5\221\202\221\200\033FF\202\314\224s\226k", (u_int)"EOF"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 16 B */
static char *const bf_moji[4] = {
#if DW2_REGION == DW2_REGION_FR
    "Chef", "Moral", "Troupes", "Officiers"
#elif DW2_REGION == DW2_REGION_DE
    "Anf|hrer", "Kampfmoral", "Truppen", "Offiziere"
#elif DW2_REGION >= DW2_REGION_US
    "Leader", "Morale", "Troops", "Officers"
#else
    "\214R\222c\222\267", "\216m\213C", "\225\272\227\315", "\217\212\221\256\225\220\217\253"
#endif
};
#else
/* .rodata 16 B */
static const u_int bf_moji[4] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Chef", (u_int)"Moral", (u_int)"Troupes", (u_int)"Officiers"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Anf|hrer", (u_int)"Kampfmoral", (u_int)"Truppen", (u_int)"Offiziere"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Leader", (u_int)"Morale", (u_int)"Troops", (u_int)"Officers"
#else
    (u_int)"\214R\222c\222\267", (u_int)"\216m\213C", (u_int)"\225\272\227\315", (u_int)"\217\212\221\256\225\220\217\253"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 36 B */
static char *const bf_bj_moji[9] = {
#if DW2_REGION == DW2_REGION_FR
    "Points", "Grade", "Gardes", "Nombre",
    "Grade", "Classe", " ", "00000",
#elif DW2_REGION == DW2_REGION_DE
    "Punkte", "Rang", "Wachen", "Anzahl",
    "Rang", "Klasse", " ", "00000",
#elif DW2_REGION >= DW2_REGION_US
    "Points", "Rank", "Guards", "Number",
    "Rank", "Class", " ", "00000",
#else
    "\212l\223\276\225\220\214M", "\212K\213\211", "\214\354\211q\225\272", "\220l\220\224",
    "\212K\213\211", "\217\314\215\206", "\220l", "00000",
#endif
    "0"
};
#else
/* .rodata 36 B */
static const u_int bf_bj_moji[9] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Points", (u_int)"Grade", (u_int)"Gardes", (u_int)"Nombre",
    (u_int)"Grade", (u_int)"Classe", (u_int)" ", (u_int)"00000",
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Punkte", (u_int)"Rang", (u_int)"Wachen", (u_int)"Anzahl",
    (u_int)"Rang", (u_int)"Klasse", (u_int)" ", (u_int)"00000",
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Points", (u_int)"Rank", (u_int)"Guards", (u_int)"Number",
    (u_int)"Rank", (u_int)"Class", (u_int)" ", (u_int)"00000",
#else
    (u_int)"\212l\223\276\225\220\214M", (u_int)"\212K\213\211", (u_int)"\214\354\211q\225\272", (u_int)"\220l\220\224",
    (u_int)"\212K\213\211", (u_int)"\217\314\215\206", (u_int)"\220l", (u_int)"00000",
#endif
    (u_int)"0"
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 8 B */
static char *const mode_moji[] = {
#if DW2_REGION == DW2_REGION_FR
    "MODE MUSOU", " MODE FREE"
#elif DW2_REGION == DW2_REGION_DE
    " MUSOU-MODUS", "FREIER MODUS"
#else
    "MUSOU MODE", " FREE MODE"
#endif
};
#else
/* .rodata 8 B */
static const u_int mode_moji[] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"MODE MUSOU", (u_int)" MODE FREE"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)" MUSOU-MODUS", (u_int)"FREIER MODUS"
#else
    (u_int)"MUSOU MODE", (u_int)" FREE MODE"
#endif
};
#endif
/* .sdata 4 B */
#if DW2_REGION >= DW2_REGION_US
static u_int voice_wait[1] = {
    0xffffffff
};
/* .sdata 4 B */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
char *bf_guntai_sonken[1] = {
#if DW2_REGION == DW2_REGION_FR
    "Troupes de Sun Jian"
#elif DW2_REGION == DW2_REGION_DE
    "Armee von Sun Jian"
#elif DW2_REGION >= DW2_REGION_US
    "Sun Jian's Forces"
#else
    "\221\267\214\230\214R"
#endif
};
#else
u_int bf_guntai_sonken[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Troupes de Sun Jian"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Armee von Sun Jian"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Jian's Forces"
#else
    (u_int)"\221\267\214\230\214R"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *bf_guntai_sonkenC[1] = {
#if DW2_REGION == DW2_REGION_FR
    "Troupes de Sun Jian\033F3"
#elif DW2_REGION == DW2_REGION_DE
    "Armee von Sun Jian\033F3"
#elif DW2_REGION >= DW2_REGION_US
    "Sun Jian's \033F3Forces"
#else
    "\221\267\214\230\033F3\214R"
#endif
};
#else
/* .sdata 4 B */
u_int bf_guntai_sonkenC[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Troupes de Sun Jian\033F3"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Armee von Sun Jian\033F3"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Jian's \033F3Forces"
#else
    (u_int)"\221\267\214\230\033F3\214R"
#endif
};
#endif
/* .sdata 8 B */
u_int bf_team[2] = {
    0x00000001
};
/* .sdata 8 B */
static u_int bf_data_max[2] = {
    0x0001869f, 0x00000008
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
static char *now_loading_moji[1] = {
#if DW2_REGION == DW2_REGION_FR
    "CHARGEMENT EN COURS"
#elif DW2_REGION == DW2_REGION_DE
    "LADEVORGANG L[UFT"
#else
    "NOW LOADING"
#endif
};
#else
/* .sdata 4 B */
static u_int now_loading_moji[1] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"CHARGEMENT EN COURS"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"LADEVORGANG L[UFT"
#else
    (u_int)"NOW LOADING"
#endif
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
static u_int brbuf[2] __attribute__((aligned(16))) = {
    0
};
#else
static u_int brbuf[1] = {
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
static char *sonkenJr_str[1] = {
#if DW2_REGION >= DW2_REGION_US
    "Sun Quan"
#else
    "\221\267\214\240"
#endif
};
#else
/* .sdata 4 B */
static u_int sonkenJr_str[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Quan"
#else
    (u_int)"\221\267\214\240"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
static char *sonkenPp_str[1] = {
#if DW2_REGION >= DW2_REGION_US
    "Sun Jian"
#else
    "\221\267\214\230"
#endif
};
#else
/* .sdata 4 B */
static u_int sonkenPp_str[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Jian"
#else
    (u_int)"\221\267\214\230"
#endif
};
#endif
/* .sbss 4 B, size from next symbol */
#if DW2_REGION >= DW2_REGION_EU
static u_char sym_counter_351[4] __asm__("counter.351");
#elif DW2_REGION >= DW2_REGION_US
static u_char sym_counter_348[4] __asm__("counter.348");
#else
static u_char sym_counter_345[4] __asm__("counter.345");
#endif
/* .sbss 4 B, size from next symbol */
static u_char selgifcnt[4];
