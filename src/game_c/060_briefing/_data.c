/* Data of 060_briefing.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
#if DW2_REGION >= DW2_REGION_US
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

#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
static u_int bf_menu[];
#if DW2_REGION >= DW2_REGION_US
static u_int bf_stageXY[4];
static u_int bf_menu_VS_xy[24];
#else
static u_int bf_stageXY[6];
static u_int bf_menu_VS_xy[18];
#endif
static u_int bf_gaiyo[11];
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
extern const u_int bf_guntai[16];
extern const u_int bf_guntaiC[16];
static const u_int bf_menu0[6];
static const u_int bf_menu1[6];
static const u_int bf_explain[14];
static const u_int bf_stage[8];
static const u_int bf_menu_VS[3];
#if DW2_REGION >= DW2_REGION_US
static const u_int bf_gaiyo0[30];
static const u_int bf_gaiyo1[38];
static const u_int bf_gaiyo2[36];
static const u_int bf_gaiyo3[30];
static const u_int bf_gaiyo40[37];
static const u_int bf_gaiyo41[36];
static const u_int bf_gaiyo5[39];
static const u_int bf_gaiyo60[31];
static const u_int bf_gaiyo61[28];
static const u_int bf_gaiyo70[36];
static const u_int bf_gaiyo71[45];
#else
static const u_int bf_gaiyo0[18];
static const u_int bf_gaiyo1[25];
static const u_int bf_gaiyo2[21];
static const u_int bf_gaiyo3[19];
static const u_int bf_gaiyo40[24];
static const u_int bf_gaiyo41[23];
static const u_int bf_gaiyo5[25];
static const u_int bf_gaiyo60[25];
static const u_int bf_gaiyo61[18];
static const u_int bf_gaiyo70[23];
static const u_int bf_gaiyo71[25];
#endif
static const u_int bf_gaiyo_okuri[];
static const u_int bf_jikan_moji[4];
static const u_int bf_shohai[80];
static const u_int bf_moji[4];
static const u_int bf_bj_moji[9];
static const u_int mode_moji[];
#if DW2_REGION >= DW2_REGION_US
static u_int voice_wait[1];
#endif
extern u_int bf_guntai_sonken[1];
extern u_int bf_guntai_sonkenC[1];
extern u_int bf_team[2];
static u_int bf_data_max[2];
static u_int now_loading_moji[1];
static u_int brbuf[1];
static u_int sonkenJr_str[1];
static u_int sonkenPp_str[1];
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
    (u_int)sym__10CBaseScene_m_stageArray + 0x301a, 0x005c01ea, 0x000801e8, (u_int)init_main_reload + 0x70,
    0x01ea0020, 0x025f003c, 0x01f0005c, 0x01f80008,
    (u_int)_start + 0x18, (u_int)sym__10CBaseScene_m_stageArray + 0x309f, 0x005c026f, 0x000801f0,
    (u_int)init_main_reload + 0x78, 0x00100020, (u_int)GetViewClipMatrix__7CCameraR7CMatrix + 0x38, 0x00e00078,
    0x010000c0, (u_int)check_contact_group + 0x1b8, 0x005801c8, 0x007801e8,
    0x00e000e0, 0x01000100, 0x01400022, 0x01500058,
    0x02f00068, 0x030000c0, (u_int)KPutsSeatNoClear + 0x68, 0x00580150,
    0x00680160, 0x00c002f0, 0x00d00300, 0x01600026,
    0x01700058, 0x02f00068, 0x030000c0, (u_int)KPutsSeatNoClear + 0x68,
    0x00580170, 0x00680180, 0x00c002f0, 0x00d00300,
    0x01800026, 0x01900058, 0x02f00068, 0x030000c0,
    (u_int)KPutsSeatNoClear + 0x68, 0x00580190, 0x006801a0, 0x00c002f0,
    0x00d00300, 0x01a00026, 0x01b00058, 0x02f00068,
    0x030000c0, (u_int)KPutsSeatNoClear + 0x68, 0x005801b0, 0x006801c0,
#else
    0x003c0206, 0x005c0216, 0x006801a0, 0x008001b0,
    0x02160020, 0x0262003c, 0x01a8005c, 0x01b00068,
    (u_int)_start + 0x78, 0x003c0262, 0x005c0272, 0x006801a8,
    0x008001b8, 0x00100020, (u_int)sceDevVif1Sync + 0x40, 0x00e00078,
    0x010000c0, (u_int)result_refrection + 0x328, 0x00580168, 0x00780188,
    0x00e000e0, 0x01000100, 0x00e00022, 0x00f00058,
    0x02f00068, 0x030000c0, (u_int)KPutsTbfSpace + 0x40, 0x005800f0,
    0x00680100, 0x00c002f0, 0x00d00300, 0x01000026,
    0x01100058, 0x02f00068, 0x030000c0, (u_int)KPutsTbfSpace + 0x40,
    0x00580110, 0x00680120, 0x00c002f0, 0x00d00300,
    0x01200026, 0x01300058, 0x02f00068, 0x030000c0,
    (u_int)KPutsTbfSpace + 0x40, 0x00580130, 0x00680140, 0x00c002f0,
    0x00d00300, 0x01400026, 0x01500058, 0x02f00068,
    0x030000c0, (u_int)KPutsTbfSpace + 0x40, 0x00580150, 0x00680160,
#endif
    0x00c002f0, 0x00d00300, 0x02140026, 0x022c0060,
#if DW2_REGION >= DW2_REGION_US
    0x00c80078, 0x00e000b8, (u_int)MMcLoad2Game2 + 0x180
#else
    0x00c80078, 0x00e000a0, (u_int)OptionOpEdInitAnime + 0x288
#endif
};
/* .data 8 B */
static u_int bf_menu[] = {
    (u_int)bf_menu0, (u_int)bf_menu1
};
#if DW2_REGION >= DW2_REGION_US
/* .data 16 B */
static u_int bf_stageXY[4] = {
    (u_int)check_hit + 0x158, 0x001c01d0, 0x0006000f, 0x001c0010
#else
/* .data 24 B */
static u_int bf_stageXY[6] = {
    0x00180018, (u_int)reg_frame, 0x0006000f, 0x001a001b,
    (u_int)reg_frame, 0x00080008
#endif
};
#if DW2_REGION >= DW2_REGION_US
/* .data 96 B */
static u_int bf_menu_VS_xy[24] = {
    0x00a00084, (u_int)_start + 0x58, 0x000f000f, (u_int)_start + 0x10,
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
    0x0006000f, 0x00400020, (u_int)_start + 0x58, 0x0005000f,
    0x004000c0, (u_int)_start + 0x58, 0x0004000f, 0x00a00010,
    0x00180120, 0x000f000f
#endif
};
/* .data 44 B */
static u_int bf_gaiyo[11] = {
    (u_int)bf_gaiyo0, (u_int)bf_gaiyo1, (u_int)bf_gaiyo2, (u_int)bf_gaiyo3,
    (u_int)bf_gaiyo40, (u_int)bf_gaiyo41, (u_int)bf_gaiyo5, (u_int)bf_gaiyo60,
    (u_int)bf_gaiyo61, (u_int)bf_gaiyo70, (u_int)bf_gaiyo71
};
/* .data 8 B */
static u_int bf_gaiyo_xy[] = {
#if DW2_REGION >= DW2_REGION_US
    0x00600020, (u_int)init_main_reload + 0x58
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
    (u_int)_start + 0x1c, 0x00680094, 0x014000a0, 0x01880088,
    (u_int)check_hit + 0x1d8, 0x00a40020, 0x00b00068, 0x00980140,
    0x00a80188, (u_int)_start + 0x1c, 0x0050014c, 0x01400158,
    0x01700078, (u_int)check_hit + 0x1c8, 0x015c0020, 0x01680068,
    0x00880140, 0x00980188, (u_int)_start + 0x1c, 0x0068016c,
    0x01400178, 0x01880098, (u_int)check_hit + 0x1e8, 0x00840078,
    0x009000f6, 0x00a80185, 0x00b40186, 0x00780025,
    0x00f60094, 0x018600a0, 0x018700a8, (u_int)SearchLine + 0x34c,
    0x00a40078, 0x00b000f6, 0x00a80187, 0x00b40188,
    0x00780025, 0x00f6014c, 0x01850158, 0x018600a8,
    (u_int)SearchLine + 0x34c, 0x015c0078, 0x016800f6, 0x00a80186,
    0x00b40187, 0x00780025, 0x00f6016c, 0x01870178,
    0x018800a8, (u_int)SearchLine + 0x34c, 0x00840074, 0x009000f9,
    0x00a80100, 0x00b40185, 0x00740025, 0x00f90094,
    0x010000a0, 0x018500a8, (u_int)SearchLine + 0x34c, 0x00a40074,
    0x00b000f9, 0x00a80100, 0x00b40185, 0x00740025,
    0x00f9014c, 0x01000158, 0x018500a8, (u_int)SearchLine + 0x34c,
    0x015c0074, 0x016800f9, 0x00a80100, 0x00b40185,
    0x00740025, 0x00f9016c, 0x01000178, 0x018500a8,
    (u_int)SearchLine + 0x34c
#else
    0x00840020, 0x00900050, 0x007001b8, 0x007c01e8,
    (u_int)_start + 0x1c, 0x00680094, 0x01b800a0, 0x02000080,
    (u_int)draw_sheet_light + 0x484, 0x00a40020, 0x00b00068, 0x009001b8,
    0x009c0200, (u_int)_start + 0x1c, 0x0050014c, 0x01b80158,
    0x01e80070, (u_int)draw_sheet_light + 0x474, 0x015c0020, 0x01680068,
    0x008001b8, 0x008c0200, (u_int)_start + 0x1c, 0x0068016c,
    0x01b80178, 0x02000090, (u_int)draw_sheet_light + 0x494, 0x00840078,
    0x009000f6, 0x00a00185, 0x00ac0186, 0x00780025,
    0x00f60094, 0x018600a0, 0x018700a0, (u_int)CalcPolyCamera + 0x2bc,
    0x00a40078, 0x00b000f6, 0x00a00187, 0x00ac0188,
    0x00780025, 0x00f6014c, 0x01850158, 0x018600a0,
    (u_int)CalcPolyCamera + 0x2bc, 0x015c0078, 0x016800f6, 0x00a00186,
    0x00ac0187, 0x00780025, 0x00f6016c, 0x01870178,
    0x018800a0, (u_int)CalcPolyCamera + 0x2bc, 0x00840074, 0x009000f9,
    0x00a00100, 0x00ac0185, 0x00740025, 0x00f90094,
    0x010000a0, 0x018500a0, (u_int)CalcPolyCamera + 0x2bc, 0x00a40074,
    0x00b000f9, 0x00a00100, 0x00ac0185, 0x00740025,
    0x00f9014c, 0x01000158, 0x018500a0, (u_int)CalcPolyCamera + 0x2bc,
    0x015c0074, 0x016800f9, 0x00a00100, 0x00ac0185,
    0x00740025, 0x00f9016c, 0x01000178, 0x018500a0,
    (u_int)CalcPolyCamera + 0x2bc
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
/* .rodata 64 B */
const u_int bf_guntai[16] = {
#if DW2_REGION >= DW2_REGION_US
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
/* .rodata 64 B */
const u_int bf_guntaiC[16] = {
#if DW2_REGION >= DW2_REGION_US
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
/* .rodata 24 B */
static const u_int bf_menu0[6] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Background", (u_int)"Conditions", (u_int)"Allies", (u_int)"Enemies",
    (u_int)"Private", (u_int)"Fight"
#else
    (u_int)"\212T\201@\227v", (u_int)"\217\237\224s\217\360\214\217", (u_int)"\216\251\214R\217\356\225\361", (u_int)"\223G\214R\217\356\225\361",
    (u_int)"\225\224\221\340\217\356\225\361", (u_int)"\220\355\223\254\212J\216n"
#endif
};
/* .rodata 24 B */
static const u_int bf_menu1[6] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Conditions", (u_int)"Allies", (u_int)"Enemies", (u_int)"Private",
    (u_int)"Review", (u_int)"Fight"
#else
    (u_int)"\217\237\224s\217\360\214\217", (u_int)"\216\251\214R\217\356\225\361", (u_int)"\223G\214R\217\356\225\361", (u_int)"\225\224\221\340\217\356\225\361",
    (u_int)"\217\356\225\361\227\232\227\360", (u_int)"\220\355\223\254\215\304\212J"
#endif
};
/* .rodata 56 B */
static const u_int bf_explain[14] = {
#if DW2_REGION >= DW2_REGION_US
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
/* .rodata 32 B */
static const u_int bf_stage[8] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"The Yellow Turban Rebellion", (u_int)"The Battle at Hu Lao Gate", (u_int)"The Battle at Guan Du", (u_int)"The Battle of Chang Ban",
    (u_int)"The Battle at Chi Bi", (u_int)"The Battle at He Fei", (u_int)"The Battle at Yi Ling", (u_int)"The Battle at Wu Zhang Plains"
#else
    (u_int)"\211\251\213\320\202\314\227\220", (u_int)"\214\325\230S\212\326\202\314\220\355\202\242", (u_int)"\212\257\223n\202\314\220\355\202\242", (u_int)"\222\267\215\342\202\314\220\355\202\242",
    (u_int)"\220\324\225\307\202\314\220\355\202\242", (u_int)"\215\207\224\354\202\314\220\355\202\242", (u_int)"\210\316\227\313\202\314\220\355\202\242", (u_int)"\214\334\217\344\214\264\202\314\220\355\202\242"
#endif
};
/* .rodata 12 B */
static const u_int bf_menu_VS[3] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"V.S.", (u_int)"Commander", (u_int)"Commander"
#else
    (u_int)"\202u\202r", (u_int)"\221\215\221\345\217\253", (u_int)"\221\215\221\345\217\253"
#endif
};
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
#if DW2_REGION >= DW2_REGION_US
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
/* .rodata 8 B */
static const u_int bf_gaiyo_okuri[] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Next", (u_int)"End"
#else
    (u_int)"\216\237\202\326", (u_int)"\217I\227\271"
#endif
};
/* .rodata 16 B */
static const u_int bf_jikan_moji[4] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Maximum time ", (u_int)" Minutes", (u_int)"'", (u_int)"\""
#else
    (u_int)"\220\247\214\300\216\236\212\324", (u_int)"\225\252", (u_int)"\201f", (u_int)"\201h"
