/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md_TITLE_Init.c (wave 2, n5c). */
/* m2c --valid-syntax draft (wave 2, n5c): mechanical first draft, field accesses still raw offsets. */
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

extern s32 TitleBgColor;
extern M2C_UNK TitleBgPkt;
extern s64 TitleBgTex0;
extern M2C_UNK TitleBgTexInfo;
extern M2C_UNK TitleCrystalCol;
extern s32 TitleCrystalDisp;
extern M2C_UNK TitleCrystalOnOff;
extern M2C_UNK TitleCrystalPos;
extern M2C_UNK TitleCrystalRot;
extern s32 TitleCrystalSelect;
extern s32 TitleCrystalTimer;
extern s32 TitleFadeAlpha;
extern s32 TitleFadeColor;
extern M2C_UNK TitleFadePkt;
extern s32 TitleLoadCharaData;
extern s32 TitleLoadDisp;
extern M2C_UNK TitleLoadPkt;
extern s32 TitleLoadTimer;
extern M2C_UNK TitlePadDataTable;
extern s32 TitleStartAlpha;
extern s32 TitleStartDisp;
extern M2C_UNK TitleStartPkt;
extern s64 TitleStartTex0;
extern M2C_UNK TitleStartTexInfo;
extern s32 TitleWorldTimer;
extern s32 gResV_div;
extern s32 gScreenX;
extern s32 gScreenY;
extern M2C_UNK game_gulTexData;
extern M2C_UNK main_gulClutData;
extern s64 sprt_tex0;

