/* Bri_init: m2c --valid-syntax mechanical draft (wave6/big2d); field accesses still raw offsets, types not recovered. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
typedef float f32; typedef double f64;
typedef int s128 __attribute__((mode(TI))); typedef unsigned int u128 __attribute__((mode(TI)));
#define NULL ((void *)0)
/*
 * This header contains macros emitted by m2c in "valid syntax" mode,
 * which can be enabled by passing `--valid-syntax` on the command line.
 *
 * In this mode, unhandled types and expressions are emitted as macros so
 * that the output is compilable without human intervention.
 */

#ifndef M2C_MACROS_H
#define M2C_MACROS_H

/* Unknown types */
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Unknown field access, like `*(type_ptr) &expr->unk_offset` */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

/* Bitwise (reinterpret) cast */
#define M2C_BITWISE(type, expr) ((type)(expr))

/* Unaligned reads */
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)

/* Unhandled instructions */
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)

#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)

/* Carry/overflow bits from partially-implemented instructions */
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)

/* Memcpy patterns */
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy

/* Sh2 control register loads/stores */
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)

#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)

#endif
M2C_UNK FlushCache();                        /* extern */
M2C_UNK KPutsStandard(); /* extern */
M2C_UNK ScaleMatrix();                  /* extern */
M2C_UNK SetAlphaEnv(); /* extern */
M2C_UNK SetCameraInt();                       /* extern */
M2C_UNK SetCameraPos();                /* extern */
M2C_UNK SetClearColor();   /* extern */
M2C_UNK SetView();                                  /* extern */
s32 check_on_game();                        /* extern */
M2C_UNK g_init_MatRotPos(); /* extern */
M2C_UNK g_init_SpriTex(); /* extern */
M2C_UNK g_init_briefing_back(); /* extern */
M2C_UNK g_init_briefing_stagename_back(); /* extern */
M2C_UNK g_make_mode_moji_vifgt();             /* extern */
M2C_UNK g_set_DefMenuEnv();                   /* extern */
M2C_UNK g_set_Matrix(); /* extern */
M2C_UNK g_set_smallmap_kyoten(); /* extern */
M2C_UNK get_jh_id();                    /* extern */
M2C_UNK init_fog_fab();                             /* extern */
M2C_UNK init_gour(); /* extern */
M2C_UNK make_stage_clip_matrix();                   /* extern */
M2C_UNK mem_lev_up();               /* extern */
void *memalign();                   /* extern */
M2C_UNK sceVu0LightColorMatrix(); /* extern */
M2C_UNK sceVu0MulMatrix();  /* extern */
M2C_UNK sceVu0NormalLightMatrix(); /* extern */
M2C_UNK sceVu0RotMatrix();      /* extern */
M2C_UNK sceVu0TransMatrix();    /* extern */
M2C_UNK set_army_data();                         /* extern */
M2C_UNK set_briefing_model();                /* extern */
M2C_UNK set_general_name_id(); /* extern */
M2C_UNK set_objalpha();                      /* extern */
M2C_UNK setup_View();                   /* extern */
extern M2C_UNK GR_TAG;
extern s64 LS5_TAG;
extern M2C_UNK SPTEX_TAG;
extern M2C_UNK bf_color0;
extern M2C_UNK bf_color1;
extern M2C_UNK bf_color2;
extern s32 bf_data_max;
extern M2C_UNK bf_g_xy;
extern M2C_UNK bf_light0;
extern M2C_UNK bf_light1;
extern M2C_UNK bf_light2;
extern M2C_UNK bf_obj_dir;
extern M2C_UNK bf_s_xy;
extern M2C_UNK bf_sp_data;
extern M2C_UNK bf_team;
extern void *brbuf;
extern s32 gResV_div;
extern s32 gScreenX;
extern M2C_UNK *gScreenY;
extern M2C_UNK group_info;
extern M2C_UNK gstatus;
extern M2C_UNK maindata;
extern M2C_UNK mem_lev_to;
extern s32 selgifcnt;
extern M2C_UNK situ_save_data;

