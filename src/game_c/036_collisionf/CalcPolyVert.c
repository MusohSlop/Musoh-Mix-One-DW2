/* Draft imported from legacy /tmp/claude-0/-home-user-HWDE-decomp/c508ecbf-d377-5b40-9ebe-3b4f4d7fde18/scratchpad/md_CalcPolyVert.c (wave 2, n5c). */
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

extern u16 collAttr;

s32 CalcPolyVert(s32 arg0, s64 *arg1, s32 arg3, void *arg4, void *arg5, s64 *arg6, s32 arg7, s32 arg_sp0) {
    s8 sp[0x400];
    M2C_UNK64 sp8[8];
    M2C_UNK64 sp4[8];
    M2C_UNK64 sp28[8];
    M2C_UNK64 sp24[8];
    M2C_UNK64 sp20[8];
    M2C_UNK64 sp18[8];
    M2C_UNK64 sp14[8];
    M2C_UNK64 sp10[8];
    M2C_UNK64 sp0[8];
    M2C_UNK sp30;
    M2C_UNK sp40;
    M2C_UNK sp50;
    M2C_UNK sp60;
    M2C_UNK sp70;
    M2C_UNK sp80;
    M2C_UNK sp90;
    f32 sp94;
    M2C_UNK spA0;
    M2C_UNK spC0;
    M2C_UNK spE0;
    M2C_UNK spF0;
    M2C_UNK sp110;
    M2C_UNK sp120;
    M2C_UNK sp130;
    s32 sp140;
    s64 *sp144;
    M2C_UNK *var_s0_2;
    M2C_UNK *var_s1;
    M2C_UNK *var_s3;
    f32 *temp_a1;
    f32 *temp_v1;
    f32 *var_a0;
    f32 *var_a1;
    f32 *var_v0_3;
    f32 *var_v0_4;
    f32 temp_a4;
    f32 temp_a5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f21;
    f32 temp_f2;
    f32 var_f20;
    s64 *var_a6;
    s32 var_a2;
    s32 var_s0;
    s32 var_s0_3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s2_5;
    s32 var_v0;
    s32 var_v0_2;

    sp144 = arg1;
    sp140 = arg0;
    var_f20 = 50.0f;
    if (collAttr & 4) {
        var_f20 = 100.0f;
    }
    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s5) */);
    M2C_ERROR(/* unknown instruction: qmtc2 $a4, $vf5 */);
    M2C_ERROR(/* unknown instruction: vmulx.xyz $vf4xyz, $vf4xyz, $vf5x */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf4, ($v1) */);
    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($fp) */);
    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v1) */);
    M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
    M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s5) */);
    M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */);
    M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */);
    M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */);
    temp_f2 = M2C_FIELD(arg5, f32 *, 0xC);
    temp_f21 = M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */) + temp_f2;
    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a2) */);
    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s5) */);
    M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */);
    M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */);
    M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */);
    if (((M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */) + temp_f2) >= 0.0f) && (temp_f21 <= 0.0f)) {
        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a2) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v1) */);
        M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s5) */);
        M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */);
        M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */);
        M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a1) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s5) */);
        M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */);
        M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */);
        M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */);
        temp_a4 = M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */);
        if (!(temp_a4 < 0.0f)) {
            var_v0_2 = 0;
        } else {
            sceVu0ScaleVector(&sp130, arg4, temp_a4, -(M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */) + temp_f2) / temp_a4);
            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s2) */);
            M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s0) */);
            var_v0_2 = 1;
        }
        var_v0 = 0;
        if (var_v0_2 != 0) {
            sp10[0] = (s64) *arg6;
            sp20[0] = (s64) *arg6;
            var_s2 = 0;
loop_10:
            if (arg7 > 1) {
                temp_a1 = &(&sp10[0])[var_s2];
                var_v0_3 = arg6 + (var_s2 * 4) + 0x10;
                var_s0 = arg7 - 1;
                do {
                    temp_f1 = *var_v0_3;
                    if (temp_f1 < *temp_a1) {
                        *temp_a1 = temp_f1;
                    }
                    temp_v1 = &(&sp20[0])[var_s2];
                    temp_f1_2 = *var_v0_3;
                    if (*temp_v1 < temp_f1_2) {
                        *temp_v1 = temp_f1_2;
                    }
                    var_s0 -= 1;
                    var_v0_3 += 0x10;
                } while (var_s0 != 0);
            }
            var_s2 += 1;
            if (var_s2 < 3) {
                goto loop_10;
            }
            if (arg7 != 2) {
                var_v0 = 0;
                if (!(sp4 < sp14)) {
                    if (!(sp24 < sp4)) {
                        goto block_23;
                    }
                }
            } else {
block_23:
                sceVu0ScaleVector(&sp30, arg5, -temp_f21);
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s0) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s3) */);
                M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($sp) */);
                if (((M2C_FIELD(arg5, f32 *, 8) == 0.0f) || ((sp10[0] <= sp0) && (sp0 <= sp20[0]))) && ((M2C_FIELD(arg5, f32 *, 0) == 0.0f) || ((sp18 <= sp8) && (sp8 <= sp28)))) {
                    *sp144 = M2C_BITWISE(s64, M2C_FIELD(arg5, f32 *, 0));
                    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s5) */);
                    M2C_ERROR(/* unknown instruction: qmtc2 $a4, $vf5 */);
                    M2C_ERROR(/* unknown instruction: vmulx.xyz $vf4xyz, $vf4xyz, $vf5x */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf4, ($v1) */);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($sp) */);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v1) */);
                    M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
                    var_v0 = 1;
                    if (arg7 == 3) {
                        var_s2_2 = 0;
                        do {
                            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a4) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v1) */);
                            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($a3) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v1) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($a5) */);
                            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
                            var_s2_2 += 1;
                        } while (var_s2_2 < 2);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s6) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($a6) */);
                        M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                        M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($t4) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a6) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($sp) */);
                        M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                        M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($a7) */);
                        var_s3 = &spC0;
                        var_s1 = &spF0;
                        var_s2_3 = 0;