void TITLE_Init(s32 arg0, s32 arg1) {
    s8 sp[0x400];
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 sp1C;
    M2C_UNK sp20;
    s32 sp2C;
    s32 sp30;
    M2C_UNK *var_a0;
    M2C_UNK *var_v1;
    s32 *var_s2;
    s32 *var_v0;
    s32 temp_a2;
    s32 temp_a4;
    s32 temp_a4_2;
    s32 temp_s0;
    s32 temp_s0_3;
    s32 temp_v0_2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0_2;
    s32 var_v1_2;
    s64 *var_v0_3;
    s64 temp_s6;
    s64 temp_s7;
    void *temp_s0_2;
    void *temp_s0_4;
    void *temp_s1;
    void *temp_v0;
    void *var_s0;

    sp30 = arg0;
    memset(&sp20, 0, 0x10);
    sp2C = 0x80;
    change_gulbufdata(1);
    TITLE_ReadData();
    TitleWorldTimer = 0;
    if (arg1 != 0) {
        TitleStartDisp = 0;
        TitleBgColor = 0x60;
    } else {
        TitleBgColor = 0x80;
        TitleStartDisp = 1;
    }
    TitleFadeAlpha = 0x80;
    temp_s7 = (sprt_tex0 & ((((0xFFF8001F << 0x10) | 0xFFFF) << 0x10) | 0xFFFF)) | (((u64) M2C_FIELD(&main_gulClutData, u64 *, 0xA20) >> 6) << 0x25);
    sp14 = 0x20;
    TitleStartAlpha = 0x80;
    TitleLoadDisp = 0;
    TitleLoadTimer = 0;
    var_s3 = 0;
    TitleFadeColor = 0;
    temp_s6 = (0x80 << 0x20) | 0x44;
    sp10 = 0x20;
    sp1C = 0;
    do {
        temp_s0 = var_s3 * 0xE0;
        var_s2 = &TitleLoadCharaData;
        var_s5 = 0x158;
        var_s4 = 0xA;
        temp_s1 = temp_s0 + &TitleBgPkt;
        GSPRM_InitVif1Code(temp_s1, 0xD);
        GSPRM_InitSprtPacket(temp_s1 + 0x10, TitleBgTex0, &TitleBgTexInfo, 1);
        temp_s0_2 = temp_s0 + &TitleStartPkt;
        M2C_FIELD(temp_s1, s64 *, 0x80) = 1;
        GSPRM_InitVif1Code(temp_s0_2, 0xD);
        GSPRM_InitSprtPacket(temp_s0_2 + 0x10, TitleStartTex0, &TitleStartTexInfo, 0x8000);
        M2C_FIELD(temp_s0_2, s64 *, 0x40) = temp_s6;
        temp_v0 = (var_s3 * 0x900) + &TitleLoadPkt;
        var_s0 = temp_v0 + 0x10;
        GSPRM_InitVif1Code(temp_v0, 0x8F);
loop_5:
        temp_a4 = *var_s2;
        sp0 = var_s5;
        temp_v0_2 = (s32) ((temp_a4 > -1) ? temp_a4 : (temp_a4 + 7)) >> 3;
        sp4 = 0x180;
        temp_a4_2 = (temp_a4 - (temp_v0_2 * 8)) << 5;
        spC = temp_v0_2 << 5;
        sp8 = temp_a4_2;
        var_s2 += 4;
        GSPRM_InitSprtPacket(var_s0, temp_s7, sp, 0x8000, temp_a4_2);
        var_s5 += 0x18;
        var_s4 -= 1;
        temp_a2 = gScreenX + 0x18;
        M2C_FIELD(var_s0, s16 *, 0xC0) = (s16) (((u16) sp0 + temp_a2) * 0x10);
        M2C_FIELD(var_s0, s32 *, 0xC4) = 0x8000;
        M2C_FIELD(var_s0, s64 *, 0x30) = temp_s6;
        M2C_FIELD(var_s0, s16 *, 0xC2) = (s16) ((gScreenY + (0x198 / (s32) gResV_div)) * 0x10);
        var_s0 += 0xD0;
        if (var_s4 >= 0) {
            goto loop_5;
        }
        temp_s0_3 = var_s3 * 0xC0;
        var_s3 += 1;
        temp_s0_4 = temp_s0_3 + &TitleFadePkt;
        GSPRM_InitVif1Code(temp_s0_4, 0xB, temp_a2);
        GSPRM_InitTilePacket(temp_s0_4 + 0x10, &TitleBgTexInfo, 0xFFFF, &TitleBgTexInfo + 0x10, &sp20);
        M2C_FIELD(temp_s0_4, s64 *, 0x40) = temp_s6;
    } while (var_s3 < 2);
    TitleCrystalDisp = 2;
    var_v0 = &TitleCrystalOnOff + 8;
    var_s3_2 = 2;
    do {
        *var_v0 = 0;
        var_s3_2 -= 1;
        var_v0 -= 4;
    } while (var_s3_2 >= 0);
    if (sp30 == 7) {
        var_v0_2 = 2;
        goto block_15;
    }
    if (sp30 != 6) {
        TitleCrystalSelect = 0;
        TitleCrystalTimer = 0;
    } else {
        var_v0_2 = 1;
block_15:
        TitleCrystalTimer = 0;
        TitleCrystalSelect = var_v0_2;
    }
    M2C_FIELD(&TitleCrystalRot, s32 *, 0) = 0;
    M2C_FIELD(&TitleCrystalRot, f32 *, 0xC) = 1.0f;
    M2C_FIELD(&TitleCrystalRot, s32 *, 4) = 0;
    var_v1 = &TitleCrystalCol;
    M2C_FIELD(&TitleCrystalRot, s32 *, 8) = 0;
    var_a0 = &TitleCrystalPos;
    var_s3_3 = 2;
    do {
        M2C_FIELD(var_a0, s32 *, 0) = 0;
        var_s3_3 -= 1;
        M2C_FIELD(var_a0, s32 *, 4) = 0;
        M2C_FIELD(var_a0, s32 *, 8) = 0;
        M2C_FIELD(var_a0, f32 *, 0xC) = 1.0f;
        M2C_FIELD(var_v1, f32 *, 0) = 160.0f;
        var_a0 += 0x10;
        M2C_FIELD(var_v1, f32 *, 4) = 200.0f;
        M2C_FIELD(var_v1, f32 *, 8) = 208.0f;
        M2C_FIELD(var_v1, f32 *, 0xC) = 255.0f;
        var_v1 += 0x10;
    } while (var_s3_3 >= 0);
    CRYSTAL_Init((s64) (M2C_FIELD(&game_gulTexData, s64 *, 0x60) << 0x1A) >> 0x20, 0x384060, sp30);
    var_v1_2 = 7;
    var_v0_3 = &TitlePadDataTable + 0x38;
    do {
        *var_v0_3 = 0;
        var_v1_2 -= 1;
        var_v0_3 -= 8;
    } while (var_v1_2 >= 0);
}

