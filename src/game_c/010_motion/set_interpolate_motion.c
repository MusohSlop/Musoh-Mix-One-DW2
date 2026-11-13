/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int s128 __attribute__((mode(TI)));
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

f32 fmodf(f32, f32, f32, f32);                      /* extern */

void set_interpolate_motion(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 fparg0) {
    u32 sp4;
    s32 sp8;
    s32 spC;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    s32 sp40;
    f32 *temp_s1;
    f32 *var_v0;
    f32 *var_v0_2;
    f32 *var_v1_2;
    f32 temp_a0_2;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f2;
    s32 temp_a0;
    s32 temp_s8;
    s32 var_a0;
    s32 var_a1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s3;
    s32 var_v1;
    u32 temp_a3;
    u32 temp_v1;
    u32 var_a1;
    void *temp_s0;
    void *temp_v0;
    void *var_a2;
    void *var_s0;
    void *var_s0_2;
    void *var_s1;

    var_s2 = arg2;
    var_s0 = M2C_FIELD(arg1, s32 *, 0xC) + (var_s2 * 0x90);
    if (arg3 >= var_s2) {
        do {
            M2C_FIELD(var_s0, s8 *, 0x8D) = 0;
            var_s2 += 1;
            var_s0 += 0x90;
        } while (arg3 >= var_s2);
    }
    temp_s8 = M2C_FIELD(arg0, s32 *, 0);
    var_s1 = arg0 + 8;
    var_s2_2 = 0;
    sp40 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_s8 > 0) {
        do {
            temp_v1 = M2C_FIELD(var_s1, u32 *, 0);
            temp_s1 = var_s1 + 4;
            temp_a3 = temp_v1 & 0xFF;
            var_a1 = (temp_v1 >> 8) & 0x1F;
            temp_a0 = (temp_v1 >> 0xD) & 7;
            sp4 = var_a1;
            spC = temp_a0;
            sp8 = (temp_v1 >> 0x10) & 3;
            if (temp_a3 >= (u32) arg2) {
                if ((u32) arg3 >= temp_a3) {
                    var_v1 = 0;
                    sp10 = 0.0f;
                    if (temp_a0 == 1) {
                        sp20 = 0.0f;
                        sp2C = M2C_FIELD(var_s1, f32 *, 4);
                        sp14 = (f32) sp40;
                        sp24 = 0.0f;
                        sp28 = 0.0f;
                    } else {
                        if (M2C_FIELD(var_s1, f32 *, 4) <= fparg0) {
                            var_v0 = temp_s1;
                            var_a1 = temp_a0 * 4;
                            do {
                                temp_f1 = *var_v0;
                                var_v0 += var_a1;
                                var_v1 += temp_a0;
                            } while (*var_v0 <= fparg0);
                            sp10 = temp_f1;
                        }
                        temp_v0 = (var_v1 * 4) + temp_s1;
                        sp14 = M2C_FIELD(temp_v0, f32 *, 0);
                        sp20 = M2C_FIELD(temp_v0, f32 *, 4);
                        sp24 = M2C_FIELD(temp_v0, f32 *, 8);
                        sp28 = M2C_FIELD(temp_v0, f32 *, 0xC);
                        sp2C = M2C_FIELD(temp_v0, f32 *, 0x10);
                    }
                    sp18 = sp10;
                    temp_f1_2 = (fparg0 - sp10) / (sp14 - sp10);
                    temp_s0 = M2C_FIELD(arg1, s32 *, 0xC) + (temp_a3 * 0x90);
                    M2C_FIELD(temp_s0, u8 *, 0x8D) = (u8) (M2C_FIELD(temp_s0, u8 *, 0x8D) | (1 << var_a1));
                    temp_f12 = (sp20 * temp_f1_2 * temp_f1_2 * temp_f1_2) + (sp24 * temp_f1_2 * temp_f1_2) + (sp28 * temp_f1_2) + sp2C;
                    if (sp4 < 6U) {
                        temp_a0_2 = *((sp4 * 4) + &jtbl_003a70b0);
                        switch (sp4) {
                        case 0:
                            M2C_FIELD(temp_s0, f32 *, 0x20) = fmodf(temp_a0_2, M2C_BITWISE(f32, var_a1), temp_f12, 6.2831855f);
                            break;
                        case 1:
                            M2C_FIELD(temp_s0, f32 *, 0x24) = fmodf(temp_a0_2, M2C_BITWISE(f32, var_a1), temp_f12, 6.2831855f);
                            break;
                        case 2:
                            M2C_FIELD(temp_s0, f32 *, 0x28) = fmodf(temp_a0_2, M2C_BITWISE(f32, var_a1), temp_f12, 6.2831855f);
                            break;
                        case 3:
                            M2C_FIELD(temp_s0, f32 *, 0x30) = temp_f12;
                            break;
                        case 4:
                            M2C_FIELD(temp_s0, f32 *, 0x34) = temp_f12;
                            if (temp_a3 == 0) {
                                M2C_FIELD(temp_s0, f32 *, 0x34) = (f32) (temp_f12 * M2C_FIELD(arg1, f32 *, 0x21D0));
                            }
                            break;
                        case 5:
                            M2C_FIELD(temp_s0, f32 *, 0x38) = temp_f12;
                            break;
                        }
                    }
                }
            }
            var_s2_2 += 1;
            var_s1 = temp_s1 + (spC * (temp_v1 >> 0x12) * 4);
        } while (var_s2_2 < temp_s8);
    }
    var_s2_3 = arg2;
    var_a0 = arg3 < var_s2_3;
    var_s0_2 = M2C_FIELD(arg1, s32 *, 0xC) + (var_s2_3 * 0x90);
    if (var_a0 == 0) {
        do {
            var_s3 = var_s2_3 + 1;
            var_a2 = var_s0_2 + 0x90;
            if (M2C_FIELD(var_s0_2, u8 *, 0x8D) & 7) {
                M2C_FIELD(var_s0_2, f32 *, 0) = fmodf(M2C_BITWISE(f32, var_a0), M2C_FIELD(var_s0_2, f32 *, 0), 6.2831855f);
                M2C_FIELD(var_s0_2, f32 *, 4) = fmodf(M2C_FIELD(var_s0_2, f32 *, 4), 6.2831855f);
                var_f2 = M2C_FIELD(var_s0_2, f32 *, 0x20) - M2C_FIELD(var_s0_2, f32 *, 0);
                M2C_FIELD(var_s0_2, f32 *, 8) = fmodf(M2C_FIELD(var_s0_2, f32 *, 8), 6.2831855f);
                if (var_f2 > 3.1415927f) {
                    var_f2 -= 6.2831855f;
                } else if (var_f2 <= -3.1415927f) {
                    var_f2 += 6.2831855f;
                }
                var_f1 = M2C_FIELD(var_s0_2, f32 *, 0x24) - M2C_FIELD(var_s0_2, f32 *, 4);
                if (var_f1 > 3.1415927f) {
                    var_f1 -= 6.2831855f;
                } else if (var_f1 <= -3.1415927f) {
                    var_f1 += 6.2831855f;
                }
                var_f1_2 = M2C_FIELD(var_s0_2, f32 *, 0x28) - M2C_FIELD(var_s0_2, f32 *, 8);
                if (var_f1_2 > 3.1415927f) {
                    var_f1_2 -= 6.2831855f;
                } else if (var_f1_2 <= -3.1415927f) {
                    var_f1_2 += 6.2831855f;
                }
                var_f1_3 = M2C_FIELD(var_s0_2, f32 *, 0) + 3.1415927f;
                if (var_f1_3 > 3.1415927f) {
                    var_f1_3 -= 6.2831855f;
                } else if (var_f1_3 <= -3.1415927f) {
                    var_f1_3 += 6.2831855f;
                }
                sp30 = var_f1_3;
                var_f0 = 3.1415927f - M2C_FIELD(var_s0_2, f32 *, 4);
                if (var_f0 > 3.1415927f) {
                    var_f0 -= 6.2831855f;
                } else if (var_f0 <= -3.1415927f) {
                    var_f0 += 6.2831855f;
                }
                sp34 = var_f0;
                var_f0_2 = M2C_FIELD(var_s0_2, f32 *, 8) + 3.1415927f;
                if (var_f0_2 > 3.1415927f) {
                    var_f0_2 -= 6.2831855f;
                } else if (var_f0_2 <= -3.1415927f) {
                    var_f0_2 += 6.2831855f;
                }
                sp38 = var_f0_2;
                var_f0_3 = M2C_FIELD(var_s0_2, f32 *, 0x20) - sp30;
                if (var_f0_3 > 3.1415927f) {
                    var_f0_3 -= 6.2831855f;
                } else if (var_f0_3 <= -3.1415927f) {
                    var_f0_3 += 6.2831855f;
                }
                var_f1_4 = M2C_FIELD(var_s0_2, f32 *, 0x24) - sp34;
                if (var_f1_4 > 3.1415927f) {
                    var_f1_4 -= 6.2831855f;
                } else if (var_f1_4 <= -3.1415927f) {
                    var_f1_4 += 6.2831855f;
                }
                var_f1_5 = M2C_FIELD(var_s0_2, f32 *, 0x28) - sp38;
                if (var_f1_5 > 3.1415927f) {
                    var_f1_5 -= 6.2831855f;
                } else if (var_f1_5 <= -3.1415927f) {
                    var_f1_5 += 6.2831855f;
                }
                var_a0 = (s32) var_s0_2;
                if ((M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f2) & 0x7FFFFFFF)) + M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f1) & 0x7FFFFFFF)) + M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f1_2) & 0x7FFFFFFF))) < (M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f0_3) & 0x7FFFFFFF)) + M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f1_4) & 0x7FFFFFFF)) + M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f1_5) & 0x7FFFFFFF)))) {
                    sp30 = M2C_FIELD(var_s0_2, f32 *, 0);
                    sp34 = M2C_FIELD(var_s0_2, f32 *, 4);
                    sp38 = M2C_FIELD(var_s0_2, f32 *, 8);
                    sp3C = M2C_FIELD(var_s0_2, f32 *, 0xC);
                }
                var_s3 = var_s2_3 + 1;
                var_a2 = var_s0_2 + 0x90;
                var_v1_2 = &sp30;
                var_v0_2 = var_a0 + 0x20;
                var_a1_2 = 2;
                do {
                    temp_f1_3 = *var_v0_2;
                    var_f0_4 = temp_f1_3 - *var_v1_2;
                    if (var_f0_4 > 3.1415927f) {
                        var_f0_4 -= 6.2831855f;
                    } else if (var_f0_4 <= -3.1415927f) {
                        var_f0_4 += 6.2831855f;
                    }
                    *var_a0 = (f32) (temp_f1_3 - var_f0_4);
                    var_v1_2 += 4;
                    var_a0 += 4;
                    var_a1_2 -= 1;
                    var_v0_2 += 4;
                } while (var_a1_2 >= 0);
            }
            var_s2_3 = var_s3;
            var_s0_2 = var_a2;
        } while (arg3 >= var_s2_3);
    }
}