loop_33:
                        sceVu0OuterProduct(&sp120, var_s1, var_s3);
                        sceVu0Normalize(&sp120, &sp120);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s0) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s5) */);
                        M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */);
                        M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */);
                        M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */);
                        var_s2_3 += 1;
                        if (!(M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */) < 0.0f)) {
                            var_s3 += 0x10;
                            var_s1 += 0x10;
                            if (var_s2_3 >= 3) {
                                var_v0 = 1;
                            } else {
                                goto loop_33;
                            }
                        } else {
                            goto block_56;
                        }
                    }
                } else if (arg_sp0 != 0) {
                    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s6) */);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v1) */);
                    M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($a0) */);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v1) */);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s6) */);
                    M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
                    var_s2_4 = 0;
                    var_s0_2 = &sp70;
                    do {
                        M2C_FIELD(var_s0_2, s32 *, 4) = 0;
                        sceVu0Normalize(var_s0_2, var_s0_2);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s1) */);
                        M2C_ERROR(/* unknown instruction: qmtc2 $a4, $vf5 */);
                        M2C_ERROR(/* unknown instruction: vmulx.xyz $vf4xyz, $vf4xyz, $vf5x */);
                        M2C_ERROR(/* unknown instruction: sqc2 $vf4, ($s1) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s3) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s1) */);
                        M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                        M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s4) */);
                        var_s2_4 += 1;
                        var_s0_2 += 0x10;
                    } while (var_s2_4 < 2);
                    var_a6 = arg6;
                    var_s0_3 = 0;
                    var_a2 = 0;
loop_40:
                    sp10[0] = (s64) *var_a6;
                    sp20[0] = (s64) *var_a6;
                    var_a1 = &sp20[0];
                    var_a0 = var_a2 + &spA0;
                    var_v0_4 = &sp10[0];
                    var_s2_5 = 2;
                    do {
                        temp_f1_3 = *var_a0;
                        if (temp_f1_3 < *var_v0_4) {
                            *var_v0_4 = temp_f1_3;
                        }
                        temp_f1_4 = *var_a0;
                        if (*var_a1 < temp_f1_4) {
                            *var_a1 = temp_f1_4;
                        }
                        var_a1 += 4;
                        var_a0 += 4;
                        var_s2_5 -= 1;
                        var_v0_4 += 4;
                    } while (var_s2_5 >= 0);
                    if (((M2C_FIELD(arg5, f32 *, 8) == 0.0f) || ((sp10[0] <= sp0) && (sp0 <= sp20[0]))) && ((M2C_FIELD(arg5, f32 *, 0) == 0.0f) || ((sp18 <= sp8) && (sp8 <= sp28)))) {
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a6) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($fp) */);
                        M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                        M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v1) */);
                        sp94 = 0.0f;
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v1) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v1) */);
                        M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */);
                        M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */);
                        M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */);
                        M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */);
                        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                        M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
                        M2C_ERROR(/* unknown instruction: vwaitq */);
                        if (!(var_f20 < M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */)) || (M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($fp) */), M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s5) */), M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */), M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */), M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */), !((M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */) + M2C_FIELD(arg5, f32 *, 0xC)) > 0.0f))) {
                            *sp144 = M2C_BITWISE(s64, M2C_FIELD(arg5, f32 *, 0));
                            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a6) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($sp) */);
                            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
                            sp94 = 0.0f;
                            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v0) */);
                            M2C_ERROR(/* unknown instruction: vmul.xyz $vf5xyz, $vf4xyz, $vf5xyz */);
                            M2C_ERROR(/* unknown instruction: vaddy.x $vf5x, $vf5x, $vf5y */);
                            M2C_ERROR(/* unknown instruction: vaddz.x $vf5x, $vf5x, $vf5z */);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
                            M2C_ERROR(/* unknown instruction: vwaitq */);
                            temp_a5 = M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */);
                            acosf(var_a0, var_a1, var_a2, &sp20[0], M2C_ERROR(/* unknown instruction: qmfc2 $a4, $vf5 */), temp_a5, var_a6, &spA0, temp_a5 / var_f20);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: vcallms 0x0 */);
                            M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s5) */);
                            M2C_ERROR(/* unknown instruction: qmtc2 $a4, $vf5 */);
                            M2C_ERROR(/* unknown instruction: vmulx.xyz $vf4xyz, $vf4xyz, $vf5x */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf4, ($s1) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($sp) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s1) */);
                            M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
                            var_v0 = (var_s0_3 == 0) ? 2 : 3;
                        } else {
                            goto block_56;
                        }
                    } else {
                        var_s0_3 += 1;
                        var_a2 += 0x10;
                        var_a6 += 0x10;
                        if (var_s0_3 >= 2) {
                            goto block_56;
                        }
                        goto loop_40;
                    }
                } else {
                    goto block_56;
                }
            }
        }
    } else {
block_56:
        var_v0 = 0;
    }
    return var_v0;
}