#endif
};
/* .rodata 320 B */
static const u_int bf_shohai[80] = {
#if DW2_REGION >= DW2_REGION_US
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
/* .rodata 16 B */
static const u_int bf_moji[4] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Leader", (u_int)"Morale", (u_int)"Troops", (u_int)"Officers"
#else
    (u_int)"\214R\222c\222\267", (u_int)"\216m\213C", (u_int)"\225\272\227\315", (u_int)"\217\212\221\256\225\220\217\253"
#endif
};
/* .rodata 36 B */
static const u_int bf_bj_moji[9] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Points", (u_int)"Rank", (u_int)"Guards", (u_int)"Number",
    (u_int)"Rank", (u_int)"Class", (u_int)" ", (u_int)"00000",
#else
    (u_int)"\212l\223\276\225\220\214M", (u_int)"\212K\213\211", (u_int)"\214\354\211q\225\272", (u_int)"\220l\220\224",
    (u_int)"\212K\213\211", (u_int)"\217\314\215\206", (u_int)"\220l", (u_int)"00000",
#endif
    (u_int)"0"
};
/* .rodata 8 B */
static const u_int mode_moji[] = {
    (u_int)"MUSOU MODE", (u_int)" FREE MODE"
};
/* .sdata 4 B */
#if DW2_REGION >= DW2_REGION_US
static u_int voice_wait[1] = {
    0xffffffff
};
/* .sdata 4 B */
#endif
u_int bf_guntai_sonken[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Jian's Forces"
#else
    (u_int)"\221\267\214\230\214R"
#endif
};
/* .sdata 4 B */
u_int bf_guntai_sonkenC[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Jian's \033F3Forces"
#else
    (u_int)"\221\267\214\230\033F3\214R"
#endif
};
/* .sdata 8 B */
u_int bf_team[2] = {
    0x00000001
};
/* .sdata 8 B */
static u_int bf_data_max[2] = {
    0x0001869f, 0x00000008
};
/* .sdata 4 B */
static u_int now_loading_moji[1] = {
    (u_int)"NOW LOADING"
};
/* .sdata 4 B */
static u_int brbuf[1] = {
    0
};
/* .sdata 4 B */
static u_int sonkenJr_str[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Quan"
#else
    (u_int)"\221\267\214\240"
#endif
};
/* .sdata 4 B */
static u_int sonkenPp_str[1] = {
#if DW2_REGION >= DW2_REGION_US
    (u_int)"Sun Jian"
#else
    (u_int)"\221\267\214\230"
#endif
};
/* .sbss 4 B, size from next symbol */
#if DW2_REGION >= DW2_REGION_US
static u_char sym_counter_348[4] __asm__("counter.348");
#else
static u_char sym_counter_345[4] __asm__("counter.345");
#endif
/* .sbss 4 B, size from next symbol */
static u_char selgifcnt[4];
