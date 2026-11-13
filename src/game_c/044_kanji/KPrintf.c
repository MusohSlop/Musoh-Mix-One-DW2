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
s32 KPutsStrLen();                              /* extern */
s8 ToUpper();                                     /* extern */
s32 __divdi3();                         /* extern */
s32 __moddi3();                         /* extern */
s32 _luspr();                             /* extern */
s32 _xuspr();                             /* extern */

void KPrintf(u8 *arg0, s8 *arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, f32 fparg0, f32 fparg2, f32 fparg4, f32 fparg6) {
    u8 sp200;
    u8 sp201;
    s8 sp202;
    s8 *sp210;
    u8 *sp214;
    f32 sp2F0;
    f32 sp2F4;
    f32 sp2F8;
    f32 sp2FC;
    s64 sp300;
    s64 sp308;
    s64 sp310;
    s64 sp318;
    s64 sp320;
    s64 sp328;
    s32 temp_a1_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_a1;
    s32 var_a2;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s6;
    s32 var_s8;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s64 *var_s5;
    s64 temp_a1;
    s64 var_s1_2;
    s64 var_s1_3;
    s8 *temp_a0;
    s8 *temp_a0_2;
    s8 *temp_v1;
    s8 var_a0;
    s8 var_s0;
    s8 var_s0_2;
    s8 var_s0_3;
    u32 var_v1;
    u32 var_v1_2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *var_a0_3;
    u8 *var_s4;
    u8 temp_a0_3;
    u8 temp_a0_4;
    u8 var_a0_2;

    sp300 = arg2;
    var_s4 = arg0;
    sp210 = arg1;
    var_s5 = &sp300;
    sp308 = arg3;
    sp310 = arg4;
    sp318 = arg5;
    sp320 = arg6;
    sp328 = arg7;
    sp2F0 = fparg0;
    sp2F4 = fparg2;
    sp2F8 = fparg4;
    sp2FC = fparg6;
    sp200 = -0x7FU;
    sp201 = 0x40;
    sp202 = 0;
    var_s0 = *arg1;
    sp210 = arg1 + 1;
    if (var_s0 != 0) {
loop_2:
        if (var_s0 != 0x25) {
            *var_s4 = var_s0;
            var_s4 += 1;
            if (((var_s0 < 0) && ((u32) (var_s0 & 0xFF) < 0xA0U)) || ((u32) ((var_s0 + 0x20) & 0xFF) < 0x1DU)) {
                *var_s4 = M2C_FIELD(sp210, u8 *, 0);
                sp210 += 1;
                goto block_84;
            }
            goto block_85;
        }
        var_s6 = 6;
        temp_v1 = sp210;
        var_s8 = 0;
        var_s2 = 0;
        var_s0_2 = M2C_FIELD(temp_v1, s8 *, 0);
        var_s1 = 0;
        if (var_s0_2 == 0x2D) {
            var_s8 = 1;
            sp210 = temp_v1 + 1;
            var_s0_2 = M2C_FIELD(temp_v1, s8 *, 1);
        }
        if (var_s0_2 == 0x30) {
            sp200 = -0x7EU;
            sp201 = 0x4F;
        } else {
            sp200 = -0x7FU;
            sp201 = 0x40;
        }
        if ((u32) (var_s0_2 - 0x30) < 0xAU) {
            var_a2 = 0;
            var_v1 = M2C_FIELD(sp210, s8 *, 0) - 0x30;
            if (var_v1 < 0xAU) {
                var_v0 = 0 * 0xA;
                do {
                    temp_a0 = sp210;
                    var_a2 = var_v0 + var_v1;
                    sp210 = temp_a0 + 1;
                    var_v1 = M2C_FIELD(temp_a0, s8 *, 1) - 0x30;
                    var_v0 = var_a2 * 0xA;
                } while (var_v1 < 0xAU);
            }
            var_s3 = var_a2 * 2;
        } else {
            var_s3 = 0;
        }
        var_s0_3 = M2C_FIELD(sp210, s8 *, 0);
        sp210 += 1;
        if (var_s0_3 == 0x2E) {
            var_v1_2 = M2C_FIELD(sp210, s8 *, 1) - 0x30;
            var_a1 = 0;
            if (var_v1_2 < 0xAU) {
                var_v0_2 = 0 * 0xA;
                do {
                    temp_a0_2 = sp210;
                    var_a1 = var_v0_2 + var_v1_2;
                    sp210 = temp_a0_2 + 1;
                    var_v1_2 = M2C_FIELD(temp_a0_2, s8 *, 1) - 0x30;
                    var_v0_2 = var_a1 * 0xA;
                } while (var_v1_2 < 0xAU);
            }
            var_s6 = var_a1 * 2;
            var_s2 = 1;
            var_s0_3 = M2C_FIELD(sp210, s8 *, 0);
            sp210 += 1;
        }
        var_a0 = ToUpper(var_s0_3 & 0xFF);
        if (var_a0 == 0x4C) {
            var_s1 = 1;
            temp_a0_3 = (u8) M2C_FIELD(sp210, s8 *, 0);
            var_s0_3 = M2C_FIELD(sp210, s8 *, 0);
            sp210 += 1;
            var_a0 = ToUpper(temp_a0_3);
        }
        if (var_a0 != 0x53) {
            if (var_a0 < 0x54) {
                if (var_a0 != 0x43) {
                    if (var_a0 < 0x44) {
                        if (var_a0 != 0) {
                            *var_s4 = var_s0_3;
                            goto block_84;
                        }
                    } else {
                        if (var_a0 != 0x44) {
                            *var_s4 = var_s0_3;
                            goto block_84;
                        }
                        var_s5 += 8;
                        if (var_s1 != 0) {
                            temp_a1 = (s64) (M2C_FIELD(var_s5, s64 *, -8) << 0x20) >> 0x20;
                            var_s1_2 = temp_a1;
                            if (temp_a1 < 0) {
                                M2C_FIELD(sp214, u8 *, 0) = -0x7FU;
                                var_s3 -= 2;
                                temp_v1_2 = sp214;
                                temp_v0 = temp_v1_2 + 1;
                                sp214 = temp_v0;
                                M2C_FIELD(temp_v1_2, s8 *, 1) = 0x7C;
                                sp214 = temp_v0 + 1;
                                var_s1_2 = -temp_a1;
                            }
                            if (var_s1_2 < 0xA) {
                                goto block_38;
                            }
                            var_s0_4 = _luspr(&sp214, __divdi3(var_s1_2, 0xA));
                            _luspr(&sp214, __moddi3(var_s1_2, 0xA));
                            goto block_59;
                        }
                        temp_a1_2 = (s32) M2C_FIELD(var_s5, s64 *, -8);
                        var_s1_2 = (s64) temp_a1_2;
                        if (temp_a1_2 < 0) {
                            M2C_FIELD(sp214, u8 *, 0) = -0x7FU;
                            var_s3 -= 2;
                            temp_v0_2 = sp214 + 1;
                            sp214 = temp_v0_2;
                            M2C_FIELD(sp214, u8 *, 1) = 0x7CU;
                            sp214 = temp_v0_2 + 1;
                            var_s1_2 = (s64) -temp_a1_2;
                        }
                        if (var_s1_2 >= 0xA) {
                            var_s0_4 = _luspr(&sp214, __divdi3(var_s1_2, 0xA));
                            _luspr(&sp214, __moddi3(var_s1_2, 0xA));
                            goto block_59;
                        }
                        goto block_38;
                        goto block_60;
                        goto block_85;
                    }
                } else {
                    var_s5 += 8;
                    var_s3_2 = var_s3 - 1;
                    M2C_FIELD(sp214, u8 *, 0) = M2C_FIELD(var_s5, u8 *, -8);
                    sp214 += 1;
                    goto block_63;
                }
            } else {
                if (var_a0 != 0x55) {
                    if (var_a0 != 0x58) {
                        *var_s4 = var_s0_3;
block_84:
                        var_s4 += 1;
                    } else {
                        var_s5 += 8;
                        if (var_s1 != 0) {
                            var_s1_3 = (s64) (M2C_FIELD(var_s5, s64 *, -8) << 0x20) >> 0x20;
                            if ((u32) var_s1_3 < 0x10U) {
                                if ((u32) var_s1_3 < 0xAU) {
                                    var_a0_2 = ((s64) (var_s1_3 << 0x20) >> 0x20) + 0x824F;
                                } else {
                                    goto block_56;
                                }
                                goto block_57;
                            }
                            goto block_58;
                        }
                        var_s1_3 = (s64) (s32) M2C_FIELD(var_s5, s64 *, -8);
                        if ((u32) var_s1_3 < 0x10U) {
                            if ((u32) var_s1_3 < 0xAU) {
                                var_a0_2 = ((s64) (var_s1_3 << 0x20) >> 0x20) + 0x824F;
                            } else {
block_56:
                                var_a0_2 = ((s64) (var_s1_3 << 0x20) >> 0x20) + 0x8260;
                            }
block_57:
                            M2C_FIELD(sp214, u8 *, 0) = (u8) (var_a0_2 >> 8);
                            temp_v1_3 = sp214 + 1;
                            sp214 = temp_v1_3;
                            M2C_FIELD(sp214, u8 *, 1) = var_a0_2;
                            sp214 = temp_v1_3 + 1;
                            var_s0_5 = 2;
                        } else {
block_58:
                            var_s0_4 = _xuspr(&sp214, (u64) var_s1_3 >> 4);
                            _xuspr(&sp214, var_s1_3 & 0xF);
                            goto block_59;
                        }
                        goto block_60;
                    }
                } else {
                    var_s5 += 8;
                    if (var_s1 != 0) {
                        var_s1_2 = (s64) (M2C_FIELD(var_s5, s64 *, -8) << 0x20) >> 0x20;
                        if (var_s1_2 >= 0xA) {
                            var_s0_4 = _luspr(&sp214, __divdi3(var_s1_2, 0xA));
                            _luspr(&sp214, __moddi3(var_s1_2, 0xA));
                            goto block_59;
                        }
                        goto block_38;
                    }
                    var_s1_2 = (s64) (s32) M2C_FIELD(var_s5, s64 *, -8);
                    if (var_s1_2 >= 0xA) {
                        var_s0_4 = _luspr(&sp214, __divdi3(var_s1_2, 0xA));
                        _luspr(&sp214, __moddi3(var_s1_2, 0xA));
block_59:
                        var_s0_5 = var_s0_4 + 2;
                    } else {
block_38:
                        temp_a0_4 = ((s64) (var_s1_2 << 0x20) >> 0x20) + 0x824F;
                        var_s0_5 = 2;
                        M2C_FIELD(sp214, u8 *, 0) = (u8) (temp_a0_4 >> 8);
                        temp_v1_4 = sp214 + 1;
                        sp214 = temp_v1_4;
                        M2C_FIELD(sp214, u8 *, 1) = temp_a0_4;
                        sp214 = temp_v1_4 + 1;
                    }
block_60:
                    var_s3_2 = var_s3 - var_s0_5;
block_63:
                    var_s2 = 0;
                    M2C_FIELD(sp214, u8 *, 0) = 0;
                    goto block_64;
                }
                goto block_85;
            }
        } else {
            var_s5 += 8;
            temp_v0_3 = M2C_FIELD(var_s5, u8 **, -8);
            sp214 = temp_v0_3;
            var_s3_2 = var_s3 - (KPutsStrLen(temp_v0_3) * 2);
block_64:
            if (var_s8 == 0) {
                var_s3_2 -= 1;
                if (var_s3_2 > 0) {
                    var_v1_3 = var_s3_2 - 1;
                    do {
                        M2C_FIELD(var_s4, u8 *, 0) = sp200;
                        temp_v0_4 = var_v1_3;
                        M2C_FIELD(var_s4, u8 *, 1) = sp201;
                        var_v1_3 -= 2;
                        var_s4 += 2;
                        var_s3_2 -= 2;
                    } while (temp_v0_4 > 0);
                }
            }
            if ((s8) M2C_FIELD(sp214, u8 *, 0) != 0) {
                do {
                    if (var_s2 != 0) {
                        var_a0_3 = sp214;
                        if (var_s6 > 0) {
                            goto block_72;
                        }
                    } else {
block_72:
                        var_s6 -= 1;
                        var_a0_3 = sp214;
                        *var_s4 = M2C_FIELD(sp214, u8 *, 0);
                        var_s4 += 1;
                    }
                    sp214 = var_a0_3 + 1;
                } while (M2C_FIELD(var_a0_3, s8 *, 1) != 0);
            }
            if ((var_s8 != 0) && (var_s3_2 > 0)) {
                var_v1_4 = (var_s3_2 - 1) - 1;
                do {
                    M2C_FIELD(var_s4, u8 *, 0) = -0x7FU;
                    temp_v0_5 = var_v1_4;
                    M2C_FIELD(var_s4, s8 *, 1) = 0x40;
                    var_v1_4 -= 2;
                    var_s4 += 2;
                } while (temp_v0_5 > 0);
            }
block_85:
            var_s0 = M2C_FIELD(sp210, s8 *, 0);
            sp210 += 1;
            if (var_s0 == 0) {
                goto block_86;
            }
            goto loop_2;
        }
    } else {
block_86:
        *var_s4 = 0;
    }
}