void Bri_init(s32 arg0) {
    s8 sp[0x40] __attribute__((aligned(16)));
    f32 sp0;                                        /* compiler-managed */
    f32 sp4;                                        /* compiler-managed */
    f32 sp8;                                        /* compiler-managed */
    s32 spC;
    f32 sp40;
    M2C_UNK sp80;
    f32 spC0;
    f32 spC4;
    f32 spC8;
    f32 sp100;
    M2C_UNK sp140;
    f32 sp180;
    f32 sp184;
    f32 sp188;
    s32 sp190;
    s32 sp194;
    s32 sp198;
    s32 *sp19C;
    f32 *sp1A0;
    f32 *sp1A4;
    void *sp1A8;
    void *sp1AC;
    void *sp1B0;
    void *sp1B4;
    void *sp1B8;
    void *sp1BC;
    void *sp1C0;
    f32 *sp1C4;
    void *sp1C8;
    s32 sp1CC;
    M2C_UNK *var_a3;
    M2C_UNK *var_a3_2;
    f32 *temp_a0_3;
    f32 *temp_s0_3;
    f32 *temp_s0_4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    s32 var_t4;
    s16 temp_a0_6;
    s16 temp_a2_6;
    s16 temp_v1_10;
    s16 temp_v1_11;
    s16 temp_v1_13;
    s16 temp_v1_14;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s16 var_a4_3;
    s16 var_v0_10;
    s16 var_v0_11;
    s16 var_v0_12;
    s16 var_v0_6;
    s16 var_v0_7;
    s16 var_v0_9;
    s16 var_v1_2;
    s16 var_v1_3;
    s16 var_v1_4;
    s16 var_v1_5;
    s16 var_v1_6;
    s16 var_v1_7;
    s32 *temp_v1;
    s32 *var_s0;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_4;
    s32 temp_a0;
    s32 temp_a0_5;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a2_2;
    s32 temp_a2_5;
    s32 temp_a3_3;
    s32 temp_s0_5;
    s32 temp_s7;
    s32 temp_s7_2;
    s32 temp_s7_3;
    s32 temp_s7_4;
    s32 temp_s7_5;
    s32 temp_s7_6;
    s32 temp_s7_7;
    s32 temp_s7_8;
    s32 temp_s7_9;
    s32 temp_v0;
    s32 temp_v0_5;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a1_6;
    s32 var_a2;
    s32 var_a4;
    s32 var_a4_2;
    s32 var_a6;
    s32 var_s0_2;
    s32 var_s1_2;
    s32 var_s1_4;
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s6_3;
    s32 var_s6_4;
    s32 var_s6_5;
    s32 var_s7;
    s32 var_s7_2;
    s32 var_s7_3;
    s32 var_s7_4;
    s32 var_s7_5;
    s32 var_s7_6;
    s32 var_s7_7;
    s32 var_s8;
    s32 var_v0;
    s32 var_v0_5;
    s32 var_v0_8;
    s32 var_v1;
    s32 var_v1_8;
    s64 *var_t5;
    s64 temp_a0_7;
    s64 temp_a0_8;
    s64 temp_a2_3;
    s64 temp_a2_4;
    s64 temp_a5;
    s64 temp_a6;
    s64 temp_s0_7;
    s64 temp_s2_5;
    s64 temp_s3_4;
    s64 var_a6_2;
    u16 temp_v0_12;
    u16 var_a2_3;
    u16 var_a2_4;
    u16 var_a3_3;
    u16 var_a3_5;
    u16 var_a5_2;
    u32 var_s6_2;
    u8 temp_s7_10;
    void *temp_a0_2;
    void *temp_a0_4;
    void *temp_a1_3;
    void *temp_a1_6;
    void *temp_a2;
    void *temp_a3;
    void *temp_a3_2;
    void *temp_a4;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_6;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s1_3;
    void *temp_s1_4;
    void *temp_s1_5;
    void *temp_s2;
    void *temp_s2_2;
    void *temp_s2_3;
    void *temp_s2_4;
    void *temp_s3;
    void *temp_s3_2;
    void *temp_s3_3;
    void *temp_s4;
    void *temp_v0_10;
    void *temp_v0_11;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1_12;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_5;
    void *temp_v1_7;
    void *var_a2_2;
    void *var_a3_4;
    void *var_a5;
    void *var_a7;
    void *var_s0_3;
    void *var_s0_4;
    void *var_s0_5;
    void *var_s1;
    void *var_s1_3;
    void *var_s2_2;

    sp190 = arg0;
    var_s7 = 0;
    SetClearColor(0, 0, 0);
    brbuf = memalign(0x10, 0x6AB0);
    FlushCache(0);
    sp1C4 = &sp40;
    M2C_FIELD(brbuf, s32 *, 0x6620) = 6;
    temp_a4 = brbuf + 0x66D8;
    temp_a3 = brbuf + 0x66C0;
    var_a2 = 0;
    M2C_FIELD(brbuf, s32 *, 0x6618) = sp190;
    M2C_FIELD(brbuf, s32 *, 0x66B0) = -1;
    M2C_FIELD(brbuf, s32 *, 0x661C) = 0;
    M2C_FIELD(brbuf, s32 *, 0x6634) = 0;
    M2C_FIELD(brbuf, s32 *, 0x6624) = (s32) (M2C_FIELD(&maindata, s32 *, 0x3E98) == 1);
    M2C_FIELD(brbuf, s32 *, 0x6628) = 0;
    M2C_FIELD(brbuf, s32 *, 0x66B4) = -1;
    do {
        temp_v0 = var_a2 * 4;
        var_s7 += 1;
        temp_v1 = temp_a4 + temp_v0;
        var_a2 = var_s7;
        *temp_v1 = 0;
        *(s32 *)(temp_a3 + temp_v0) = 0;
    } while (var_s7 < 6);
    temp_s0 = brbuf;
    KPutsStandard(&maindata, -1, var_a2, temp_a3, temp_a4);
    var_s0 = temp_s0 + 0x404C;
    var_v0 = 0x31;
    do {
        *var_s0 = 0;
        var_v0 -= 1;
        var_s0 -= 4;
    } while (var_v0 >= 0);
    var_a1 = 0xB;
    var_v0_2 = brbuf + 0x671C;
    do {
        *var_v0_2 = -1;
        var_a1 -= 1;
        var_v0_2 -= 4;
    } while (var_a1 >= 0);
    var_a1_2 = 7;
    var_v0_3 = brbuf + 0x6A34;
    do {
        *var_v0_3 = -1;
        var_a1_2 -= 1;
        var_v0_3 -= 4;
    } while (var_a1_2 >= 0);
    var_v0_4 = brbuf + 0x6670;
    var_a1_3 = 1;
    do {
        *var_v0_4 = -1;
        var_a1_3 -= 1;
        var_v0_4 -= 4;
    } while (var_a1_3 >= 0);
    M2C_FIELD(brbuf, s32 *, 0x6650) = -1;
    M2C_FIELD(brbuf, s32 *, 0x6684) = 0;
    M2C_FIELD(brbuf, s32 *, 0x6680) = (s32) (M2C_FIELD(brbuf, s32 *, 0x6628) << 5);
    setup_View(-1, var_a1_3);
    SetView();
    make_stage_clip_matrix();
    init_fog_fab();
    M2C_FIELD(brbuf, s32 *, 0x4110) = 0;
    temp_s1 = brbuf + 0x4110;
    M2C_FIELD(temp_s1, s32 *, 4) = 0;
    temp_v0_2 = brbuf + 0x4120;
    M2C_FIELD(temp_s1, s32 *, 8) = 0;
    temp_s2 = brbuf + 0x4090;
    M2C_FIELD(temp_s1, f32 *, 0xC) = 1.0f;
    M2C_FIELD(brbuf, f32 *, 0x4120) = -400.0f;
    temp_s0_2 = brbuf + 0x40D0;
    M2C_FIELD(temp_v0_2, f32 *, 8) = -400.0f;
    M2C_FIELD(temp_v0_2, s32 *, 4) = 0;
    M2C_FIELD(temp_v0_2, f32 *, 0xC) = 1.0f;
    g_set_Matrix(brbuf + 0x4050, temp_s1, temp_v0_2, 0x3F800000);
    M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
    M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($v1) */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($v1) */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($v1) */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($v1) */);
    sceVu0RotMatrix(sp, sp1C4, temp_s1);
    sceVu0NormalLightMatrix(&sp80, &bf_light0, &bf_light1, (M2C_UNK *)0x3776C0);
    sceVu0MulMatrix(temp_s2, &sp80, sp);
    sceVu0LightColorMatrix(temp_s0_2, &bf_color0, &bf_color1, &bf_color2, 0x377700);
    FlushCache(0);
    temp_v0_3 = brbuf + 0x62F0;
    M2C_FIELD(brbuf, f32 *, 0x62F0) = 910.0f;
    temp_v1_2 = brbuf + 0x6300;
    M2C_FIELD(temp_v0_3, f32 *, 4) = 810.0f;
    M2C_FIELD(temp_v0_3, f32 *, 8) = 0.0f;
    M2C_FIELD(temp_v0_3, s32 *, 0xC) = 0;
    M2C_FIELD(brbuf, f32 *, 0x6300) = 0.0f;
    M2C_FIELD(temp_v1_2, f32 *, 4) = -20.0f;
    M2C_FIELD(temp_v1_2, f32 *, 0xC) = 1.0f;
    M2C_FIELD(temp_v1_2, f32 *, 8) = 0.0f;
    temp_f1 = M2C_FIELD(temp_v0_3, f32 *, 8);
    if (temp_f1 < -3.1415927f) {
        var_f0 = temp_f1 + 6.2831855f;
        goto block_14;
    }
    if (temp_f1 >= 3.1415927f) {
        var_f0 = temp_f1 - 6.2831855f;
block_14:
        M2C_FIELD(temp_v0_3, f32 *, 8) = var_f0;
    }
    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
    M2C_ERROR(/* unknown instruction: vcallms 0x0 */);
    sp0 = (M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */) * M2C_FIELD(brbuf, f32 *, 0x62F0)) + M2C_FIELD(brbuf, f32 *, 0x6300);
    sp4 = -M2C_FIELD(temp_v0_3, f32 *, 4) + M2C_FIELD(temp_v1_2, f32 *, 4);
    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
    M2C_ERROR(/* unknown instruction: vcallms 0x10 */);
    spC = 0x3F800000;
    sp8 = (M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */) * -M2C_FIELD(brbuf, f32 *, 0x62F0)) + M2C_FIELD(temp_v1_2, f32 *, 8);
    SetCameraPos(sp, temp_v0_3);
    SetCameraInt(temp_v1_2);
    SetView();
    make_stage_clip_matrix();
    var_a3 = (M2C_UNK *)0x370000;
    if (sp190 == 0) {
        set_army_data(sp190);
        var_a3 = &maindata;
    }
    var_s7_2 = 0;
    var_a1_4 = 0;
    M2C_FIELD(brbuf, s32 *, 0x6A7C) = (s32) M2C_FIELD(var_a3, u8 *, 0x3E90);
    do {
        temp_a1 = var_s7_2 * 0x10;
        temp_v0_4 = brbuf + (var_a1_4 * 4);
        M2C_FIELD(temp_v0_4, s32 *, 0x6720) = 0;
        M2C_FIELD(temp_v0_4, s32 *, 0x67F8) = 0;
        g_init_MatRotPos(brbuf + ((var_s7_2 << 6) + 0x4130), brbuf + (temp_a1 + 0x4EB0), brbuf + (temp_a1 + 0x5210), brbuf);
        var_s7_2 += 1;
        var_a1_4 = var_s7_2;
    } while (var_s7_2 < 0x36);
    var_s6 = 0;
    sp1A4 = &sp100;
    var_a0 = 0;
    do {
        get_jh_id(var_a0, 0);
        var_s4 = var_s6 * 0xC;
        sp1A0 = &sp180;
        var_s7_3 = 0;
        var_a1_5 = 0;
        sp194 = var_s6 * 0x1EC0;
        var_s8 = var_s4 * 0x10;
        sp198 = var_s6 * 0x4FB0;
        var_s5 = var_s4 * 4;
        sp19C = (var_s6 * 4) + &bf_team;
        sp1CC = var_s6 + 1;
loop_21:
        temp_v0_5 = check_on_game(var_s6, var_a1_5);
        if (temp_v0_5 >= 4) {
            temp_a0 = M2C_FIELD((sp194 + (var_s7_3 * 0x290) + &maindata), s32 *, 0x258);
            temp_s3 = sp198 + (&group_info + (temp_a0 * 0x50));
            var_v0_5 = temp_v0_5 < 5;
            if (M2C_FIELD(M2C_FIELD(temp_s3, void **, 0x4C), u8 *, 0x10) == 0) {
                M2C_FIELD(brbuf, s32 *, 0x66B4) = temp_a0;
                M2C_FIELD(brbuf, s32 *, 0x66B0) = var_s7_3;
                var_v0_5 = temp_v0_5 < 5;
            }
            if (var_v0_5 == 0) {
                M2C_FIELD((brbuf + var_s5), s32 *, 0x69B8) = temp_a0;
                if (sp190 != 0) {
                    if (M2C_FIELD(temp_s3, u8 *, 0x26) != 0) {
                        temp_v0_6 = brbuf + (var_s4 * 0x10);
                        M2C_FIELD(temp_v0_6, s32 *, 0x4EB0) = 0;
                        M2C_FIELD(temp_v0_6, s32 *, 0x4EB8) = 0;
                        M2C_FIELD(temp_v0_6, f32 *, 0x4EB4) = (f32) M2C_FIELD(temp_s3, f32 *, 0x18);
                        M2C_FIELD(temp_v0_6, f32 *, 0x4EBC) = 1.0f;
                        M2C_FIELD(temp_v0_6, f32 *, 0x5210) = (f32) ((M2C_FIELD(temp_s3, f32 *, 0) / 100.0f) - 400.0f);
                        M2C_FIELD(temp_v0_6, f32 *, 0x5218) = (f32) ((M2C_FIELD(temp_s3, f32 *, 4) / 100.0f) - 400.0f);
                        goto block_32;
                    }
                    goto block_48;
                }
                temp_v0_7 = M2C_FIELD(temp_s3, void **, 0x4C);
                if (M2C_FIELD(temp_v0_7, u8 *, 0xE) != 0) {
                    temp_v1_3 = brbuf + (var_s4 * 0x10);
                    M2C_FIELD(temp_v1_3, s32 *, 0x4EB0) = 0;
                    M2C_FIELD(temp_v1_3, f32 *, 0x5218) = (f32) ((f32) M2C_FIELD(temp_v0_7, u16 *, 2) - 400.0f);
                    M2C_FIELD(temp_v1_3, f32 *, 0x4EB4) = (f32) *((M2C_FIELD(temp_v0_7, u8 *, 4) * 4) + &bf_obj_dir);
                    M2C_FIELD(temp_v1_3, f32 *, 0x5210) = (f32) ((f32) M2C_FIELD(temp_v0_7, u16 *, 0) - 400.0f);
                    M2C_FIELD(temp_v1_3, s32 *, 0x4EB8) = 0;
                    M2C_FIELD(temp_v1_3, f32 *, 0x4EBC) = 1.0f;
block_32:
                    if (M2C_FIELD(M2C_FIELD(temp_s3, void **, 0x4C), u8 *, 0x10) == 0) {
                        temp_v0_8 = brbuf + var_s5;
                        M2C_FIELD(temp_v0_8, s32 *, 0x67F8) = 4;
                        M2C_FIELD(temp_v0_8, f32 *, 0x6540) = 1.0f;
                    } else {
                        var_f0_2 = 0.7f;
                        M2C_FIELD((brbuf + var_s5), s32 *, 0x67F8) = (s32) *sp19C;
                        if (M2C_FIELD(temp_s3, u8 *, 0x34) == 0) {
                            var_f0_2 = 1.0f;
                        }
                        *(f32 *)(brbuf + 0x6540 + var_s5) = var_f0_2;
                    }
                    temp_v1_4 = M2C_FIELD((brbuf + var_s5), s32 *, 0x67F8);
                    if (temp_v1_4 != 1) {
                        if (temp_v1_4 < 2) {
                            if (temp_v1_4 != 0) {
                                goto block_45;
                            }
                            var_f1 = -8.0f;
                            goto block_46;
                        }
                        var_s1 = brbuf + var_s8;
                        if (temp_v1_4 == 4) {
                            var_f1 = -12.0f;
                        } else {
block_45:
                            var_f1 = 0.0f - 6.0f;
                            goto block_46;
                        }
                    } else {
                        var_f1 = -10.0f;
block_46:
                        var_s1 = brbuf + var_s8;
                    }
                    M2C_FIELD(var_s1, f32 *, 0x5214) = var_f1;
                    temp_s2_2 = (var_s4 << 6) + brbuf;
                    temp_s1_2 = var_s1 + 0x4EB0;
                    temp_f0 = M2C_FIELD((brbuf + var_s5), f32 *, 0x6540);
                    temp_s0_3 = temp_s2_2 + 0x4130;
                    M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
                    M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
                    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
                    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
                    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s0) */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s0) */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s0) */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s0) */);
                    sp188 = temp_f0;
                    sp180 = temp_f0;
                    sp184 = temp_f0;
                    M2C_FIELD(sp1A0, f32 *, 0xC) = 1.0f;
                    ScaleMatrix(temp_s0_3, sp1A0);
                    sceVu0RotMatrix(temp_s0_3, temp_s0_3, temp_s1_2);
                    sceVu0TransMatrix(temp_s0_3, temp_s0_3, var_s1 + 0x5210);
                    M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
                    M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
                    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
                    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
                    M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($v0) */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($v0) */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($v0) */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($v0) */);
                    var_s4 += 1;
                    sceVu0RotMatrix(&spC0, sp1A4, temp_s1_2);
                    var_s8 += 0x10;
                    var_s5 += 4;
                    sceVu0NormalLightMatrix(&sp140, &bf_light0, &bf_light1, &bf_light2);
                    sceVu0MulMatrix(temp_s2_2 + 0x5570, &sp140, &spC0);
                    if (var_s4 < (sp1CC * 0xC)) {
                        goto block_48;
                    }
                } else {
                    goto block_48;
                }
            } else {
                goto block_48;
            }
        } else {
block_48:
            var_s7_3 += 1;
            var_a1_5 = var_s7_3;
            if (var_s7_3 < 0xC) {
                goto loop_21;
            }
        }
        var_s6 = sp1CC;
        var_a0 = var_s6;
    } while (var_s6 < 2);
    if (M2C_FIELD(brbuf, s32 *, 0x66B0) < 0) {
        var_s7_4 = 0;
        var_a1_6 = 0;
loop_52:
        temp_s3_2 = (var_a1_6 * 0x50) + &group_info;
        if (M2C_FIELD(M2C_FIELD(temp_s3_2, void **, 0x4C), u8 *, 0x10) != 0) {
            var_s7_4 = var_a1_6 + 1;
            var_a1_6 = var_s7_4;
            if (var_s7_4 < 0xFF) {
                goto loop_52;
            }
        } else {
            M2C_FIELD(brbuf, s32 *, 0x66B4) = var_s7_4;
            M2C_FIELD(brbuf, s32 *, 0x66B0) = 0xB;
            var_s0_2 = 0;
            var_s2 = 0;
loop_58:
            if (var_s2 < 0xC) {
                if (check_on_game(0, var_s2) >= 5) {
                    if (var_s2 != 0xB) {
                        var_s0_2 += 1;
                        goto block_57;
                    }
                } else {
block_57:
                    var_s2 += 1;
                    goto loop_58;
                }
            }
            M2C_FIELD((brbuf + (var_s0_2 * 4)), s32 *, 0x69B8) = var_s7_4;
            if (sp190 == 0) {
                temp_a0_2 = M2C_FIELD(temp_s3_2, void **, 0x4C);
                temp_v1_5 = brbuf + (var_s0_2 * 0x10);
                M2C_FIELD(temp_v1_5, s32 *, 0x4EB0) = 0;
                M2C_FIELD(temp_v1_5, s32 *, 0x4EB8) = 0;
                M2C_FIELD(temp_v1_5, f32 *, 0x5218) = (f32) ((f32) M2C_FIELD(temp_a0_2, u16 *, 2) - 400.0f);
                M2C_FIELD(temp_v1_5, f32 *, 0x4EB4) = (f32) *((M2C_FIELD(temp_a0_2, u8 *, 4) * 4) + &bf_obj_dir);
                M2C_FIELD(temp_v1_5, f32 *, 0x5210) = (f32) ((f32) M2C_FIELD(temp_a0_2, u16 *, 0) - 400.0f);
                M2C_FIELD(temp_v1_5, f32 *, 0x4EBC) = 1.0f;
            } else {
                temp_v0_9 = brbuf + (var_s0_2 * 0x10);
                M2C_FIELD(temp_v0_9, s32 *, 0x4EB0) = 0;
                M2C_FIELD(temp_v0_9, s32 *, 0x4EB8) = 0;
                M2C_FIELD(temp_v0_9, f32 *, 0x4EB4) = (f32) M2C_FIELD(temp_s3_2, f32 *, 0x18);
                M2C_FIELD(temp_v0_9, f32 *, 0x4EBC) = 1.0f;
                M2C_FIELD(temp_v0_9, f32 *, 0x5210) = (f32) ((M2C_FIELD(temp_s3_2, f32 *, 0) / 100.0f) - 400.0f);
                M2C_FIELD(temp_v0_9, f32 *, 0x5218) = (f32) ((M2C_FIELD(temp_s3_2, f32 *, 4) / 100.0f) - 400.0f);
            }
            temp_a1_2 = var_s0_2 * 4;
            temp_s1_3 = brbuf + (var_s0_2 * 0x10);
            temp_a0_3 = brbuf + 0x6540 + temp_a1_2;
            temp_s2_3 = (var_s0_2 << 6) + brbuf;
            *temp_a0_3 = 1.0f;
            M2C_FIELD(temp_s1_3, f32 *, 0x5214) = -12.0f;
            temp_f0_2 = *temp_a0_3;
            temp_s1_4 = temp_s1_3 + 0x4EB0;
            M2C_FIELD((brbuf + temp_a1_2), s32 *, 0x67F8) = 4;
            temp_s0_4 = temp_s2_3 + 0x4130;
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s0) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s0) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s0) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s0) */);
            spC8 = temp_f0_2;
            spC0 = temp_f0_2;
            spC4 = temp_f0_2;
            M2C_FIELD(&spC0, f32 *, 0xC) = 1.0f;
            ScaleMatrix(temp_s0_4, &spC0);
            sceVu0RotMatrix(temp_s0_4, temp_s0_4, temp_s1_4);
            sceVu0TransMatrix(temp_s0_4, temp_s0_4, temp_s1_3 + 0x5210);
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s6) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s6) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s6) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s6) */);
            sceVu0RotMatrix(sp, sp1C4, temp_s1_4);
            sceVu0NormalLightMatrix(&sp80, &bf_light0, &bf_light1, &bf_light2);
            sceVu0MulMatrix(temp_s2_3 + 0x5570, &sp80, sp);
        }
    }
    g_set_smallmap_kyoten(brbuf + 0x4130, brbuf + 0x4EB0, brbuf + 0x5210, brbuf + 0x6540, brbuf + 0x67F8, brbuf + 0x6720, brbuf + 0x68D0, brbuf + 0x5570);
    set_objalpha(0);
    set_briefing_model(0);
    M2C_FIELD(brbuf, s32 *, 0x6690) = 0;
    var_a3_2 = (M2C_UNK *)0x370000;
    if (sp190 == 1) {
        temp_a2 = brbuf + 0x6458;
        var_s7_5 = 0;
        var_v1 = 0;
        do {
            *(s32 *)(temp_a2 + (var_v1 * 4)) = 0;
            temp_a1_3 = (var_v1 * 0x110) + &situ_save_data;
            var_s7_5 += 1;
            if (M2C_FIELD(temp_a1_3, s8 *, 0) != 0) {
                temp_v1_6 = M2C_FIELD(brbuf, s32 *, 0x6690);
                temp_a0_4 = brbuf + (temp_v1_6 * 0x10);
                M2C_FIELD(temp_a0_4, s32 *, 0x6374) = 0;
                *(s32 *)(temp_a2 + (temp_v1_6 * 4)) = temp_a1_3;
                M2C_FIELD(brbuf, s32 *, 0x6690) = (s32) (temp_v1_6 + 1);
                M2C_FIELD(temp_a0_4, f32 *, 0x6370) = (f32) ((M2C_FIELD(temp_a1_3, f32 *, 0x100) / 100.0f) - 400.0f);
                M2C_FIELD(temp_a0_4, f32 *, 0x637C) = 1.0f;
                M2C_FIELD(temp_a0_4, f32 *, 0x6378) = (f32) ((M2C_FIELD(temp_a1_3, f32 *, 0x104) / 100.0f) - 400.0f);
            }
            var_v1 = var_s7_5;
        } while (var_s7_5 < 4);
        var_a3_2 = &maindata;
    }
    temp_a2_2 = -bf_data_max;
    temp_a1_4 = M2C_FIELD(var_a3_2, s32 *, 0x3DE8);
    temp_s7 = temp_a1_4 + M2C_FIELD(var_a3_2, s32 *, 0x3DE4);
    temp_s7_2 = (bf_data_max < temp_s7) ? bf_data_max : temp_s7;
    temp_s7_3 = (temp_s7_2 < temp_a2_2) ? temp_a2_2 : temp_s7_2;
    M2C_FIELD(brbuf, s32 *, 0x6A6C) = temp_s7_3;
    set_general_name_id(temp_s7_3, temp_a1_4, temp_a2_2, brbuf);
    temp_s7_4 = temp_s7_3 + M2C_FIELD(var_a3_2, s32 *, 0x3DE0);
    temp_a1_5 = -bf_data_max;
    temp_s7_5 = (bf_data_max < temp_s7_4) ? bf_data_max : temp_s7_4;
    M2C_FIELD(brbuf, s32 *, 0x6A74) = (s32) ((temp_s7_5 < temp_a1_5) ? temp_a1_5 : temp_s7_5);
    M2C_FIELD(brbuf, s32 *, 0x6A8C) = (s32) M2C_FIELD(var_a3_2, s32 *, 0x3E04);
    if (sp190 != 0) {
        M2C_FIELD(brbuf, s32 *, 0x6A80) = (s32) M2C_FIELD(var_a3_2, s32 *, 0x3DDC);
        M2C_FIELD(brbuf, s32 *, 0x6A84) = (s32) M2C_FIELD(var_a3_2, s32 *, 0x3DD4);
        M2C_FIELD(brbuf, s32 *, 0x6A88) = (s32) M2C_FIELD(var_a3_2, s32 *, 0x3DD8);
    } else {
        temp_v1_7 = (M2C_FIELD(brbuf, s32 *, 0x6A7C) * 0x30) + &gstatus;
        M2C_FIELD(brbuf, s32 *, 0x6A80) = (s32) M2C_FIELD(temp_v1_7, s16 *, 0x17B0);
        M2C_FIELD(brbuf, s32 *, 0x6A84) = (s32) M2C_FIELD(temp_v1_7, u8 *, 0x17B2);
        M2C_FIELD(brbuf, s32 *, 0x6A88) = (s32) M2C_FIELD(temp_v1_7, u8 *, 0x17B3);
    }
    mem_lev_up(M2C_FIELD(&maindata, s32 *, 0x3DE8) + M2C_FIELD(&maindata, s32 *, 0x3DE4), temp_a1_5, brbuf);
    M2C_FIELD(brbuf, s32 *, 0x6A94) = (s32) M2C_FIELD(&maindata, s32 *, 0x3E10);
    if (M2C_FIELD(&maindata, s32 *, 0x3E10) > 3) {
        M2C_FIELD(brbuf, s32 *, 0x6A94) = 3;
    }
    if (M2C_FIELD(brbuf, s32 *, 0x6A94) < 0) {
        M2C_FIELD(brbuf, s32 *, 0x6A94) = 0;
    }
    if (M2C_FIELD(brbuf, s32 *, 0x6618) == 0) {
        temp_s7_6 = (M2C_FIELD(brbuf, s32 *, 0x6A94) * 2) + 2;
        temp_s7_7 = (temp_s7_6 > 9) ? 9 : temp_s7_6;
        var_s7_6 = (temp_s7_7 <= 1) ? 2 : temp_s7_7;
    } else {
        temp_s7_8 = M2C_FIELD(((M2C_FIELD(&maindata, u8 *, 0x3E38) * 0x50) + &group_info), u8 *, 0x26) - 1;
        temp_s7_9 = (temp_s7_8 > 9) ? 9 : temp_s7_8;
        var_s7_6 = (temp_s7_9 <= -1) ? 0 : temp_s7_9;
    }
    M2C_FIELD(brbuf, s32 *, 0x6A78) = var_s7_6;
    M2C_FIELD(brbuf, s32 *, 0x6A70) = var_s7_6;
    M2C_FIELD(brbuf, s32 *, 0x6AA4) = (s32) M2C_FIELD(&maindata, s32 *, 0x3E14);
    temp_s7_10 = *((M2C_FIELD(&maindata, s32 *, 0x3E14) * 3) + &mem_lev_to);
    M2C_FIELD(brbuf, s32 *, 0x6A90) = (s32) (((s32) M2C_FIELD(&mem_lev_to, u8 *, 3) < (s32) temp_s7_10) + ((s32) M2C_FIELD(&mem_lev_to, u8 *, 6) < (s32) temp_s7_10) + ((s32) M2C_FIELD(&mem_lev_to, u8 *, 9) < (s32) temp_s7_10));
    M2C_FIELD(brbuf, s32 *, 0x6AA8) = (s32) M2C_FIELD(&maindata, s32 *, 0x3E18);
    temp_a0_5 = (M2C_FIELD(&maindata, s32 *, 0x3E1C) * 0x1E) + ((M2C_FIELD(&maindata, s32 *, 0x3E14) * 0xA) + 0x96);
    M2C_FIELD(brbuf, s32 *, 0x6A98) = temp_a0_5;
    M2C_FIELD(brbuf, s32 *, 0x6A9C) = (s32) ((M2C_FIELD(&maindata, s32 *, 0x3E20) * 0x1E) + 0x50);
    M2C_FIELD(brbuf, s32 *, 0x6AA0) = (s32) ((M2C_FIELD(&maindata, s32 *, 0x3E24) * 0x1E) + 0x50);
    if (temp_a0_5 > 0x190) {
        M2C_FIELD(brbuf, s32 *, 0x6A98) = 0x190;
    }
    if (M2C_FIELD(brbuf, s32 *, 0x6A98) < 0) {
        M2C_FIELD(brbuf, s32 *, 0x6A98) = 0;
    }
    if (M2C_FIELD(brbuf, s32 *, 0x6A9C) > 0xFF) {
        M2C_FIELD(brbuf, s32 *, 0x6A9C) = 0xFF;
    }
    if (M2C_FIELD(brbuf, s32 *, 0x6A9C) < 0) {
        M2C_FIELD(brbuf, s32 *, 0x6A9C) = 0;
    }
    if (M2C_FIELD(brbuf, s32 *, 0x6AA0) > 0xFF) {
        M2C_FIELD(brbuf, s32 *, 0x6AA0) = 0xFF;
    }
    if (M2C_FIELD(brbuf, s32 *, 0x6AA0) < 0) {
        M2C_FIELD(brbuf, s32 *, 0x6AA0) = 0;
    }
    var_s7_7 = 0;
    var_a0_2 = 0;
    do {
        var_s6_2 = 0;
        var_s1_2 = 0;
        g_set_DefMenuEnv(brbuf + ((var_a0_2 * 0x90) + 0x20A0));
        SetAlphaEnv((var_s7_7 * 0x90) + brbuf + 0x20E0, 2, 0x80, 0x80, 1);
        g_make_mode_moji_vifgt(brbuf + (var_s7_7 * 0x5A0));
        temp_s3_3 = brbuf + ((var_s7_7 * 0xD10) + 0x21C0);
        FlushCache(0);
        var_s0_3 = temp_s3_3 + 0x20;
        var_a3_3 = -0x10U;
        M2C_FIELD(temp_s3_3, s64 *, 0x10) = (s64) (M2C_FIELD(&SPTEX_TAG, s64 *, 0) + 0xE);
        var_a2_2 = (void *)7;
        M2C_FIELD(temp_s3_3, s32 *, 0) = 0x11000000;
        M2C_FIELD(temp_s3_3, s32 *, 0xC) = 0x500000D0;
        M2C_FIELD(temp_s3_3, s32 *, 8) = 0;
        M2C_FIELD(temp_s3_3, s32 *, 4) = 0;
        M2C_FIELD(temp_s3_3, s64 *, 0x18) = (s64) ((M2C_FIELD(&SPTEX_TAG, s64 *, 8) & ~0xF) | 7);
loop_100:
        g_init_SpriTex(var_s0_3, M2C_FIELD((&bf_sp_data + var_s1_2), s16 *, 0x10) + 0x50, var_a2_2, var_a3_3);
        temp_a3_2 = var_s1_2 + &bf_sp_data;
        sp0 = M2C_BITWISE(f32, M2C_FIELD(temp_a3_2, s16 *, 0));
        sp8 = M2C_BITWISE(f32, M2C_FIELD(temp_a3_2, s16 *, 4));
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_6 = M2C_FIELD(temp_a3_2, s16 *, 6);
            var_v1_2 = M2C_FIELD(temp_a3_2, s16 *, 2);
        } else {
            var_v0_6 = (s16) ((s32) ((u16) M2C_FIELD(temp_a3_2, s16 *, 6) << 0x10) >> 0x11);
            var_v1_2 = (s16) ((s32) ((u16) M2C_FIELD(temp_a3_2, s16 *, 2) << 0x10) >> 0x11);
        }
        spC = (s32) var_v0_6;
        sp4 = M2C_BITWISE(f32, var_v1_2);
        var_a5 = &bf_sp_data + 8;
        sp0 = (M2C_BITWISE(s32, sp0) + gScreenX) * 0x10;
        var_a4 = gScreenX;
        var_a3_3 = (u16) sp0;
        var_a6 = var_s6_2 < 3U;
        sp4 = (s32) (M2C_BITWISE(s32, sp4) + gScreenY) * 0x10;
        var_a2_2 = (var_s6_2 * 0x12) + var_a5;
        M2C_FIELD(var_s0_3, u16 *, 0x20) = var_a3_3;
        sp8 = (M2C_BITWISE(s32, sp8) + var_a4) * 0x10;
        spC = (s32) (var_v0_6 + gScreenY) * 0x10;
        M2C_FIELD(var_s0_3, u16 *, 0x22) = (u16) sp4;
        M2C_FIELD(var_s0_3, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(var_s0_3, u16 *, 0x30) = (u16) sp8;
        M2C_FIELD(var_s0_3, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(var_s0_3, u16 *, 0x32) = (u16) spC;
        sp0 = M2C_FIELD(var_a2_2, s16 *, 0) * 0x10;
        sp8 = M2C_FIELD(var_a2_2, s16 *, 4) * 0x10;
        sp4 = M2C_FIELD(var_a2_2, s16 *, 2) * 0x10;
        M2C_FIELD(var_s0_3, u16 *, 0x18) = (u16) sp0;
        spC = M2C_FIELD(var_a2_2, s16 *, 6) * 0x10;
        M2C_FIELD(var_s0_3, u16 *, 0x1A) = (u16) sp4;
        M2C_FIELD(var_s0_3, u16 *, 0x28) = (u16) sp8;
        M2C_FIELD(var_s0_3, u16 *, 0x2A) = (u16) spC;
        if (var_a6 != 0) {
            M2C_FIELD(var_s0_3, s64 *, 0x10) = (s64) ((((1 << 0x10) | 0x8060) << 0x10) | 0x6060);
        }
        var_s6_2 += 1;
        var_s1_2 += 0x12;
        var_s0_3 += 0x40;
        if ((s32) var_s6_2 < 0xE) {
            goto loop_100;
        }
        M2C_FIELD(temp_s3_3, s64 *, 0x3A0) = (s64) (M2C_FIELD(&SPTEX_TAG, s64 *, -0x2AB0) + 0x12);
        var_s6_3 = 0;
        sp1A8 = temp_s3_3 + 0x890;
        sp1AC = temp_s3_3 + 0x930;
        temp_s4 = temp_s3_3 + 0x840;
        sp1B4 = temp_s3_3 + 0x9D0;
        sp1B0 = temp_s3_3 + 0x980;
        var_a3_4 = temp_s3_3 + 0xB20;
        sp1B8 = temp_s3_3 + 0xA20;
        sp1C8 = temp_s3_3 + 0xBD0;
        sp1C0 = var_a3_4;
        M2C_FIELD(temp_s3_3, s64 *, 0x3A8) = (s64) ((M2C_FIELD((&SPTEX_TAG - 0x2AB0), s64 *, 8) & ~0xF) | 7);
        sp1BC = temp_s3_3 + 0xB10;
loop_107:
        temp_s0_5 = var_s6_3 * 0x12;
        temp_s2_4 = temp_s3_3 + ((var_s6_3 << 6) + 0x3B0);
        g_init_SpriTex(temp_s2_4, M2C_FIELD((&bf_s_xy + temp_s0_5), s16 *, 0x10) + 0x50, var_a2_2, (u16) var_a3_4, (s64) var_a4, (u16) var_a5, var_a6);
        temp_s0_6 = temp_s0_5 + &bf_s_xy;
        sp0 = M2C_BITWISE(f32, M2C_FIELD(temp_s0_6, s16 *, 0));
        sp8 = M2C_BITWISE(f32, M2C_FIELD(temp_s0_6, s16 *, 4));
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_7 = M2C_FIELD(temp_s0_6, s16 *, 6);
            var_v1_3 = M2C_FIELD(temp_s0_6, s16 *, 2);
        } else {
            var_v0_7 = (s16) ((s32) ((u16) M2C_FIELD(temp_s0_6, s16 *, 6) << 0x10) >> 0x11);
            var_v1_3 = (s16) ((s32) ((u16) M2C_FIELD(temp_s0_6, s16 *, 2) << 0x10) >> 0x11);
        }
        spC = (s32) var_v0_7;
        sp4 = M2C_BITWISE(f32, var_v1_3);
        switch (var_s6_3) {
        case 6:
            var_a0_3 = 0x190;
            var_v0_8 = M2C_FIELD(brbuf, s32 *, 0x6A80);
block_118:
            sp8 = M2C_BITWISE(s32, sp0) + (((s32) (var_v0_8 * 0x15) / var_a0_3) * 6);
            break;
        case 7:
            var_a0_3 = 0xFF;
            var_v0_8 = M2C_FIELD(brbuf, s32 *, 0x6A84);
            goto block_118;
        case 8:
            var_a0_3 = 0xFF;
            var_v0_8 = M2C_FIELD(brbuf, s32 *, 0x6A88);
            goto block_118;
        case 9:
            var_a0_3 = 0x190;
            var_v0_8 = M2C_FIELD(brbuf, s32 *, 0x6A98);
            goto block_118;
        case 10:
            var_a0_3 = 0xFF;
            var_v0_8 = M2C_FIELD(brbuf, s32 *, 0x6A9C);
            goto block_118;
        case 11:
            var_a0_3 = 0xFF;
            var_v0_8 = M2C_FIELD(brbuf, s32 *, 0x6AA0);
            goto block_118;
        }
        var_a6 = 0xFFF8;
        sp0 = (M2C_BITWISE(s32, sp0) + gScreenX) * 0x10;
        var_a5 = (void *) (u16) sp0;
        sp4 = (s32) (M2C_BITWISE(s32, sp4) + gScreenY) * 0x10;
        var_a2_2 = (var_s6_3 * 0x12) + (&bf_s_xy + 8);
        var_s6_3 += 1;
        var_a3_4 = (void *) (var_s6_3 < 0x12);
        M2C_FIELD(temp_s2_4, s16 *, 0x20) = (s16) var_a5;
        sp8 = (sp8 + gScreenX) * 0x10;
        spC = (s32) (spC + gScreenY) * 0x10;
        var_a4 = (s32) (0x8000 << 0x11);
        M2C_FIELD(temp_s2_4, u16 *, 0x22) = (u16) sp4;
        M2C_FIELD(temp_s2_4, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(temp_s2_4, u16 *, 0x30) = (u16) sp8;
        M2C_FIELD(temp_s2_4, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(temp_s2_4, u16 *, 0x32) = (u16) spC;
        sp0 = M2C_FIELD(var_a2_2, s16 *, 0) * 0x10;
        sp8 = M2C_FIELD(var_a2_2, s16 *, 4) * 0x10;
        sp4 = M2C_FIELD(var_a2_2, s16 *, 2) * 0x10;
        M2C_FIELD(temp_s2_4, u16 *, 0x18) = (u16) sp0;
        spC = M2C_FIELD(var_a2_2, s16 *, 6) * 0x10;
        M2C_FIELD(temp_s2_4, u16 *, 0x1A) = (u16) sp4;
        M2C_FIELD(temp_s2_4, u16 *, 0x28) = (u16) sp8;
        M2C_FIELD(temp_s2_4, s64 *, 0x10) = (s64) var_a4;
        M2C_FIELD(temp_s2_4, u16 *, 0x2A) = (u16) spC;
        if (var_a3_4 != NULL) {
            goto loop_107;
        }
        M2C_FIELD(temp_s3_3, s64 *, 0x830) = (s64) (M2C_FIELD(&GR_TAG, s64 *, 0) + 9);
        M2C_FIELD(temp_s3_3, s64 *, 0x838) = (s64) M2C_FIELD(&GR_TAG, s64 *, 8);
        init_gour(temp_s4, 1, &GR_TAG, (u16) var_a3_4, (s64) var_a4, (u16) var_a5, 0xFFF8);
        sp0 = M2C_BITWISE(f32, M2C_FIELD(&bf_g_xy, s16 *, 0));
        sp8 = M2C_BITWISE(f32, M2C_FIELD(&bf_g_xy, s16 *, 4));
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_9 = M2C_FIELD(&bf_g_xy, s16 *, 6);
            var_v1_4 = M2C_FIELD(&bf_g_xy, s16 *, 2);
        } else {
            var_v0_9 = (s16) ((s32) ((u16) M2C_FIELD(&bf_g_xy, s16 *, 6) << 0x10) >> 0x11);
            var_v1_4 = (s16) ((s32) ((u16) M2C_FIELD(&bf_g_xy, s16 *, 2) << 0x10) >> 0x11);
        }
        spC = (s32) var_v0_9;
        sp4 = M2C_BITWISE(f32, var_v1_4);
        var_a5_2 = 0xFFF8;
        var_a6_2 = 0x8000 << 0x11;
        var_a7 = &bf_g_xy + 0x18;
        sp0 = (M2C_BITWISE(s32, sp0) + gScreenX) * 0x10;
        var_a2_3 = (u16) sp0;
        var_a3_5 = var_s7_7 << 8;
        var_a4_2 = gScreenX;
        var_t4 = var_a3_5 + 0x3CC0;
        M2C_FIELD(temp_s4, u16 *, 0x10) = var_a2_3;
        var_s0_4 = var_a7;
        sp4 = (s32) (M2C_BITWISE(s32, sp4) + gScreenY) * 0x10;
        sp8 = (M2C_BITWISE(s32, sp8) + var_a4_2) * 0x10;
        spC = (s32) (spC + gScreenY) * 0x10;
        M2C_FIELD(temp_s4, u16 *, 0x12) = (u16) sp4;
        var_t5 = &LS5_TAG;
        M2C_FIELD(temp_s4, s32 *, 0x14) = 0xFFF8;
        var_s6_4 = 0;
        temp_s2_5 = 0x8000 << 0x11;
        M2C_FIELD(temp_s4, u16 *, 0x20) = (u16) sp8;
        M2C_FIELD(temp_s4, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(temp_s4, u16 *, 0x22) = (u16) sp4;
        M2C_FIELD(temp_s4, u16 *, 0x30) = (u16) sp0;
        M2C_FIELD(temp_s4, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(temp_s4, u16 *, 0x32) = (u16) spC;
        M2C_FIELD(temp_s4, u16 *, 0x40) = (u16) sp8;
        M2C_FIELD(temp_s4, s32 *, 0x44) = 0xFFF8;
        M2C_FIELD(temp_s4, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(temp_s4, s64 *, 0x38) = var_a6_2;
        M2C_FIELD(temp_s4, s64 *, 0x28) = var_a6_2;
        M2C_FIELD(temp_s4, s64 *, 8) = var_a6_2;
        M2C_FIELD(temp_s4, s64 *, 0x18) = var_a6_2;
loop_124:
        temp_s1_5 = temp_s3_3 + ((var_s6_4 * 0x50) + 0xA70);
        init_gour(temp_s1_5, 1, (M2C_UNK *) var_a2_3, var_a3_5, (s64) var_a4_2, var_a5_2, var_a6_2, (s32) var_a7);
        sp0 = M2C_BITWISE(f32, M2C_FIELD(var_s0_4, s16 *, 0));
        sp8 = M2C_BITWISE(f32, M2C_FIELD(var_s0_4, s16 *, 4));
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_10 = M2C_FIELD(var_s0_4, s16 *, 2);
            var_v1_5 = M2C_FIELD(var_s0_4, s16 *, 6);
        } else {
            var_v0_10 = (s16) ((s32) ((u16) M2C_FIELD(var_s0_4, s16 *, 2) << 0x10) >> 0x11);
            var_v1_5 = (s16) ((s32) ((u16) M2C_FIELD(var_s0_4, s16 *, 6) << 0x10) >> 0x11);
        }
        sp4 = M2C_BITWISE(f32, var_v0_10);
        spC = (s32) var_v1_5;
        var_a6_2 = var_s6_4 << 7;
        var_a5_2 = 0x11000000;
        sp0 = (M2C_BITWISE(s32, sp0) + gScreenX) * 0x10;
        var_a4_2 = 0x50000007;
        var_s6_4 += 1;
        M2C_FIELD(temp_s1_5, u16 *, 0x10) = (u16) sp0;
        var_a7 = (void *) (var_s6_4 < 2);
        sp4 = (s32) (M2C_BITWISE(s32, sp4) + gScreenY) * 0x10;
        sp8 = (M2C_BITWISE(s32, sp8) + gScreenX) * 0x10;
        spC = (s32) (var_v1_5 + gScreenY) * 0x10;
        M2C_FIELD(temp_s1_5, u16 *, 0x12) = (u16) sp4;
        M2C_FIELD(temp_s1_5, s32 *, 0x14) = 0xFFF0;
        M2C_FIELD(temp_s1_5, u16 *, 0x20) = (u16) sp8;
        M2C_FIELD(temp_s1_5, s32 *, 0x24) = 0xFFF0;
        M2C_FIELD(temp_s1_5, u16 *, 0x22) = (u16) sp4;
        M2C_FIELD(temp_s1_5, u16 *, 0x30) = (u16) sp0;
        M2C_FIELD(temp_s1_5, s32 *, 0x34) = 0xFFF0;
        M2C_FIELD(temp_s1_5, u16 *, 0x32) = (u16) spC;
        M2C_FIELD(temp_s1_5, u16 *, 0x40) = (u16) sp8;
        M2C_FIELD(temp_s1_5, s32 *, 0x44) = 0xFFF0;
        M2C_FIELD(temp_s1_5, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(temp_s1_5, s64 *, 0x38) = temp_s2_5;
        M2C_FIELD(temp_s1_5, s64 *, 0x28) = temp_s2_5;
        M2C_FIELD(temp_s1_5, s64 *, 8) = temp_s2_5;
        M2C_FIELD(temp_s1_5, s64 *, 0x18) = temp_s2_5;
        temp_v0_10 = brbuf + var_t4 + var_a6_2;
        M2C_FIELD(temp_v0_10, s64 *, 0x10) = (s64) LS5_TAG;
        M2C_FIELD(temp_v0_10, s32 *, 0) = 0x11000000;
        M2C_FIELD(temp_v0_10, s64 *, 0x20) = 0x30A;
        M2C_FIELD(temp_v0_10, s32 *, 0xC) = 0x50000007;
        M2C_FIELD(temp_v0_10, s64 *, 0x18) = (s64) M2C_FIELD(var_t5, s64 *, 8);
        M2C_FIELD(temp_v0_10, s32 *, 4) = 0;
        M2C_FIELD(temp_v0_10, s32 *, 8) = 0;
        var_a3_5 = (u16) gScreenY;
        M2C_FIELD(temp_v0_10, s32 *, 0x34) = 0xFFF8;
        temp_v1_8 = (gScreenX + M2C_FIELD(var_s0_4, s16 *, 0)) * 0x10;
        M2C_FIELD(temp_v0_10, s32 *, 0x74) = 0xFFF8;
        M2C_FIELD(temp_v0_10, s16 *, 0x70) = temp_v1_8;
        M2C_FIELD(temp_v0_10, s16 *, 0x30) = temp_v1_8;
        temp_v1_9 = (var_a3_5 + ((s16) M2C_FIELD(var_s0_4, s16 *, 2) / (s32) gResV_div)) * 0x10;
        M2C_FIELD(temp_v0_10, s16 *, 0x32) = temp_v1_9;
        M2C_FIELD(temp_v0_10, s16 *, 0x72) = temp_v1_9;
        M2C_FIELD(temp_v0_10, s16 *, 0x42) = temp_v1_9;
        M2C_FIELD(temp_v0_10, s32 *, 0x44) = 0xFFF8;
        temp_v1_10 = (gScreenX + M2C_FIELD(var_s0_4, s16 *, 4)) * 0x10;
        M2C_FIELD(temp_v0_10, s16 *, 0x40) = temp_v1_10;
        var_a2_3 = (u16) gScreenY;
        M2C_FIELD(temp_v0_10, s16 *, 0x50) = temp_v1_10;
        M2C_FIELD(temp_v0_10, s32 *, 0x54) = 0xFFF8;
        temp_v1_11 = (var_a2_3 + ((s16) M2C_FIELD(var_s0_4, s16 *, 6) / (s32) gResV_div)) * 0x10;
        M2C_FIELD(temp_v0_10, s16 *, 0x52) = temp_v1_11;
        temp_a0_6 = M2C_FIELD(var_s0_4, s16 *, 0);
        M2C_FIELD(temp_v0_10, s16 *, 0x62) = temp_v1_11;
        var_s0_4 += 8;
        M2C_FIELD(temp_v0_10, s64 *, 0x68) = temp_s2_5;
        M2C_FIELD(temp_v0_10, s32 *, 0x64) = 0xFFF8;
        M2C_FIELD(temp_v0_10, s16 *, 0x60) = (s16) ((gScreenX + temp_a0_6) * 0x10);
        M2C_FIELD(temp_v0_10, s64 *, 0x28) = temp_s2_5;
        M2C_FIELD(temp_v0_10, s64 *, 0x38) = temp_s2_5;
        M2C_FIELD(temp_v0_10, s64 *, 0x48) = temp_s2_5;
        M2C_FIELD(temp_v0_10, s64 *, 0x58) = temp_s2_5;
        if (var_a7 != NULL) {
            goto loop_124;
        }
        g_init_briefing_stagename_back(sp1A8, gScreenX, (M2C_UNK *) var_a2_3, (M2C_UNK *) var_a3_5, 0x50000007, 0x11000000, var_a6_2, (s32) var_a7);
        init_gour(sp1AC, 1);
        sp0 = 0.0f;
        temp_a2_3 = (((1 << 0x10) | 0x8060) << 0x10) | 0x6060;
        sp4 = 0.0f;
        temp_a0_7 = 0xC010 << 0x11;
        spC = 0;
        M2C_FIELD(sp1AC, u16 *, 0x10) = M2C_BITWISE(u16, sp0);
        sp8 = 0.0f;
        M2C_FIELD(sp1AC, s32 *, 0x14) = 0xFFF8;
        M2C_FIELD(sp1AC, u16 *, 0x12) = M2C_BITWISE(u16, sp4);
        M2C_FIELD(sp1AC, u16 *, 0x20) = M2C_BITWISE(u16, sp8);
        M2C_FIELD(sp1AC, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(sp1AC, u16 *, 0x22) = M2C_BITWISE(u16, sp4);
        M2C_FIELD(sp1AC, u16 *, 0x30) = M2C_BITWISE(u16, sp0);
        M2C_FIELD(sp1AC, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(sp1AC, u16 *, 0x32) = (u16) spC;
        M2C_FIELD(sp1AC, u16 *, 0x40) = M2C_BITWISE(u16, sp8);
        M2C_FIELD(sp1AC, s64 *, 0x38) = temp_a0_7;
        M2C_FIELD(sp1AC, s64 *, 0x28) = temp_a0_7;
        M2C_FIELD(sp1AC, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(sp1AC, s64 *, 0x18) = temp_a2_3;
        M2C_FIELD(sp1AC, s32 *, 0x44) = 0xFFF8;
        M2C_FIELD(sp1AC, s64 *, 8) = temp_a2_3;
        init_gour(sp1B0, 1, (M2C_UNK *) temp_a2_3);
        temp_a0_8 = M2C_FIELD(sp1B0, s64 *, -0x48);
        M2C_FIELD(sp1B0, u16 *, 0x10) = M2C_BITWISE(u16, sp0);
        temp_a2_4 = M2C_FIELD(sp1B0, s64 *, -0x28);
        M2C_FIELD(sp1B0, s32 *, 0x14) = 0xFFF8;
        M2C_FIELD(sp1B0, u16 *, 0x12) = M2C_BITWISE(u16, sp4);
        M2C_FIELD(sp1B0, u16 *, 0x20) = M2C_BITWISE(u16, sp8);
        M2C_FIELD(sp1B0, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(sp1B0, u16 *, 0x22) = M2C_BITWISE(u16, sp4);
        M2C_FIELD(sp1B0, u16 *, 0x30) = M2C_BITWISE(u16, sp0);
        M2C_FIELD(sp1B0, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(sp1B0, u16 *, 0x32) = (u16) spC;
        M2C_FIELD(sp1B0, u16 *, 0x40) = M2C_BITWISE(u16, sp8);
        M2C_FIELD(sp1B0, s64 *, 0x38) = temp_a0_8;
        M2C_FIELD(sp1B0, s64 *, 0x28) = temp_a0_8;
        M2C_FIELD(sp1B0, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(sp1B0, s32 *, 0x44) = 0xFFF8;
        M2C_FIELD(sp1B0, s64 *, 0x18) = temp_a2_4;
        M2C_FIELD(sp1B0, s64 *, 8) = temp_a2_4;
        init_gour(sp1B4, 1, (M2C_UNK *) temp_a2_4);
        temp_v0_11 = &bf_g_xy + 8;
        sp0 = M2C_BITWISE(f32, M2C_FIELD(&bf_g_xy, s16 *, 8));
        sp8 = M2C_BITWISE(f32, M2C_FIELD(temp_v0_11, s16 *, 4));
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_11 = M2C_FIELD(temp_v0_11, s16 *, 6);
            var_v1_6 = M2C_FIELD(temp_v0_11, s16 *, 2);
        } else {
            var_v0_11 = (s16) ((s32) ((u16) M2C_FIELD(temp_v0_11, s16 *, 6) << 0x10) >> 0x11);
            var_v1_6 = (s16) ((s32) ((u16) M2C_FIELD(temp_v0_11, s16 *, 2) << 0x10) >> 0x11);
        }
        spC = (s32) var_v0_11;
        sp4 = M2C_BITWISE(f32, var_v1_6);
        temp_a6 = 0x8000 << 0x11;
        sp0 = (M2C_BITWISE(s32, sp0) + gScreenX) * 0x10;
        temp_a2_5 = (s32) (M2C_BITWISE(s32, sp4) + gScreenY) * 0x10;
        M2C_FIELD(sp1B4, u16 *, 0x10) = (u16) sp0;
        sp4 = temp_a2_5;
        sp8 = (M2C_BITWISE(s32, sp8) + gScreenX) * 0x10;
        spC = (s32) (spC + gScreenY) * 0x10;
        M2C_FIELD(sp1B4, u16 *, 0x12) = (u16) sp4;
        M2C_FIELD(sp1B4, s32 *, 0x14) = 0xFFF8;
        M2C_FIELD(sp1B4, u16 *, 0x20) = (u16) sp8;
        M2C_FIELD(sp1B4, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(sp1B4, u16 *, 0x22) = (u16) sp4;
        M2C_FIELD(sp1B4, u16 *, 0x30) = (u16) sp0;
        M2C_FIELD(sp1B4, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(sp1B4, u16 *, 0x32) = (u16) spC;
        M2C_FIELD(sp1B4, u16 *, 0x40) = (u16) sp8;
        M2C_FIELD(sp1B4, s32 *, 0x44) = 0xFFF8;
        M2C_FIELD(sp1B4, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(sp1B4, s64 *, 0x38) = temp_a6;
        M2C_FIELD(sp1B4, s64 *, 0x28) = temp_a6;
        M2C_FIELD(sp1B4, s64 *, 8) = temp_a6;
        M2C_FIELD(sp1B4, s64 *, 0x18) = temp_a6;
        init_gour(sp1B8, 1, (M2C_UNK *) temp_a2_5, (u16) sp0, (s64) gScreenX, 0xFFF8U, temp_a6);
        temp_v1_12 = &bf_g_xy + 0x10;
        sp0 = M2C_BITWISE(f32, M2C_FIELD(&bf_g_xy, s16 *, 0x10));
        sp8 = M2C_BITWISE(f32, M2C_FIELD(temp_v1_12, s16 *, 4));
        if (((gResV_div > 0) ? gResV_div : 1) == 1) {
            var_v0_12 = M2C_FIELD(temp_v1_12, s16 *, 6);
            var_v1_7 = M2C_FIELD(temp_v1_12, s16 *, 2);
        } else {
            var_v0_12 = (s16) ((s32) ((u16) M2C_FIELD(temp_v1_12, s16 *, 6) << 0x10) >> 0x11);
            var_v1_7 = (s16) ((s32) ((u16) M2C_FIELD(temp_v1_12, s16 *, 2) << 0x10) >> 0x11);
        }
        spC = (s32) var_v0_12;
        sp4 = M2C_BITWISE(f32, var_v1_7);
        sp0 = (M2C_BITWISE(s32, sp0) + gScreenX) * 0x10;
        temp_a5 = 0x8000 << 0x11;
        M2C_FIELD(sp1B8, u16 *, 0x10) = (u16) sp0;
        temp_s0_7 = 0x8000 << 0x11;
        sp4 = (s32) (M2C_BITWISE(s32, sp4) + gScreenY) * 0x10;
        sp8 = (M2C_BITWISE(s32, sp8) + gScreenX) * 0x10;
        spC = (s32) (spC + gScreenY) * 0x10;
        M2C_FIELD(sp1B8, u16 *, 0x12) = (u16) sp4;
        var_s6_5 = 3;
        M2C_FIELD(sp1B8, s32 *, 0x14) = 0xFFF8;
        M2C_FIELD(sp1B8, u16 *, 0x20) = (u16) sp8;
        M2C_FIELD(sp1B8, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(sp1B8, u16 *, 0x22) = (u16) sp4;
        M2C_FIELD(sp1B8, u16 *, 0x30) = (u16) sp0;
        M2C_FIELD(sp1B8, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(sp1B8, u16 *, 0x32) = (u16) spC;
        M2C_FIELD(sp1B8, u16 *, 0x40) = (u16) sp8;
        M2C_FIELD(sp1B8, s32 *, 0x44) = 0xFFF8;
        M2C_FIELD(sp1B8, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(sp1B8, s64 *, 0x38) = temp_a5;
        M2C_FIELD(sp1B8, s64 *, 0x28) = temp_a5;
        M2C_FIELD(sp1B8, s64 *, 8) = temp_a5;
        M2C_FIELD(sp1B8, s64 *, 0x18) = temp_a5;
        var_s1_3 = sp1C8;
        M2C_FIELD(temp_s3_3, s64 *, 0xBC0) = (s64) (M2C_FIELD(&GR_TAG, s64 *, 0) + 4);
        M2C_FIELD(temp_s3_3, s64 *, 0xBC8) = (s64) M2C_FIELD(&GR_TAG, s64 *, 8);
loop_135:
        init_gour(var_s1_3, 1);
        var_s6_5 -= 1;
        sp0 = 0.0f;
        sp4 = 0.0f;
        spC = 0;
        M2C_FIELD(var_s1_3, u16 *, 0x10) = M2C_BITWISE(u16, sp0);
        sp8 = 0.0f;
        M2C_FIELD(var_s1_3, s32 *, 0x14) = 0xFFF8;
        M2C_FIELD(var_s1_3, u16 *, 0x12) = M2C_BITWISE(u16, sp4);
        M2C_FIELD(var_s1_3, u16 *, 0x20) = M2C_BITWISE(u16, sp8);
        M2C_FIELD(var_s1_3, s32 *, 0x24) = 0xFFF8;
        M2C_FIELD(var_s1_3, u16 *, 0x22) = M2C_BITWISE(u16, sp4);
        M2C_FIELD(var_s1_3, u16 *, 0x30) = M2C_BITWISE(u16, sp0);
        M2C_FIELD(var_s1_3, s32 *, 0x34) = 0xFFF8;
        M2C_FIELD(var_s1_3, u16 *, 0x32) = (u16) spC;
        M2C_FIELD(var_s1_3, u16 *, 0x40) = M2C_BITWISE(u16, sp8);
        M2C_FIELD(var_s1_3, s32 *, 0x44) = 0xFFF8;
        M2C_FIELD(var_s1_3, u16 *, 0x42) = (u16) spC;
        M2C_FIELD(var_s1_3, s64 *, 0x38) = temp_s0_7;
        M2C_FIELD(var_s1_3, s64 *, 0x28) = temp_s0_7;
        M2C_FIELD(var_s1_3, s64 *, 0x18) = temp_s0_7;
        M2C_FIELD(var_s1_3, s64 *, 8) = temp_s0_7;
        var_s1_3 += 0x50;
        if (var_s6_5 >= 0) {
            goto loop_135;
        }
        var_s0_5 = sp1C0;
        selgifcnt = 1;
        M2C_FIELD(temp_s3_3, s64 *, 0xB10) = (s64) (M2C_FIELD(&GR_TAG, s64 *, 0) + 2);
        var_s2_2 = &bf_sp_data + 0x36;
        var_s1_4 = 0;
        temp_s3_4 = 0x8000 << 0x11;
        M2C_FIELD(sp1BC, s64 *, 8) = (s64) M2C_FIELD(&GR_TAG, s64 *, 8);
loop_137:
        init_gour(var_s0_5, 1);
        temp_v1_13 = M2C_FIELD(var_s2_2, s16 *, 0);
        if (var_s1_4 >= selgifcnt) {
            var_v1_8 = gScreenX + (temp_v1_13 + 0x10);
        } else {
            var_v1_8 = gScreenX + temp_v1_13;
        }
        if (var_s1_4 < selgifcnt) {
            var_a2_4 = (var_v1_8 + 0x10) * 0x10;
        } else {
            var_a2_4 = var_v1_8 * 0x10;
        }
        var_a4_3 = var_v1_8 * 0x10;
        if (var_s1_4 >= selgifcnt) {
            var_a4_3 = (var_v1_8 + 0x10) * 0x10;
        }
        var_s1_4 += 1;
        temp_a3_3 = var_s1_4 < 2;
        M2C_FIELD(var_s0_5, u16 *, 0x10) = var_a2_4;
        M2C_FIELD(var_s0_5, s32 *, 0x14) = 0xFFFF;
        M2C_FIELD(var_s0_5, s16 *, 0x12) = (s16) ((s32) (((s16) M2C_FIELD(var_s2_2, s16 *, 2) / (s32) gResV_div) + gScreenY) * 0x10);
        temp_v1_14 = M2C_FIELD(var_s2_2, s16 *, 2);
        var_s2_2 += 0x12;
        temp_v0_12 = M2C_FIELD(var_s0_5, u16 *, 0x10);
        M2C_FIELD(var_s0_5, s16 *, 0x30) = var_a4_3;
        M2C_FIELD(var_s0_5, u16 *, 0x40) = temp_v0_12;
        M2C_FIELD(var_s0_5, u16 *, 0x20) = temp_v0_12;
        M2C_FIELD(var_s0_5, s32 *, 0x24) = 0xFFFF;
        M2C_FIELD(var_s0_5, s32 *, 0x34) = 0xFFFF;
        M2C_FIELD(var_s0_5, s32 *, 0x44) = 0xFFFF;
        M2C_FIELD(var_s0_5, s64 *, 0x38) = temp_s3_4;
        M2C_FIELD(var_s0_5, s64 *, 0x28) = temp_s3_4;
        M2C_FIELD(var_s0_5, s64 *, 0x18) = temp_s3_4;
        M2C_FIELD(var_s0_5, s64 *, 8) = temp_s3_4;
        temp_a1_6 = ((s32) (temp_v1_14 + 0x10) / (s32) gResV_div) + gScreenY;
        temp_a2_6 = (s32) temp_a1_6 * 0x10;
        M2C_FIELD(var_s0_5, s16 *, 0x32) = temp_a2_6;
        M2C_FIELD(var_s0_5, s16 *, 0x42) = (s16) ((s32) (((s32) (temp_v1_14 + 0x20) / (s32) gResV_div) + gScreenY) * 0x10);
        M2C_FIELD(var_s0_5, s16 *, 0x22) = temp_a2_6;
        var_s0_5 += 0x50;
        if (temp_a3_3 != 0) {
            goto loop_137;
        }
        temp_a0_9 = var_s7_7 * 0x70;
        var_s7_7 += 1;
        g_init_briefing_back(brbuf + (temp_a0_9 + 0x3BE0), (s32) temp_a1_6, temp_a2_6, temp_a3_3, var_a4_3);
        var_a0_2 = var_s7_7;
    } while (var_a0_2 < 2);
}
