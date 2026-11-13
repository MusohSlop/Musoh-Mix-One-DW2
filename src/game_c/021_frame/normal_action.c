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

s32 CollisionDetectLine(f32 *, M2C_UNK *, void *, f32 *, M2C_UNK); /* extern */
M2C_UNK GetViewAtp(f32 *);                          /* extern */
M2C_UNK PushOfViewData();             /* extern */
s32 RideHorse();                      /* extern */
void *SearchHorse(f32 *, u16);                      /* extern */
M2C_UNK SetVibration();    /* extern */
s32 check_player_arrow();                           /* extern */
M2C_UNK dismount_horse();                /* extern */
M2C_UNK effect_rambu_color(f32 *, u8);              /* extern */
M2C_UNK msSeOn3D();        /* extern */
M2C_UNK msSeOnId(); /* extern */
s32 rand();                                         /* extern */
M2C_UNK sceVu0ApplyMatrix(f32 *, void *, f32 *);    /* extern */
M2C_UNK set_motion(s16, void *, f32);               /* extern */
static M2C_UNK D_003a7290;                          /* unable to generate initializer: unknown type; const */

s32 normal_action(void *arg0, s32 arg6) {
    f32 sp[4] __attribute__((aligned(16)));
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp28;
    s64 sp30;                                       /* compiler-managed */
    s64 sp38;
    M2C_UNK sp40;
    f32 temp_a5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f12;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f2;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v1_3;
    s32 var_a6;
    s32 var_s6;
    s32 var_s8;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    u16 temp_a1;
    u16 temp_a1_2;
    u8 var_s3;
    u8 var_s3_2;
    void *temp_s1;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_6;

    var_a6 = arg6;
    var_s6 = 1;
    temp_s1 = arg0 + 0x50;
    temp_f2 = M2C_FIELD(temp_s1, f32 *, 0x1BC);
    var_s3 = 0x1FF;
    if (temp_f2 == 6.2831855f) {
        var_s6 = 0;
    }
    temp_f2_2 = temp_f2 - M2C_FIELD(temp_s1, f32 *, 0x44);
    var_f20 = temp_f2_2;
    if (temp_f2_2 > 3.1415927f) {
        var_f20 = temp_f2_2 - 6.2831855f;
    } else if (var_f20 <= -3.1415927f) {
        var_f20 += 6.2831855f;
    }
    var_f21 = M2C_FIELD(arg0, f32 *, 0x50);
    var_s8 = 1;
    if ((var_s6 != 0) && ((M2C_FIELD(M2C_FIELD(temp_s1, s32 **, 0x24), s64 *, 0) & 0x420) == 0x20)) {
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vcallms 0x20 */);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vcallms 0x20 */);
        temp_f0 = M2C_FIELD(temp_s1, f32 *, 0x10);
        sp28 = (temp_f0 * M2C_ERROR(/* unknown instruction: qmfc2 $a5, $vf2 */)) + (M2C_ERROR(/* unknown instruction: qmfc2 $a5, $vf2 */) * 0.2f);
        sp20 = (temp_f0 * M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */)) + (M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */) * 0.2f);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf2 */);
        M2C_ERROR(/* unknown instruction: vcallms 0x30 */);
        M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
        M2C_ERROR(/* unknown instruction: vwaitq */);
        if (!(M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */) < 12.0f)) {
            var_f0 = 12.0f;
        } else {
            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
            M2C_ERROR(/* unknown instruction: vwaitq */);
            var_f0 = M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */);
        }
        M2C_FIELD(temp_s1, f32 *, 0x10) = var_f0;
    }
    if ((M2C_FIELD(temp_s1, s32 *, 0x194) & 0x20) && ((s32) M2C_FIELD(M2C_FIELD(temp_s1, s32 **, 0x24), s64 *, 0) & 8)) {
        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v1) */);
        M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v0) */);
        M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
        M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($a0) */);
        M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
        M2C_ERROR(/* unknown instruction: vsqrt $q, $vf1x */);
        M2C_ERROR(/* unknown instruction: vwaitq */);
        temp_a5 = M2C_ERROR(/* unknown instruction: cfc2 $a5, $vi22 */);
        M2C_FIELD(temp_s1, f32 *, 0x10) = temp_a5;
        var_a6 = M2C_BITWISE(s32, temp_a5) & 0x7FFFFFFF;
        if (M2C_BITWISE(f32, var_a6) < 1.0f) {
            M2C_FIELD(temp_s1, f32 *, 0x10) = 0.0f;
        }
        temp_f2_3 = M2C_FIELD(temp_s1, f32 *, 0x10);
        if (temp_f2_3 != 0.0f) {
            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
            M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf2 */);
            M2C_ERROR(/* unknown instruction: vcallms 0x30 */);
            M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */);
        }
        if (var_s6 != 0) {
            M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) M2C_FIELD(temp_s1, f32 *, 0x1BC);
            M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) (temp_f2_3 + 4.0f);
        }
        var_s3 = 0xB;
        M2C_FIELD(temp_s1, f32 *, 0x14) = 14.0f;
    }
    if ((M2C_FIELD(temp_s1, s32 *, 0x194) & 4) && (M2C_FIELD(arg0, s16 *, 0x12) < M2C_FIELD(arg0, s16 *, 0x10))) {
        temp_v1 = M2C_FIELD(temp_s1, s32 **, 0x24);
        if (!((s32) M2C_FIELD(temp_v1, s64 *, 0) & 8)) {
            if ((M2C_FIELD(temp_v1, s64 *, 0) & 0x08000004) == 0x08000004) {
                M2C_FIELD(temp_s1, s16 *, 0x1B6) = 0;
                var_s3 = 0x7C;
                goto block_30;
            }
        } else {
            var_s3 = 0x7B;
            M2C_FIELD(temp_s1, s16 *, 0x1B6) = 0;
block_30:
            if (M2C_FIELD(arg0, u8 *, 0x17) == 0) {
                msSeOnId(0, 0x1E, 0x50, 0x40, 0x3C, 1, var_a6);
            }
        }
    }
    if (M2C_FIELD(temp_s1, s32 *, 0x194) & 0x20) {
        temp_s2 = M2C_FIELD(temp_s1, void **, 0x38);
        temp_a1 = M2C_FIELD(temp_s1, u16 *, 0x3C);
        if (temp_s2 != NULL) {
            if (((s16) temp_a1 == 0x51) && (*M2C_FIELD(temp_s2, s32 **, 0x24) & 1)) {
                sp10 = (s128) M2C_FIELD(temp_s2, s128 *, 0x50);
                dismount_horse(arg0, temp_a1);
                M2C_FIELD(temp_s1, s128 *, 0x50) = (s128) sp10;
                var_s3 = 0x52;
            } else if (temp_s2 == NULL) {
                goto block_38;
            }
        } else {
block_38:
            if (temp_a1 == 0) {
                sp10 = M2C_FIELD(temp_s1, f32 *, 0x150);
                sp14 = M2C_FIELD(temp_s1, f32 *, 0x180);
                sp18 = M2C_FIELD(temp_s1, f32 *, 0x158);
                temp_v0 = SearchHorse(&sp10, temp_a1);
                if ((temp_v0 != NULL) && (RideHorse(arg0, temp_v0) != 0)) {
                    sp30 = M2C_FIELD(&D_003a7290, s64 *, 0);
                    sp38 = M2C_FIELD(&D_003a7290, s64 *, 8);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($a2) */);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($v0) */);
                    M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($sp) */);
                    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf1 */);
                    M2C_ERROR(/* unknown instruction: qmtc2 $a5, $vf2 */);
                    M2C_ERROR(/* unknown instruction: vcallms 0x30 */);
                    temp_f2_4 = M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */) - M2C_FIELD(temp_v0, f32 *, 0x44);
                    if (temp_f2_4 > 3.1415927f) {
                        var_f1 = temp_f2_4 - 6.2831855f;
                    } else {
                        var_f1 = temp_f2_4;
                        if (var_f1 <= -3.1415927f) {
                            var_f1 += 6.2831855f;
                        }
                    }
                    var_f20 = var_f1;
                    var_s3 = 0x4F;
                    if (var_f20 < 0.0f) {
                        var_f0_2 = M2C_FIELD(temp_v0, f32 *, 0x44) + 1.5707964f;
                    } else {
                        var_s3 = 0x50;
                        var_f0_2 = M2C_FIELD(temp_v0, f32 *, 0x44) - 1.5707964f;
                        sp30 = -M2C_BITWISE(f32, sp30);
                    }
                    M2C_FIELD(temp_s1, f32 *, 0x44) = var_f0_2;
                    sceVu0ApplyMatrix(&sp30, temp_v0 + ((*(s32 *)0x70003FFC << 6) + 0xD0), &sp30);
                    if (CollisionDetectLine(&sp10, &sp40, temp_s1 + 0x150, &sp30, (M2C_FIELD(arg0, u8 *, 0x17) != 0) ? 1 : 2) != 0) {
                        sp30 = (s128) sp10;
                    }
                    M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s0) */);
                    M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s5) */);
                    M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                    M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s0) */);
                    M2C_FIELD(temp_s1, void **, 0x38) = temp_v0;
                    M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) M2C_FIELD(temp_s1, f32 *, 0x44);
                    M2C_FIELD(temp_s1, s128 *, 0x50) = (f32) (M2C_BITWISE(f32, M2C_FIELD(temp_s1, s128 *, 0x50)) + sp30);
                    M2C_FIELD(temp_s1, f32 *, 0x58) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x58) + M2C_BITWISE(f32, sp38));
                    M2C_FIELD(temp_s1, M2C_UNK32 *, 0x18) = 0;
                }
            }
        }
    }
    temp_v1_2 = M2C_FIELD(temp_s1, s32 **, 0x24);
    temp_a0 = (s32) M2C_FIELD(temp_v1_2, s64 *, 0);
    if ((temp_a0 & 2) && (M2C_FIELD(temp_s1, s32 *, 0x194) & 0x4000)) {
        var_s3 = (temp_a0 & 0x08000000) ? 0x58U : 6U;
    }
    temp_v1_3 = (s32) M2C_FIELD(temp_v1_2, s64 *, 0);
    if (temp_v1_3 & 0x80) {
        if (var_s6 == 0) {
            var_s3 = !(temp_v1_3 & 0x08000000) ? 0U : 0x51U;
        } else {
            var_f1_2 = 0.17453294f;
            if (!(var_f20 > 0.17453294f)) {
                var_f1_2 = var_f20;
                if (var_f20 < -0.17453294f) {
                    var_f1_2 = -0.17453294f;
                }
            }
            M2C_FIELD(temp_s1, f32 *, 0x44) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x44) + var_f1_2);
        }
    }
    var_v0_2 = (s32) M2C_FIELD(temp_v1_2, s64 *, 0);
    if ((M2C_FIELD(temp_v1_2, s64 *, 0) & 0x0A000000) == 0x02000000) {
        temp_v0_2 = M2C_FIELD(temp_s1, s32 *, 0x194);
        if (var_v0_2 < 0) {
            var_s3 = !(temp_v0_2 & 0x2000) ? 0x45U : var_s3;
        } else if (temp_v0_2 & 0x2000) {
            if (M2C_FIELD(arg0, u8 *, 0x17) == 0) {
                PushOfViewData(0x02000000, temp_v1_2);
            }
            temp_f0_2 = M2C_FIELD(temp_s1, f32 *, 0x44);
            var_s3 = 0x43;
            M2C_FIELD(temp_s1, s32 *, 0x1E0) = 0;
            M2C_FIELD(temp_s1, f32 *, 0x1D4) = temp_f0_2;
            M2C_FIELD(temp_s1, f32 *, 0x1E4) = temp_f0_2;
            M2C_FIELD(temp_s1, s32 *, 0x1D0) = 0;
        }
        var_v0_2 = M2C_FIELD(M2C_FIELD(temp_s1, s32 **, 0x24), s32 *, 0);
    }
    if ((var_v0_2 & 0x04000000) && (M2C_FIELD(temp_s1, s32 *, 0x194) & 7) && ((M2C_FIELD(arg0, u8 *, 0x17) != 0) || (check_player_arrow() != 0))) {
        if (!(M2C_FIELD(M2C_FIELD(temp_s1, s32 **, 0x24), s32 *, 0) & 0x08000000)) {
            temp_v0_3 = M2C_FIELD(temp_s1, s32 *, 0x194);
            if (!(temp_v0_3 & 1)) {
                if ((M2C_FIELD(temp_s1, s16 *, 0x3E) != 0x4B) && (temp_v0_3 & 2)) {
                    var_s3 = 0x4B;
                    M2C_FIELD(temp_s1, f32 *, 8) = 0.02f;
                    var_f21 = M2C_FIELD(arg0, f32 *, 0x50) + 1.0f;
                    msSeOn3D(M2C_FIELD(arg0, u8 *, 0x17) != 0, 0x16, 0x3C, temp_s1 + 0x150);
                } else if ((M2C_FIELD(arg0, s16 *, 0x12) == M2C_FIELD(arg0, s16 *, 0x10)) && (temp_v0_3 & 4)) {
                    M2C_FIELD(temp_s1, f32 *, 8) = 2.5f;
                    var_s3 = 0x4C;
                    if (M2C_FIELD(arg0, u8 *, 0x17) == 0) {
                        GetViewAtp(&sp30);
                        effect_rambu_color(&sp30, M2C_FIELD(arg0, u8 *, 0x29));
                        SetVibration(1, 0x28, 0xFF);
                        SetVibration(0, 0x3C, 1);
                    }
                    temp_s0 = M2C_FIELD(arg0, u8 *, 0x17) != 0;
                    M2C_FIELD(arg0, s16 *, 0x12) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x12) - 0x64);
                    temp_v0_4 = rand();
                    msSeOn3D(temp_s0, 0x17, ((temp_v0_4 - (((s32) ((temp_v0_4 > -1) ? temp_v0_4 : (temp_v0_4 + 3)) >> 2) * 4)) + 0x3A) & 0xFF, temp_s1 + 0x150);
                }
            } else {
                var_s3 = 0x4A;
            }
        } else {
            var_s3 = 0x64;
        }
    }
    if (var_s3 == 0x1FF) {
        temp_v1_4 = (s16) M2C_FIELD(temp_s1, u16 *, 0x3C);
        temp_a1_2 = M2C_FIELD(temp_s1, u16 *, 0x3C);
        switch ((u32) temp_v1_4) {                  /* irregular */
        case 0x0:
            if (var_s6 != 0) {
                var_s3 = 1;
                if (!(M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f20) & 0x7FFFFFFF)) <= 0.7853982f)) {
                    var_s3 = 2;
                    if (!(M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f20) & 0x7FFFFFFF)) >= 2.3561945f)) {
                        var_s3 = 3;
                        if (var_f20 > 0.7853982f) {
                            var_s3 = 4;
                        }
                    }
                }
                M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) M2C_FIELD(temp_s1, f32 *, 0x1BC);
                M2C_FIELD(temp_s1, M2C_UNK32 *, 0x18) = 0x40400000;
            }
            break;
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
            var_s3 = (var_s6 == 0) ? 0U : var_s3;
            break;
        case 0x6:
            temp_a0_2 = M2C_FIELD(temp_s1, s32 *, 0x194);
            if (!(temp_a0_2 & 0x4000)) {
                var_s3 = 0;
            } else if (var_s6 != 0) {
                var_s3 = (temp_a0_2 & 0x10000) ? 0x70U : 7U;
                if (!(M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f20) & 0x7FFFFFFF)) <= 0.7853982f)) {
                    if (M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f20) & 0x7FFFFFFF)) >= 2.3561945f) {
                        var_s3 += 1;
                    } else if (!(var_f20 > 0.7853982f)) {
                        var_s3 += 2;
                    } else {
                        var_s3 += 3;
                    }
                }
            }
            break;
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
            temp_a0_3 = M2C_FIELD(temp_s1, s32 *, 0x194);
            var_s3 = 0;
            if (temp_a0_3 & 0x4000) {
                if (var_s6 != 0) {
                    var_s3_2 = (temp_a0_3 & 0x10000) ? 0x70U : 7U;
                    var_v0_3 = temp_a1_2 << 0x10;
                    if (!(M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f20) & 0x7FFFFFFF)) <= 0.7853982f)) {
                        if (M2C_BITWISE(f32, (M2C_BITWISE(s32, var_f20) & 0x7FFFFFFF)) >= 2.3561945f) {
                            var_s3_2 += 1;
                        } else {
                            if (!(var_f20 > 0.7853982f)) {
                                var_s3_2 += 2;
                            } else {
                                var_s3_2 += 3;
                            }
                            var_v0_3 = temp_a1_2 << 0x10;
                        }
                    }
                    M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) M2C_FIELD(temp_s1, f32 *, 0x1BC);
                    var_s3 = ((var_s3_2 ^ (var_v0_3 >> 0x10)) == 0) ? 0x1FFU : var_s3_2;
                } else {
                    var_s3 = 6;
                }
            }
            break;
        case 0xB:
            if ((M2C_FIELD(temp_s1, f32 *, 0x14) == 13.0f) && (M2C_FIELD(temp_s1, s32 *, 0x194) & 0x8000)) {
                M2C_FIELD(temp_s1, f32 *, 0x14) = 14.0f;
            }
            temp_v0_5 = M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x30), s32 *, 4);
            if (temp_v0_5 >= 0) {
                var_f2 = (f32) temp_v0_5;
            } else {
                var_f2 = 2.0f * (f32) ((temp_v0_5 & 1) | ((u32) temp_v0_5 >> 1));
            }
            if (M2C_FIELD(arg0, f32 *, 0x50) == (var_f2 - M2C_FIELD(temp_s1, f32 *, 8))) {
                var_s8 = 0;
                var_s3 = M2C_FIELD(M2C_FIELD(temp_s1, s32 **, 0x24), u8 *, 8);
                var_f21 = -M2C_FIELD(temp_s1, f32 *, 0x14);
            }
            break;
        case 0x33:
            if ((f32) M2C_FIELD(temp_s1, s16 *, 0x1B2) >= 15300.0f) {
                var_s3 = 0x34;
            } else if (M2C_FIELD(temp_s1, s16 *, 0x1B4) >= 0xA) {
                var_s3 = 0x34;
            }
            break;
        case 0x2F:
        case 0x30:
            if (M2C_FIELD(arg0, u8 *, 0x1C) == 0) {
                temp_v1_5 = M2C_FIELD(temp_s1, s16 *, 0x1B2);
                var_v0_4 = temp_a1_2 << 0x10;
                if (temp_v1_5 < 0x12C) {
                    if ((M2C_FIELD(temp_s1, s32 *, 0x194) & 0x3F) || (var_s6 != 0)) {
                        temp_f1 = (f32) temp_v1_5;
                        var_v0_4 = temp_a1_2 << 0x10;
                        if (!(temp_f1 >= 30.0f)) {
                            if ((temp_f1 >= 10.0f) && (M2C_FIELD(temp_s1, s16 *, 0x1B4) >= 0xA)) {
                                var_v0_4 = temp_a1_2 << 0x10;
                                goto block_153;
                            }
                        } else {
                            goto block_153;
                        }
                    }
                } else {
block_153:
                    var_s3 = (((var_v0_4 >> 0x10) ^ 0x2F) == 0) ? 0x35U : 0x37U;
                }
            }
            break;
        }
        var_v0 = 0;
        if (var_s3 != 0x1FF) {
            goto block_199;
        }
    } else {
block_199:
        if (var_s8 != 0) {
            temp_v0_6 = M2C_FIELD(temp_s1, void **, 0x30);
            M2C_FIELD(temp_s1, s16 *, 0x3E) = (s16) var_s3;
            temp_v0_7 = M2C_FIELD(temp_v0_6, s32 *, 4);
            if (temp_v0_7 >= 0) {
                var_f0_3 = (f32) temp_v0_7;
            } else {
                var_f0_3 = 2.0f * (f32) ((temp_v0_7 & 1) | ((u32) temp_v0_7 >> 1));
            }
            var_f12 = var_f21;
            if (var_f0_3 < var_f21) {
                temp_v0_8 = M2C_FIELD(temp_v0_6, s32 *, 4);
                if (temp_v0_8 >= 0) {
                    M2C_FIELD(temp_s1, f32 *, 4) = (f32) temp_v0_8;
                } else {
                    var_f12 = 2.0f * (f32) ((temp_v0_8 & 1) | ((u32) temp_v0_8 >> 1));
                    goto block_207;
                }
            } else {
block_207:
                M2C_FIELD(temp_s1, f32 *, 4) = var_f12;
            }
        } else {
            set_motion((s16) var_s3, temp_s1, var_f21);
        }
        var_v0 = 1;
    }
    return var_v0;
}
