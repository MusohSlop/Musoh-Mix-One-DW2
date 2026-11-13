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

M2C_UNK SetArrow2(f32 *, void *, void *, s32);      /* extern */
M2C_UNK SetCharaVoice();                  /* extern */
M2C_UNK effect_hajiki(f32 *, M2C_UNK *);            /* extern */
M2C_UNK effect_hajiki_light(f32 *, M2C_UNK *);      /* extern */
M2C_UNK effect_sibuki(f32 *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK effect_smoke(f32 *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 fptosi(f32, f32);                               /* extern */
M2C_UNK msSeOn3D();            /* extern */
s32 rand();                              /* extern */
M2C_UNK sceVu0ApplyMatrix(f32 *, M2C_UNK *, f32 *, s32, f32, f32, f32); /* extern */
M2C_UNK use_player_bow();                    /* extern */
extern f32 gShootPosition;

void set_motion_effect(void *arg0) {
    f32 sp[4] __attribute__((aligned(16)));
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    M2C_UNK sp20;
    f32 sp30;
    M2C_UNK sp40;
    M2C_UNK var_a4;
    M2C_UNK var_a4_2;
    f32 *var_a2;
    f32 *var_v1;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f1_2;
    s16 temp_a0;
    s16 temp_a3;
    s16 temp_v1;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u16 temp_a0_4;
    u16 temp_a1;
    u16 temp_s0;
    u16 temp_v0_4;
    u16 temp_v1_2;
    u16 var_s0_3;
    u32 temp_s5;
    u8 temp_a0_3;
    u8 var_s0;
    void *temp_a0_2;
    void *temp_a1_2;
    void *temp_s1;
    void *temp_s4;
    void *temp_v0_5;
    void *temp_v1_3;

    temp_s1 = arg0 + 0x50;
    if (M2C_FIELD(arg0, u8 *, 0x28) != 0x1A) {
        if ((M2C_FIELD(arg0, f32 *, 0x50) == M2C_FIELD(temp_s1, f32 *, 8)) && ((temp_v1 = M2C_FIELD(temp_s1, s16 *, 0x3C), (temp_v1 == 0x64)) || (temp_v1 == 0x4A) || (temp_v1 == 0x4B) || (temp_v1 == 0x4C))) {
            M2C_ERROR(/* unknown instruction: vsub.xyzw $vf4xyzw, $vf0xyzw, $vf0xyzw */);
            M2C_ERROR(/* unknown instruction: vadd.w $vf4w, $vf4w, $vf0w */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf5xyzw, $vf4xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf6xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: vmr32.xyzw $vf7xyzw, $vf6xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf4, 0x30($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf5, 0x20($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, 0x10($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf7, ($s2) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf1, ($v0) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf2, ($v1) */);
            M2C_ERROR(/* unknown instruction: vcallms 0x50 */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf16, ($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf17, 0x10($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf18, 0x20($s2) */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf19, 0x30($s2) */);
            if (M2C_FIELD(arg0, u8 *, 0x17) == 0) {
                use_player_bow(M2C_ERROR(/* unknown instruction: qmfc2.i $a5, $vf1 */));
                var_a2 = &gShootPosition;
                goto block_10;
            }
            if (M2C_FIELD(temp_s1, u8 *, 0x190) != 0) {
                var_a2 = &gShootPosition + 0x10;
block_10:
                sceVu0ApplyMatrix(&sp30, &sp40, var_a2);
                var_v1 = &sp30;
            } else {
                var_v1 = &sp30;
                *var_v1 = (s128) M2C_FIELD(temp_s1, s128 *, 0x150);
            }
            temp_a3 = M2C_FIELD(temp_s1, s16 *, 0x3C);
            SetArrow2(var_v1, temp_s1 + 0x1E0, arg0, ((temp_a3 ^ 0x64) == 0) ? 0 : (temp_a3 - 0x4A));
        }
        if (M2C_FIELD(temp_s1, u8 *, 0x190) != 0) {
            temp_s4 = M2C_FIELD(temp_s1, void **, 0x34);
            temp_a0 = M2C_FIELD(temp_s1, s16 *, 0x3C);
            temp_a1 = (u16) M2C_FIELD(temp_s1, s16 *, 0x3C);
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x50);
            temp_s5 = (u32) (M2C_FIELD(temp_s4, s32 *, 0x21DC) & 0x60) >> 5;
            if ((temp_a0 != 0x6E) || (temp_f2 != M2C_FIELD(temp_s1, f32 *, 8))) {
                var_v0 = temp_a1 << 0x10;
                if (temp_a0 == 0x67) {
                    temp_v0 = M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x30), s32 *, 4);
                    if (temp_v0 >= 0) {
                        var_f1 = (f32) temp_v0;
                    } else {
                        var_f1 = 2.0f * (f32) ((temp_v0 & 1) | ((u32) temp_v0 >> 1));
                    }
                    var_v0 = temp_a1 << 0x10;
                    if (temp_f2 != (var_f1 - M2C_FIELD(temp_s1, f32 *, 8))) {
                        goto block_21;
                    }
                    goto block_28;
                }
block_21:
                if ((var_v0 >> 0x10) == 0x69) {
                    temp_v0_2 = M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x30), s32 *, 4);
                    if (temp_v0_2 >= 0) {
                        var_f1_2 = (f32) temp_v0_2;
                    } else {
                        var_f1_2 = 2.0f * (f32) ((temp_v0_2 & 1) | ((u32) temp_v0_2 >> 1));
                    }
                    if (temp_f2 != (var_f1_2 - M2C_FIELD(temp_s1, f32 *, 8))) {
                        goto block_26;
                    }
                    goto block_28;
                }
block_26:
                if ((M2C_FIELD(temp_s1, s16 *, 0x3C) == 0x6B) && (M2C_FIELD(arg0, f32 *, 0x50) == 27.0f)) {
                    goto block_28;
                }
            } else {
block_28:
                sceVu0ApplyMatrix(sp, temp_s1 + ((*(s32 *)0x70003FFC << 6) + 0xD0), sp, 0, -50.0f, -100.0f, 1.0f);
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($sp) */);
                M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($a1) */);
                if (M2C_FIELD(arg0, u8 *, 0x17) == 0) {
                    effect_hajiki(sp, &sp20);
                } else {
                    effect_hajiki_light(sp, &sp20);
                }
            }
            temp_v1_2 = (u16) M2C_FIELD(temp_s1, s16 *, 0x3C);
            var_v0_2 = temp_v1_2 << 0x10;
            if ((u32) (temp_v1_2 - 0xE) < 2U) {
                if (M2C_FIELD(arg0, f32 *, 0x50) != M2C_FIELD(temp_s1, f32 *, 8)) {
                    var_v0_2 = temp_v1_2 << 0x10;
                    goto block_34;
                }
                goto block_38;
            }
block_34:
            if ((var_v0_2 >> 0x10) == 0x89) {
                temp_v0_3 = fptosi(M2C_FIELD(arg0, f32 *, 0x50));
                temp_v0_4 = M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x24), u16 *, 0xC);
                if ((temp_v0_3 >= (s32) temp_v0_4) && (temp_v0_3 < (temp_v0_4 + 0x14)) && !(rand(temp_v0_3) & 7)) {
block_38:
                    var_a4 = 0x60;
                    if (M2C_FIELD(temp_s4, f32 *, 0x2130) < 128.0f) {
                        var_a4 = 0x30;
                    }
                    temp_v0_5 = M2C_FIELD((M2C_FIELD(temp_s4, s32 *, 0xC) + ((*(s32 *)0x70003FFC ^ 1) * 4)), void **, 0x500);
                    temp_a0_2 = temp_v0_5 + 0x30;
                    sp10 = M2C_FIELD(temp_v0_5, f32 *, 0x30);
                    sp14 = M2C_FIELD(temp_a0_2, f32 *, 4);
                    sp1C = 1.0f;
                    sp18 = M2C_FIELD(temp_a0_2, f32 *, 8);
                    switch (temp_s5) {              /* switch 1; irregular */
                    case 0:                         /* switch 1 */
                        effect_smoke(sp, 0xA6, 0x99, 0x86, var_a4, 0x42200000);
                        effect_smoke(&sp10, 0xA6, 0x99, 0x86, var_a4, 0x42200000);
                        break;
                    case 3:                         /* switch 1 */
                        effect_sibuki(sp, 0x96, 0xA0, 0xB4, var_a4, 0x42200000);
                        effect_sibuki(&sp10, 0x96, 0xA0, 0xB4, var_a4, 0x42200000);
                        break;
                    }
                }
            }
            if (M2C_FIELD(temp_s1, s16 *, 0x3C) >= 0x80) {
                temp_v1_3 = M2C_FIELD(temp_s1, void **, 0x2C);
                temp_a0_3 = M2C_FIELD(temp_v1_3, u8 *, 0x16);
                if (fptosi(M2C_FIELD(arg0, f32 *, 0x50)) == temp_a0_3) {
                    var_s0 = M2C_FIELD(temp_v1_3, u8 *, 0x15);
                    switch (var_s0) {               /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        temp_v0_6 = rand((s32) temp_a0_3);
                        var_s0_2 = (s32) (temp_v0_6 - (((s32) ((temp_v0_6 > -1) ? temp_v0_6 : (temp_v0_6 + 3)) >> 2) * 4)) % 3;
block_52:
                        var_s0 = (u8) (((var_s0_2 ^ 2) == 0) ? -1 : var_s0_2);
                        break;
                    case 1:                         /* switch 2 */
                        temp_v0_7 = rand((s32) temp_a0_3);
                        var_s0_2 = (s32) ((temp_v0_7 - (((s32) ((temp_v0_7 > -1) ? temp_v0_7 : (temp_v0_7 + 3)) >> 2) * 4)) + 1) % 3;
                        goto block_52;
                    }
                    if ((s32) var_s0 >= 0) {
                        SetCharaVoice(arg0, (s8) var_s0);
                    }
                    M2C_FIELD(temp_s1, u8 *, 0x18F) = var_s0;
                }
                if ((M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x2C), u16 *, 4) & 1) && (fptosi(M2C_FIELD(arg0, f32 *, 0x50)) == 1)) {
                    msSeOn3D(M2C_FIELD(arg0, u8 *, 0x17) != 0, 0x16U, 0x3C, temp_s1 + 0x150);
                }
            }
            temp_s2 = M2C_FIELD(arg0, u8 *, 0x17) != 0;
            temp_a1_2 = M2C_FIELD(temp_s1, void **, 0x24);
            if (fptosi(M2C_FIELD(arg0, f32 *, 0x50)) == M2C_FIELD(temp_a1_2, u16 *, 0xC)) {
                temp_s0 = M2C_FIELD(temp_a1_2, u16 *, 0xA);
                if (temp_s0 == 0x15) {
                    msSeOn3D(temp_s2, 0x15U, 0x3C, temp_s1 + 0x150);
                } else {
                    temp_v0_8 = rand(temp_s2, temp_a1_2);
                    msSeOn3D(temp_s2, temp_s0, ((temp_v0_8 - (((s32) ((temp_v0_8 > -1) ? temp_v0_8 : (temp_v0_8 + 3)) >> 2) * 4)) + 0x3A) & 0xFF, temp_s1 + 0x150);
                }
            }
            if ((((u32) ((u16) M2C_FIELD(temp_s1, s16 *, 0x3C) - 0xE) >= 2U) || (var_s0_3 = 1, (M2C_FIELD(arg0, f32 *, 0x50) != M2C_FIELD(temp_s1, f32 *, 8)))) && ((temp_a0_4 = (u16) M2C_FIELD(temp_s1, s16 *, 0x3C), (M2C_FIELD(temp_s1, s16 *, 0x3C) == 5)) || (var_s0_3 = -1U, (((u32) (temp_a0_4 - 7) < 4U) != 0)))) {
                temp_v0_9 = fptosi(M2C_BITWISE(f32, temp_a0_4), M2C_FIELD(arg0, f32 *, 0x50));
                if (temp_v0_9 != 1) {
                    var_s0_3 = ((temp_v0_9 ^ 0x15) == 0) ? 1U : -1U;
                } else {
                    var_s0_3 = 0;
                }
            }
            if (var_s0_3 != -1U) {
                if (temp_s5 != 0) {
                    var_s0_3 = var_s0_3 + 2 + (temp_s5 * 2);
                }
                msSeOn3D((M2C_FIELD(arg0, u8 *, 0x17) != 0) ? 3 : 2, var_s0_3, 0x3C, temp_s1 + 0x50);
            }
            if (M2C_FIELD(temp_s1, s16 *, 0x3C) == 5) {
                temp_v0_10 = fptosi(M2C_FIELD(arg0, f32 *, 0x50));
                if (temp_v0_10 == 1) {
                    var_a0 = 8;
                    var_v0_3 = 9;
                    goto block_81;
                }
                if (temp_v0_10 != 0x15) {
                    var_a0_2 = -1;
                } else {
                    var_a0 = 9;
                    var_v0_3 = 8;
block_81:
                    var_a0_2 = (M2C_FIELD(temp_s4, s16 *, 0x21D6) != 0) ? var_v0_3 : var_a0;
                }
                if (var_a0_2 != -1) {
                    var_a4_2 = 0x60;
                    if (M2C_FIELD(temp_s4, f32 *, 0x2130) < 128.0f) {
                        var_a4_2 = 0x30;
                    }
                    switch (temp_s5) {              /* switch 3; irregular */
                    case 0:                         /* switch 3 */
                        effect_smoke(sp, 0xA6, 0x99, 0x86, var_a4_2, 0x42200000);
                        break;
                    case 3:                         /* switch 3 */
                        effect_sibuki(sp, 0x96, 0xA0, 0xB4, var_a4_2, 0x42200000);
                        break;
                    }
                }
            }
        }
    }
}
