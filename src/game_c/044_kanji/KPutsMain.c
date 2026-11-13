/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define NULL 0
M2C_UNK KMakeSp();                 /* extern */
M2C_UNK KPutsPlconClear();                       /* extern */
u32 KPutsStrLen();                              /* extern */
M2C_UNK KWindowBCol();                           /* extern */
M2C_UNK KWindowFCol();                           /* extern */
M2C_UNK KWindowMCol();                           /* extern */
u32 PutKanji();                   /* extern */
s32 ToUpper();                                    /* extern */
extern s8 D_00416e70[];
extern s8 kc[];

u32 KPutsMain(u8 *arg0, s32 arg1, u32 arg2) {
    M2C_UNK *var_v0;
    s32 *var_a3;
    s32 *var_v1;
    s32 *var_v1_2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_6;
    s32 var_a0_7;
    u32 temp_a0;
    u32 temp_a1;
    u32 temp_a3;
    u32 temp_a6;
    u32 temp_v0_2;
    u32 temp_v0_7;
    u32 var_a0;
    u32 var_a0_2;
    u32 var_a1;
    u32 var_a2;
    u32 var_a2_2;
    u32 var_s4;
    u32 var_s5;
    u32 var_s6;
    u32 var_v0_2;
    u8 *var_s2;
    u8 temp_s0;
    u8 temp_s3;
    u8 temp_s8;

    var_s2 = arg0;
    if (arg2 < 0x100U) {
        var_s5 = arg2;
        KPutsPlconClear(var_s5);
        var_v0 = (M2C_UNK *)0x400000;
    } else {
        var_v1 = kc + 0x12E80;
        var_a0 = 0;
loop_3:
        var_s5 = var_a0;
        if (*var_v1 != 0) {
            var_a0 += 1;
            var_v1 += 0x10;
            if (var_a0 >= 0x100U) {
                var_s5 = 0;
            } else {
                goto loop_3;
            }
        }
        var_v0 = kc;
    }
    if (M2C_FIELD(var_v0, s32 *, 0x12DE0) != 2) {
        temp_a0 = M2C_FIELD(var_v0, u32 *, 0x12E3C);
        var_a2 = M2C_FIELD(var_v0, u32 *, 0x12E28);
        if (var_a2 < temp_a0) {
            var_v1_2 = (var_a2 * 4) + 0x15A90 + var_v0;
loop_24:
            var_s6 = var_a2;
            if (*var_v1_2 != 0) {
                var_a2 += 1;
                var_v1_2 += 4;
                if (var_a2 >= temp_a0) {
                    goto block_26;
                }
                goto loop_24;
            }
        } else {
block_26:
            var_s6 = 0;
        }
    } else {
        var_a0_2 = M2C_FIELD(var_v0, u32 *, 0x12E28);
        temp_a6 = KPutsStrLen(var_s2);
        temp_a3 = M2C_FIELD(var_v0, u32 *, 0x12E3C);
        var_a1 = 0;
        var_a2_2 = var_a0_2;
        if (var_a0_2 < temp_a3) {
            var_a3 = (var_a0_2 * 4) + 0x15A90 + var_v0;
loop_12:
            if (0x2A == 0) {
                M2C_BREAK(0);
            }
            temp_a1 = ((var_a0_2 % 42U) == 0) ? 0U : var_a1;
            if (*var_a3 == 0) {
                var_a1 = temp_a1 + 1;
                if (temp_a1 == 0) {
                    var_a2_2 = var_a0_2;
                    var_a1 = 1;
                }
                var_a0_2 += 1;
                if (var_a1 >= temp_a6) {
                    var_s6 = var_a2_2;
                } else {
                    goto block_20;
                }
            } else {
                var_a1 = 0;
                var_a0_2 += 1;
block_20:
                var_a3 += 4;
                if (var_a0_2 >= temp_a3) {
                    goto block_21;
                }
                goto loop_12;
            }
        } else {
block_21:
            var_s6 = M2C_FIELD(kc, u32 *, 0x12E28);
        }
    }
    M2C_FIELD(kc, u32 *, 0x12E20) = (u32) M2C_FIELD(kc, u32 *, 0x12E04);
    M2C_FIELD(kc, u32 *, 0x12E24) = (u32) M2C_FIELD(kc, u32 *, 0x12E08);
    var_s4 = var_s6;
    if (*var_s2 != 0) {
        var_v0_2 = var_s4 * 0;
        do {
            temp_s0 = M2C_FIELD(var_s2, u8 *, 0);
            temp_s8 = M2C_FIELD(var_s2, u8 *, 1);
            temp_s3 = M2C_FIELD(var_s2, u8 *, 2);
            if ((var_v0_2 >= 2U) || ((var_s4 / 42U) != (var_s6 / 42U))) {
                KMakeSp(var_s5, arg1, 0);
            }
            var_s6 = var_s4;
            if (temp_s0 == 0xA) {
                KMakeSp(var_s5, arg1, 0);
                M2C_FIELD(D_00416e70, s32 *, 0x2E04) = 0;
                temp_v0 = M2C_FIELD(D_00416e70, s32 *, 0x2E08) + 1;
                M2C_FIELD(D_00416e70, s32 *, 0x2E20) = 0;
                M2C_FIELD(D_00416e70, s32 *, 0x2E24) = temp_v0;
                M2C_FIELD(D_00416e70, s32 *, 0x2E08) = temp_v0;
            } else {
                if ((u32) M2C_FIELD(kc, u32 *, 0x12E04) >= (u32) M2C_FIELD(kc, u32 *, 0x12DFC)) {
                    KMakeSp(var_s5, arg1, 0);
                    M2C_FIELD(kc, u32 *, 0x12E04) = 0U;
                    temp_v0_2 = M2C_FIELD(kc, u32 *, 0x12E08) + 1;
                    M2C_FIELD(kc, u32 *, 0x12E20) = 0U;
                    M2C_FIELD(kc, u32 *, 0x12E24) = temp_v0_2;
                    M2C_FIELD(kc, u32 *, 0x12E08) = temp_v0_2;
                }
                if ((u32) M2C_FIELD(kc, u32 *, 0x12E08) >= (u32) M2C_FIELD(kc, u32 *, 0x12E00)) {
                    KMakeSp(var_s5, arg1, 0);
                    M2C_FIELD(kc, u32 *, 0x12E04) = 0U;
                    M2C_FIELD(kc, u32 *, 0x12E08) = 0U;
                    M2C_FIELD(kc, u32 *, 0x12E20) = 0U;
                    M2C_FIELD(kc, u32 *, 0x12E24) = 0U;
                }
                if (temp_s0 == 0x1B) {
                    temp_v0_3 = ToUpper(temp_s8);
                    switch (temp_v0_3) {            /* irregular */
                    default:
                        var_a0_3 = temp_s3 - 0x30;
                        if (temp_v0_3 != 0x42) {

                        } else {
                            if ((u32) (var_a0_3 & 0xFF) >= 0xAU) {
                                temp_v0_4 = ToUpper(temp_s3);
                                var_a0_3 = ((u32) ((temp_v0_4 - 0x41) & 0xFF) <= 5U) ? (temp_v0_4 - 0x37) : 0;
                            }
                            var_s2 += 2;
                            KWindowBCol(var_a0_3);
                        }
                        break;
                    case 0x43:
                        KMakeSp(var_s5, arg1, 0);
                        var_a0_4 = temp_s3 - 0x30;
                        if ((u32) (var_a0_4 & 0xFF) >= 0xAU) {
                            temp_v0_5 = ToUpper(temp_s3);
                            var_a0_4 = ((u32) ((temp_v0_5 - 0x41) & 0xFF) <= 5U) ? (temp_v0_5 - 0x37) : 0;
                        }
                        var_s2 += 2;
                        KWindowMCol(var_a0_4);
                        break;
                    case 0x46:
                        KMakeSp(var_s5, arg1, 0);
                        var_a0_5 = temp_s3 - 0x30;
                        if ((u32) (var_a0_5 & 0xFF) >= 0xAU) {
                            temp_v0_6 = ToUpper(temp_s3);
                            var_a0_5 = ((u32) ((temp_v0_6 - 0x41) & 0xFF) <= 5U) ? (temp_v0_6 - 0x37) : 0;
                        }
                        var_s2 += 2;
                        KWindowFCol(var_a0_5);
                        break;
                    }
                } else {
                    if (temp_s0 == 0x20) {
                        var_a0_6 = 0x8140;
                        goto block_67;
                    }
                    if ((u32) (temp_s0 - 0x30) < 0xAU) {
                        var_a0_6 = temp_s0 + 0x821F;
                        goto block_67;
                    }
                    temp_v0_7 = (temp_s0 - 0x41) & 0xFF;
                    if (temp_v0_7 < 0x3AU) {
                        if (temp_v0_7 < 0x1AU) {
                            var_a0_7 = temp_s0 + 0x821F;
                            goto block_63;
                        }
                        if ((u32) (temp_s0 - 0x61) < 0x1AU) {
                            var_a0_7 = temp_s0 + 0x8220;
block_63:
                            var_s4 = PutKanji(var_a0_7, var_s5, var_s6, arg1);
                            M2C_FIELD(D_00416e70, s32 *, 0x2E04) = (s32) (M2C_FIELD(D_00416e70, s32 *, 0x2E04) + 1);
                        }
                    } else if (((u32) ((temp_s0 + 0x80) & 0xFF) < 0x20U) || ((u32) ((temp_s0 + 0x20) & 0xFF) < 0x1DU)) {
                        var_a0_6 = (temp_s0 << 8) | temp_s8;
                        var_s2 += 1;
block_67:
                        var_s4 = PutKanji(var_a0_6, var_s5, var_s4, arg1);
                        M2C_FIELD(kc, u32 *, 0x12E04) = (u32) (M2C_FIELD(kc, u32 *, 0x12E04) + 1);
                    }
                }
            }
            var_s2 += 1;
            var_v0_2 = var_s4 - var_s6;
        } while (*var_s2 != 0);
    }
    if (M2C_FIELD(((M2C_FIELD(kc, s32 *, 0x176C4) * 0x18) + (kc + 0x10000)), s32 *, 0x3E80) != 0) {
        KMakeSp(var_s5, arg1, 0);
    }
    return var_s5;
}
