/* First draft (m2c --valid-syntax), not yet cleaned up: types are placeholders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_SYNC() (0)
#define M2C_BREAK() (0)
#define M2C_TRAP_IF(cond) (0)
#define NULL 0
#define M2C_UNK s32
typedef long long s128;
static s8 sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
static s32 sp2BF0;
s32 SetFrameBuffTexReg__9CEffect2DPUiUi(); /* extern */
s32 fptoui();        /* extern */
s32 rand();                             /* extern */
extern s32 _nHalfOffset;
extern void *g_pDisplayInfo;
static M2C_UNK D_003b37b0;                          /* unable to generate initializer: unknown type; const */

s32 AddStripSpr__9CEffect2DPUiUi(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK sp8D0;
    s32 sp8D4;
    s32 sp1A60;
    M2C_UNK sp1A64;
    s32 sp2BF8;
    s32 sp2C00;
    s32 sp2C04;
    s32 sp2C08;
    s32 sp2C0C;
    M2C_UNK *sp2C10;
    s32 *sp2C14;
    s32 *sp2C18;
    M2C_UNK *sp2C1C;
    s32 sp2C20;
    M2C_UNK *sp2C24;
    s32 *sp2C28;
    s32 *sp2C2C;
    s32 *sp2C30;
    s128 sp2C40;
    f32 *var_a7;
    f32 *var_s1_2;
    f32 *var_t4;
    f32 *var_t5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    s128 var_t6_2;
    s128 var_t6_3;
    s32 **var_s5;
    s32 **var_s6;
    s32 *temp_a0;
    s32 *temp_a1_2;
    s32 *temp_a2_2;
    s32 *temp_a3;
    s32 *temp_f12;
    s32 *temp_f12_2;
    s32 *temp_v0_17;
    s32 *var_a5;
    s32 *var_a6;
    s32 *var_s4_2;
    s32 *var_s8;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_18;
    s32 temp_v0_19;
    s32 temp_v0_20;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_a2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s32 var_s7;
    s32 var_s7_2;
    s32 var_s7_3;
    s32 var_t6;
    u32 *var_t7;
    u32 temp_v1_3;
    s8 *var_s1_3;
    s8 *var_s2_2;
    s8 *var_s3;

    sp2C00 = arg0;
    temp_s6 = arg0 + 0x8C;
    var_t6 = 0;
    var_s1 = 0;
    var_s2 = 0;
    sp2C24 = &sp8D0;
    sp2C28 = &sp8D4;
    sp2C04 = arg1;
    sp2C08 = arg2;
    do {
        var_s7 = 0;
        var_t7 = var_s2 + sp;
        var_a7 = var_s2 + temp_s6;
        var_a6 = var_s1 + &sp8D4;
        var_t5 = var_s1 + &sp1A64;
        var_t4 = var_s1 + &sp1A60;
        var_a5 = var_s1 + &sp8D0;
loop_2:
        temp_v1 = M2C_FIELD(g_pDisplayInfo, s32 *, 0);
        *var_a5 = var_t6 * ((s32) ((temp_v1 > -1) ? temp_v1 : (temp_v1 + 0x1F)) >> 5);
        temp_v1_2 = M2C_FIELD(g_pDisplayInfo, s32 *, 4);
        *var_a6 = var_s7 * ((s32) ((temp_v1_2 > -1) ? temp_v1_2 : (temp_v1_2 + 0xF)) >> 4);
        if ((var_s7 != 0) && (var_s7 != 0x10)) {
            switch (var_t6) {                       /* irregular */
            case 32:
                goto block_8;
            default:
                temp_v0 = M2C_FIELD(g_pDisplayInfo, s32 *, 0);
                if (*var_a7 < 4.0f) {
                    temp_v0_2 = *var_a5 + (M2C_FIELD(g_pDisplayInfo, s32 *, 8) - ((s32) (temp_v0 + ((u32) temp_v0 >> 0x1F)) >> 1));
                    if (temp_v0_2 >= 0) {
                        var_f1 = (f32) temp_v0_2;
                    } else {
                        var_f1 = 2.0f * (f32) ((temp_v0_2 & 1) | ((u32) temp_v0_2 >> 1));
                    }
                    temp_v0_3 = M2C_FIELD(g_pDisplayInfo, s32 *, 4);
                    temp_v0_4 = *var_a6 + (M2C_FIELD(g_pDisplayInfo, s32 *, 0xC) - ((s32) (temp_v0_3 + ((u32) temp_v0_3 >> 0x1F)) >> 1));
                    *var_t4 = var_f1 + *var_a7;
                    if (temp_v0_4 >= 0) {
                        var_f1_2 = (f32) temp_v0_4;
                    } else {
                        var_f1_2 = 2.0f * (f32) ((temp_v0_4 & 1) | ((u32) temp_v0_4 >> 1));
                    }
                    var_f0 = var_f1_2 + (*var_a7 / 3.0f);
                    goto block_31;
                }
                temp_v0_5 = *var_a5 + (M2C_FIELD(g_pDisplayInfo, s32 *, 8) - ((s32) (temp_v0 + ((u32) temp_v0 >> 0x1F)) >> 1));
                if (temp_v0_5 >= 0) {
                    var_f1_3 = (f32) temp_v0_5;
                } else {
                    var_f1_3 = 2.0f * (f32) ((temp_v0_5 & 1) | ((u32) temp_v0_5 >> 1));
                }
                temp_v0_6 = M2C_FIELD(g_pDisplayInfo, s32 *, 4);
                temp_v0_7 = *var_a6 + (M2C_FIELD(g_pDisplayInfo, s32 *, 0xC) - ((s32) (temp_v0_6 + ((u32) temp_v0_6 >> 0x1F)) >> 1));
                *var_t4 = (var_f1_3 + 8.0f) - *var_a7;
                if (temp_v0_7 >= 0) {
                    var_f2 = (f32) temp_v0_7;
                } else {
                    var_f2 = 2.0f * (f32) ((temp_v0_7 & 1) | ((u32) temp_v0_7 >> 1));
                }
                var_f0_2 = (var_f2 + 2.6666667f) - (*var_a7 / 3.0f);
                goto block_39;
            }
        } else {
block_8:
            if (var_t6 != 0) {
                temp_v0_8 = M2C_FIELD(g_pDisplayInfo, s32 *, 0);
                temp_v0_9 = *var_a5 + (M2C_FIELD(g_pDisplayInfo, s32 *, 8) - ((s32) (temp_v0_8 + ((u32) temp_v0_8 >> 0x1F)) >> 1));
                if (temp_v0_9 >= 0) {
                    var_f0_3 = (f32) temp_v0_9;
                } else {
                    var_f0_3 = 2.0f * (f32) ((temp_v0_9 & 1) | ((u32) temp_v0_9 >> 1));
                }
                temp_v0_10 = M2C_FIELD(g_pDisplayInfo, s32 *, 4);
                temp_v0_11 = *var_a6 + (M2C_FIELD(g_pDisplayInfo, s32 *, 0xC) - ((s32) (temp_v0_10 + ((u32) temp_v0_10 >> 0x1F)) >> 1));
                *var_t4 = var_f0_3;
                if (temp_v0_11 >= 0) {
                    var_f0_2 = (f32) temp_v0_11;
                } else {
                    var_f0_2 = 2.0f * (f32) ((temp_v0_11 & 1) | ((u32) temp_v0_11 >> 1));
                }
block_39:
                *var_t5 = var_f0_2;
            } else {
            case 0:
                temp_v0_12 = M2C_FIELD(g_pDisplayInfo, s32 *, 0);
                temp_v0_13 = *var_a5 + (M2C_FIELD(g_pDisplayInfo, s32 *, 8) - ((s32) (temp_v0_12 + ((u32) temp_v0_12 >> 0x1F)) >> 1));
                if (temp_v0_13 >= 0) {
                    var_f1_4 = (f32) temp_v0_13;
                } else {
                    var_f1_4 = 2.0f * (f32) ((temp_v0_13 & 1) | ((u32) temp_v0_13 >> 1));
                }
                temp_v0_14 = M2C_FIELD(g_pDisplayInfo, s32 *, 4);
                temp_v0_15 = *var_a6 + (M2C_FIELD(g_pDisplayInfo, s32 *, 0xC) - ((s32) (temp_v0_14 + ((u32) temp_v0_14 >> 0x1F)) >> 1));
                *var_t4 = var_f1_4 - 2.0f;
                if (temp_v0_15 >= 0) {
                    *var_t5 = (f32) temp_v0_15;
                } else {
                    var_f0 = 2.0f * (f32) ((temp_v0_15 & 1) | ((u32) temp_v0_15 >> 1));
block_31:
                    *var_t5 = var_f0;
                }
            }
        }
        temp_v1_3 = var_s7 * 0x1E;
        var_a7 += 4;
        var_s7 += 1;
        var_a6 += 8;
        var_t5 += 8;
        var_t4 += 8;
        var_a5 += 8;
        *var_t7 = (temp_v1_3 < 0x81U) ? temp_v1_3 : 0x80U;
        var_t7 += 4;
        if (var_s7 < 0x11) {
            goto loop_2;
        }
        var_t6 += 1;
        var_s1 += 0x88;
        var_s2 += 0x44;
    } while (var_t6 < 0x21);
    var_t6_2 = 0;
    var_s4 = 0;
    do {
        var_s1_2 = var_s4 + temp_s6;
        var_s7_2 = 0x10;
loop_44:
        if (*var_s1_2 > 8.0f) {
            *var_s1_2 = 0.0f;
        } else {
            M2C_ERROR(/* unknown instruction: ldl $a0, 0x7($a3) */);
            M2C_ERROR(/* unknown instruction: ldr $a0, ($a3) */);
            M2C_ERROR(/* unknown instruction: sdl $a0, 0x2bf7($sp) */);
            sp2BF8 = M2C_FIELD(&D_003b37b0, s32 *, 8);
            sp2C40 = var_t6_2;
            *var_s1_2 += (&sp2BF0[0])[rand(M2C_ERROR(/* unknown instruction: sdr $a0, 0x2bf0($sp) */), M2C_FIELD(&D_003b37b0, s32 *, 8)) % 3];
        }
        var_s7_2 -= 1;
        var_s1_2 += 4;
        if (var_s7_2 >= 0) {
            goto loop_44;
        }
        var_t6_2 += 1;
        var_s4 += 0x44;
    } while (var_t6_2 < 0x21);
    sp2C10 = sp2C24;
    sp2C14 = sp2C28;
    sp2C18 = &sp1A60;
    sp2C1C = &sp1A64;
    sp2C40 = 0;
    sp2C0C = fptoui(sp2C28, M2C_FIELD(g_pDisplayInfo, s32 **, 0x14));
    temp_v0_16 = SetFrameBuffTexReg__9CEffect2DPUiUi(sp2C00, sp2C04, sp2C08);
    sp2C04 = temp_v0_16;
    var_t6_3 = 0;
    var_s2_2 = temp_v0_16 + 0x10;
    sp2C30 = temp_v0_16 + 0xC;
    var_a2 = 1;
    do {
        sp2C20 = var_a2;
        temp_a2 = var_a2 * 0x88;
        var_s7_3 = 0;
        sp2C2C = sp + (sp2C20 * 0x44);
        M2C_FIELD(var_s2_2, s32 *, -0x10) = 0x10000067;
        M2C_FIELD(var_s2_2, s32 *, -0xC) = 0;
        M2C_FIELD(var_s2_2, s32 *, -8) = 0x13000000;
        temp_a1 = sp2C04 + 0x20;
        sp2C04 = temp_a1;
        var_s1_3 = temp_a1 + 0x58;
        M2C_FIELD(var_s2_2, s64 *, 0) = (s64) ((0x30AA4000 << 0x20) | 0x8022);
        var_s3 = var_s1_3;
        M2C_FIELD(var_s2_2, s64 *, 8) = 0x431;
        *sp2C30 = 0x50000067;
        var_s2_2 += 0x20;
        var_s8 = temp_a2 + sp2C10;
        var_s6 = temp_a2 + sp2C1C;
        sp2C30 += 0x20;
        var_s5 = temp_a2 + sp2C18;
        var_s4_2 = temp_a2 + sp2C14;
loop_51:
        M2C_FIELD(var_s2_2, s32 *, -0x10) = 0x80;
        M2C_FIELD(var_s1_3, s32 *, -0x54) = 0x80;
        M2C_FIELD(var_s1_3, s32 *, -0x50) = 0x80;
        temp_s0 = (var_s7_3 * 8) + (var_t6_3 * 0x88);
        temp_v0_17 = sp + ((var_s7_3 * 4) + (var_t6_3 * 0x44));
        var_s7_3 += 1;
        var_s2_2 += 0x60;
        temp_a0 = sp2C10 + temp_s0;
        M2C_FIELD(var_s1_3, s32 *, -0x4C) = (s32) *temp_v0_17;
        temp_a1_2 = sp2C14 + temp_s0;
        temp_a3 = sp2C30 + 0x60;
        sp2C30 = temp_a3;
        sp2C04 += 0x60;
        M2C_FIELD(var_s1_3, s32 *, -0x48) = (s32) (*temp_a0 * 0x10);
        M2C_FIELD(var_s1_3, s32 *, -0x40) = 0;
        M2C_FIELD(var_s1_3, s32 *, -0x3C) = 0;
        M2C_FIELD(var_s1_3, s32 *, -0x44) = (s32) (*temp_a1_2 * 0x10);
        sp2C40 = var_t6_3;
        M2C_FIELD(var_s1_3, s32 *, -0x38) = (s32) (fptoui(temp_a0, temp_a1_2, sp2C18, temp_a3, *(sp2C18 + temp_s0)) * 0x10);
        temp_v0_18 = (fptoui(*(sp2C1C + temp_s0)) * 0x10) - _nHalfOffset;
        M2C_FIELD(var_s1_3, s32 *, -0x2C) = 0;
        M2C_FIELD(var_s1_3, s32 *, -0x30) = sp2C0C;
        M2C_FIELD(var_s1_3, s32 *, -0x34) = temp_v0_18;
        M2C_FIELD(var_s1_3, s32 *, -0x28) = 0x80;
        M2C_FIELD(var_s1_3, s32 *, -0x24) = 0x80;
        M2C_FIELD(var_s1_3, s32 *, -0x20) = 0x80;
        temp_f12 = *var_s5;
        var_s5 += 8;
        temp_v1_4 = *sp2C2C;
        temp_a2_2 = sp2C2C + 4;
        sp2C2C = temp_a2_2;
        M2C_FIELD(var_s1_3, s32 *, -0x1C) = temp_v1_4;
        temp_v0_19 = *var_s8;
        var_s8 += 8;
        M2C_FIELD(var_s1_3, s32 *, -0x18) = (s32) (temp_v0_19 * 0x10);
        temp_v1_5 = *var_s4_2;
        M2C_FIELD(var_s1_3, s32 *, -0x10) = 0;
        var_s4_2 += 8;
        M2C_FIELD(var_s1_3, s32 *, -0xC) = 0;
        M2C_FIELD(var_s1_3, s32 *, -0x14) = (s32) (temp_v1_5 * 0x10);
        temp_f12_2 = *var_s6;
        M2C_FIELD(var_s1_3, s32 *, -8) = (s32) (fptoui((s32 *) sp2C0C, (s32 *)0x80, temp_a2_2, temp_f12) * 0x10);
        var_s6 += 8;
        temp_v0_20 = (fptoui(temp_f12_2) * 0x10) - _nHalfOffset;
        M2C_FIELD(var_s1_3, s32 *, 0) = sp2C0C;
        M2C_FIELD(var_s1_3, s32 *, -4) = temp_v0_20;
        M2C_FIELD(var_s3, s32 *, 4) = 0;
        var_s3 += 0x60;
        var_s1_3 = var_s3;
        if (var_s7_3 < 0x11) {
            goto loop_51;
        }
        var_t6_3 = (s128) sp2C20;
        var_a2 = var_t6_3 + 1;
    } while (var_t6_3 < 0x20);
    return sp2C04;
}
