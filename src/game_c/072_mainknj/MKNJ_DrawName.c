/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md_MKNJ_DrawName.c (wave 2, n5c). */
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

extern M2C_UNK Fog_inf;
extern M2C_UNK GSPRM_ClipMaxv;
extern M2C_UNK GSPRM_ClipMinv;
extern M2C_UNK GsWSMATRIX;
extern M2C_UNK MKNJ_NameColor;
extern s32 MKNJ_NameDisp;
extern M2C_UNK MKNJ_NamePkt;
extern M2C_UNK MKNJ_NamePoint;
extern M2C_UNK MKNJ_Tex;
extern s32 gDData;
extern s32 gGameMode;
extern s32 gResV_div;
extern M2C_UNK gVif1Packet;
extern void *gulClutData;
extern M2C_UNK maindata;
extern s64 sprt_tex0;

void MKNJ_DrawName(void) {
    s8 sp[0x400];
    M2C_UNK64 sp2C[8];
    M2C_UNK64 sp28[8];
    M2C_UNK64 sp24[8];
    M2C_UNK32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    s32 sp20;
    s32 sp30;
    s32 sp34;
    s32 sp40;
    s32 sp44;
    s32 sp50;
    s32 sp54;
    M2C_UNK sp60;
    M2C_UNK spA0;
    M2C_UNK spE0;
    s64 sp120;
    s64 sp128;
    M2C_UNK sp130;
    f32 sp138;
    f32 sp13C;
    s32 sp140;
    M2C_UNK *sp144;
    M2C_UNK *var_a5;
    M2C_UNK *var_v0;
    f32 temp_f1;
    f32 temp_f20;
    s16 temp_a0_4;
    s16 temp_a3_3;
    s16 temp_v0_5;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1_4;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_a6;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_s0;
    s32 var_s6;
    s32 var_t5;
    s32 var_v1;
    s64 temp_a4;
    s64 temp_a5;
    u32 temp_v0_2;
    u8 temp_a1;
    u8 temp_v1;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_a6_2;
    void *temp_a6_3;
    void *temp_a6_4;
    void *temp_a6_5;
    void *temp_s2;
    void *temp_s3;
    void *temp_s4;
    void *temp_s5;
    void *temp_t4;
    void *temp_v0;
    void *temp_v1_2;
    void *var_v0_2;

    if (!(gGameMode & 0x802)) {
        sp140 = (s32) M2C_FIELD(M2C_FIELD(&maindata, void **, 0x3E30), u8 *, 0x25);
        GetViewRot(&sp10);
        spC = 1.0f;
        sp8 = 0;
        M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
        M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
        M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
        M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
        M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($v0) */);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vcallms 0x80 */);
        M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($v0) */);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vcallms 0x60 */);
        M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf16, ($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf17, 0x10($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf18, 0x20($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf19, 0x30($v0) */);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vcallms 0x70 */);
        M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($v0) */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($v0) */);
        sp144 = &spA0;
        var_s6 = 0;
        temp_a0 = sprt_tex0 & ((((0xFFF8001F << 0x10) | 0xFFFF) << 0x10) | 0xFFFF);
        sp120 = temp_a0 | (((u64) M2C_FIELD(gulClutData, u64 *, 0x1020) >> 6) << 0x25);
        sp128 = temp_a0 | (((u64) M2C_FIELD(gulClutData, u64 *, 0x1040) >> 6) << 0x25);
        do {
            temp_a3 = *(s32 *)0x70003FFC;
            var_s0 = var_s6 + 1;
            temp_s2 = gDData + (var_s6 * 0x21E0);
            temp_s5 = (temp_a3 * 0x78C0) + ((var_s6 * 0x450) + &MKNJ_NamePkt);
            if ((M2C_FIELD(temp_s2, s8 *, 0x26) != 0) && ((temp_s3 = M2C_FIELD(temp_s2, void **, 8), temp_v1 = M2C_FIELD(temp_s3, u8 *, 0x25), var_v0 = (M2C_UNK *)0x450000, (temp_v1 != sp140)) || (var_v0 = &MKNJ_Tex, (M2C_FIELD(temp_s3, u8 *, 0x15) != 0)))) {
                temp_a0_2 = M2C_FIELD(temp_s2, s32 *, 0xC);
                temp_s4 = (temp_v1 * 4) + var_v0;
                var_s0 = var_s6 + 1;
                if ((temp_a0_2 != 0) && ((temp_a0_2 + 0x630) != 0)) {
                    temp_v0 = M2C_FIELD((temp_a0_2 + (temp_a3 * 4)), void **, 0x6B0);
                    temp_v1_2 = temp_v0 + 0x30;
                    if ((temp_v0 != NULL) && (temp_v1_2 != NULL)) {
                        sp10 = M2C_FIELD(temp_v0, f32 *, 0x30);
                        sp14 = M2C_FIELD(temp_v1_2, f32 *, 4) - 40.0f;
                        sp1C = 1.0f;
                        sp18 = M2C_FIELD(temp_v1_2, f32 *, 8);
                        sceVu0TransMatrix(sp144, &sp60, &sp10, temp_a3, &MKNJ_NamePkt);
                        sceVu0MulMatrix(&spE0, &GsWSMATRIX, sp144);
                        if (sceVu0ClipAll(&GSPRM_ClipMinv, &GSPRM_ClipMaxv, &GsWSMATRIX, &sp10, 1) == 0) {
                            sceVu0ApplyMatrix(&sp130, &spE0, &MKNJ_NamePoint);
                            temp_f20 = 1.0f / sp13C;
                            sceVu0ScaleVector(&sp130, &sp130, temp_f20);
                            temp_f1 = M2C_FIELD(&Fog_inf, f32 *, 0x10) + (M2C_FIELD(&Fog_inf, f32 *, 0x14) * temp_f20);
                            sp13C = temp_f1;
                            if (temp_f1 > 255.0f) {
                                M2C_FIELD(&sp130, f32 *, 0xC) = 255.0f;
                            } else if (temp_f1 < 0.0f) {
                                sp13C = 0.0f;
                            }
                            sp13C *= 0.0625f;
                            sp138 *= 0.0625f;
                            sceVu0FTOI4Vector(&sp20, &sp130);
                            temp_t4 = temp_s5 + 0x10;
                            temp_a1 = M2C_FIELD(temp_s3, u8 *, 0x25);
                            temp_v0_2 = sp2C + 1;
                            var_t5 = (s32) (temp_v0_2 + (temp_v0_2 >> 0x1F)) >> 1;
                            if (temp_a1 < 0xC8U) {
                                if (MKNJ_NameDisp == 0) {
                                    if ((temp_a1 == 0x7F) || (temp_v1_3 = M2C_FIELD(temp_s2, s16 *, 0x2C), ((temp_v1_3 < 0xB5) == 0))) {
                                        goto block_18;
                                    }
                                    if (temp_v1_3 >= 0x95) {
                                        temp_v0_3 = (0xB4 - temp_v1_3) * var_t5;
                                        var_t5 = (s32) ((temp_v0_3 > -1) ? temp_v0_3 : (temp_v0_3 + 0x1F)) >> 5;
                                    }
                                    goto block_21;
                                }
block_21:
                                temp_a6 = (((-1 << 0x10) | 0xFF) << 0x10) | 0xFFFF;
                                sp30 = sp20;
                                temp_a5 = (s64) var_t5 << 0x18;
                                sp44 = sp24;
                                sp40 = sp20 + (M2C_FIELD(temp_s4, u8 *, 1) * 0x18 * 0x10);
                                M2C_FIELD(temp_t4, u16 *, 0xE0) = (u16) sp30;
                                M2C_FIELD(temp_t4, u16 *, 0xFA) = (u16) sp44;
                                M2C_FIELD(temp_t4, s32 *, 0xFC) = sp28;
                                M2C_FIELD(temp_t4, u16 *, 0xB0) = (u16) sp30;
                                M2C_FIELD(temp_t4, s32 *, 0xB4) = sp28;
                                M2C_FIELD(temp_t4, s32 *, 0xCC) = sp28;
                                M2C_FIELD(temp_t4, u16 *, 0xE2) = (u16) sp44;
                                M2C_FIELD(temp_t4, s32 *, 0xE4) = sp28;
                                M2C_FIELD(temp_t4, u16 *, 0xF8) = (u16) sp40;
                                M2C_FIELD(temp_t4, u16 *, 0xC8) = (u16) sp40;
                                sp34 = sp24 - (0x180 / (s32) gResV_div);
                                M2C_FIELD(temp_t4, u16 *, 0xCA) = (u16) sp34;
                                M2C_FIELD(temp_t4, u16 *, 0xB2) = (u16) sp34;
                                temp_a3_2 = ((u16) M2C_FIELD(temp_s4, u16 *, 2) % 42U) * 0x18;
                                temp_a0_3 = ((u16) M2C_FIELD(temp_s4, u16 *, 2) / 42U) * 0x18;
                                sp30 = temp_a3_2;
                                temp_v0_4 = (M2C_FIELD(temp_s4, u8 *, 1) * 0x18) + temp_a3_2;
                                sp40 = temp_v0_4;
                                temp_a3_3 = (u16) sp30 * 0x10;
                                M2C_FIELD(temp_t4, s64 *, 0xB8) = (s64) ((M2C_FIELD(temp_t4, s64 *, 0xB8) & temp_a6) | temp_a5);
                                temp_v0_5 = (u16) sp40 * 0x10;
                                M2C_FIELD(temp_t4, s16 *, 0xD8) = temp_a3_3;
                                M2C_FIELD(temp_t4, s16 *, 0xF0) = temp_v0_5;
                                M2C_FIELD(temp_t4, s16 *, 0xC0) = temp_v0_5;
                                M2C_FIELD(temp_t4, s64 *, 0xA0) = (s64) ((M2C_FIELD(temp_t4, s64 *, 0xA0) & temp_a6) | temp_a5);
                                M2C_FIELD(temp_t4, s16 *, 0xA8) = temp_a3_3;
                                sp34 = temp_a0_3;
                                sp44 = temp_a0_3 + 0x18;
                                temp_v1_4 = (u16) sp34 * 0x10;
                                temp_a0_4 = (u16) sp44 * 0x10;
                                M2C_FIELD(temp_t4, s16 *, 0xC2) = temp_v1_4;
                                M2C_FIELD(temp_t4, s16 *, 0xF2) = temp_a0_4;
                                M2C_FIELD(temp_t4, s16 *, 0xAA) = temp_v1_4;
                                M2C_FIELD(temp_t4, s16 *, 0xDA) = temp_a0_4;
                                M2C_FIELD(temp_t4, s64 *, 0x20) = (s64) (((s64) temp_a3_2 * 0x10) | ((temp_a0_3 + 0x17) << 0x22) | (((temp_v0_4 - 1) << 0xE) | 0xA) | ((s64) sp34 << 0x18));
                                temp_a1_2 = (M2C_FIELD(temp_s3, u8 *, 0x15) << 6) + (&MKNJ_NameColor + 0x20);
                                M2C_FIELD(temp_t4, s64 *, 0xD0) = (s64) (M2C_FIELD(temp_a1_2, s32 *, 0) | (0x8000 << 0x11) | (((s64) M2C_FIELD(temp_a1_2, s32 *, 8) << 0x10) | ((s64) M2C_FIELD(temp_a1_2, s32 *, 4) << 8)) | temp_a5);
                                temp_a1_3 = (M2C_FIELD(temp_s3, u8 *, 0x15) << 6) + (&MKNJ_NameColor + 0x30);
                                M2C_FIELD(temp_t4, s64 *, 0xE8) = (s64) (M2C_FIELD(temp_a1_3, s32 *, 0) | (0x8000 << 0x11) | (((s64) M2C_FIELD(temp_a1_3, s32 *, 8) << 0x10) | ((s64) M2C_FIELD(temp_a1_3, s32 *, 4) << 8)) | temp_a5);
                            } else {
block_18:
                                M2C_FIELD(temp_t4, s32 *, 0xFC) = 0;
                                M2C_FIELD(temp_t4, s32 *, 0xB4) = 0;
                                M2C_FIELD(temp_t4, s32 *, 0xCC) = 0;
                                M2C_FIELD(temp_t4, s32 *, 0xE4) = 0;
                                M2C_FIELD(temp_t4, u16 *, 0xB0) = 0U;
                                M2C_FIELD(temp_t4, u16 *, 0xB2) = 0U;
                                M2C_FIELD(temp_t4, u16 *, 0xC8) = 0U;
                                M2C_FIELD(temp_t4, u16 *, 0xCA) = 0U;
                                M2C_FIELD(temp_t4, u16 *, 0xE0) = 0U;
                                M2C_FIELD(temp_t4, u16 *, 0xE2) = 0U;
                                M2C_FIELD(temp_t4, u16 *, 0xF8) = 0U;
                                M2C_FIELD(temp_t4, u16 *, 0xFA) = 0U;
                            }
                            var_s0 = var_s6 + 1;
                            if ((MKNJ_NameDisp == 0) || (((u8) M2C_FIELD(temp_s3, u8 *, 0x25) >= 0xC8U) && (M2C_FIELD(temp_s3, u8 *, 0x15) == 0))) {
                                var_a5 = (M2C_UNK *)0x330000;
                                var_v0_2 = temp_s5 + 0x110;
                                var_v1 = 3;
                                do {
                                    M2C_FIELD(var_v0_2, s16 *, 0xB0) = 0;
                                    var_v1 -= 1;
                                    M2C_FIELD(var_v0_2, s16 *, 0xB2) = 0;
                                    M2C_FIELD(var_v0_2, s32 *, 0xB4) = 0;
                                    M2C_FIELD(var_v0_2, s16 *, 0xC0) = 0;
                                    M2C_FIELD(var_v0_2, s16 *, 0xC2) = 0;
                                    M2C_FIELD(var_v0_2, s32 *, 0xC4) = 0;
                                    var_v0_2 += 0xD0;
                                } while (var_v1 >= 0);
                            } else {
                                sp30 = sp20;
                                temp_a4 = ((s64) var_t5 << 0x18) | ((((1 << 0x10) | 0x80) << 0x10) | 0x8080);
                                temp_a6_2 = temp_s5 + 0x110;
                                var_s0 = var_s6 + 1;
                                var_a5 = &gVif1Packet;
                                sp40 = sp20 + (M2C_FIELD(temp_s3, s16 *, 0xC) * 4);
                                sp34 = sp24;
                                sp50 = sp20 + (M2C_FIELD(temp_s3, s16 *, 0x10) * 4);
                                M2C_FIELD(temp_a6_2, s16 *, 0xB0) = (s16) ((u16) sp30 - 0x40);
                                M2C_FIELD(temp_a6_2, u16 *, 0xB2) = (u16) sp34;
                                temp_a1_4 = sp24 + (0x60 / (s32) gResV_div);
                                sp54 = temp_a1_4;
                                sp44 = temp_a1_4;
                                M2C_FIELD(temp_a6_2, s32 *, 0xB4) = sp28;
                                M2C_FIELD(temp_a6_2, u16 *, 0xC0) = (u16) sp30;
                                M2C_FIELD(temp_a6_2, s32 *, 0xC4) = sp28;
                                M2C_FIELD(temp_a6_2, u16 *, 0xC2) = (u16) sp44;
                                M2C_FIELD(temp_a6_2, s64 *, 0xA0) = temp_a4;
                                temp_a6_3 = temp_s5 + 0x1E0;
                                M2C_FIELD(temp_a6_3, u16 *, 0xB0) = (u16) sp50;
                                M2C_FIELD(temp_a6_3, s32 *, 0xB4) = sp28;
                                M2C_FIELD(temp_a6_3, u16 *, 0xB2) = (u16) sp34;
                                M2C_FIELD(temp_a6_3, s16 *, 0xC0) = (s16) ((u16) sp50 + 0x40);
                                M2C_FIELD(temp_a6_3, s32 *, 0xC4) = sp28;
                                M2C_FIELD(temp_a6_3, u16 *, 0xC2) = (u16) sp54;
                                M2C_FIELD(temp_a6_3, s64 *, 0xA0) = temp_a4;
                                temp_a6_4 = temp_s5 + 0x2B0;
                                M2C_FIELD(temp_a6_4, u16 *, 0xB0) = (u16) sp30;
                                M2C_FIELD(temp_a6_4, u16 *, 0xB2) = (u16) sp34;
                                M2C_FIELD(temp_a6_4, s32 *, 0xB4) = sp28;
                                M2C_FIELD(temp_a6_4, u16 *, 0xC0) = (u16) sp50;
                                M2C_FIELD(temp_a6_4, s64 *, 0xA0) = temp_a4;
                                M2C_FIELD(temp_a6_4, s32 *, 0xC4) = sp28;
                                M2C_FIELD(temp_a6_4, u16 *, 0xC2) = (u16) sp54;
                                temp_a6_5 = temp_s5 + 0x380;
                                M2C_FIELD(temp_a6_5, u16 *, 0xB0) = (u16) sp30;
                                M2C_FIELD(temp_a6_5, s32 *, 0xB4) = sp28;
                                M2C_FIELD(temp_a6_5, u16 *, 0xB2) = (u16) sp34;
                                M2C_FIELD(temp_a6_5, u16 *, 0xC0) = (u16) sp40;
                                M2C_FIELD(temp_a6_5, s32 *, 0xC4) = sp28;
                                M2C_FIELD(temp_a6_5, u16 *, 0xC2) = (u16) sp44;
                                M2C_FIELD(temp_a6_5, s64 *, 0xA0) = temp_a4;
                                M2C_FIELD(temp_a6_5, s64 *, 0x90) = (s64) M2C_FIELD((sp + (M2C_FIELD(temp_s3, u8 *, 0x15) * 8)), s64 *, 0x120);
                            }
                            sceVif1PkRef((*(s32 *)0x70003FFC << 5) + var_a5, temp_s5, 0x45, 0, 0, 0);
                        }
                    }
                }
            }
            var_s6 = var_s0;
        } while (var_s6 < 0x1C);
    }
}

