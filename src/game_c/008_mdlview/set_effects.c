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
M2C_UNK GetViewAtp();                         /* extern */
M2C_UNK SetVibration();    /* extern */
s32 SetViewOfRambu_Spot();   /* extern */
M2C_UNK effect_charge();                      /* extern */
M2C_UNK effect_charge_converge();         /* extern */
M2C_UNK effect_charge_converge_bow();     /* extern */
M2C_UNK effect_charge_converge_slow();    /* extern */
M2C_UNK effect_charge_part();         /* extern */
M2C_UNK effect_piyo();                           /* extern */
M2C_UNK effect_rambu_color();    /* extern */
M2C_UNK effect_rambu_part();                  /* extern */
M2C_UNK effect_tsubazeri_part();       /* extern */
M2C_UNK effect_tsubazeri_part_light(); /* extern */
u32 fptoui();                           /* extern */
s8 init_converge_id();                /* extern */
s32 rand();                                      /* extern */
extern void *gDData;
extern s32 gGameModeSet;
extern M2C_UNK gHitPartID;
extern M2C_UNK gMotionModelID;

void set_effects(void) {
    s32 sp10;
    s32 sp14;
    f32 sp18;
    f32 sp1C;
    s8 *sp20;
    s32 sp24;
    M2C_UNK var_a2;
    f32 temp_f0;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_a3;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_s4;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s8 *var_s3;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_a0_6;
    u16 temp_a0_4;
    u16 temp_v1;
    s8 *temp_a0;
    s8 *temp_a0_5;
    s8 *temp_s0;
    s8 *temp_s0_2;
    s8 *temp_s2;
    s8 *temp_v0;
    s8 *var_a0;
    s8 *var_s1;

    var_v1 = 0;
    var_s1 = gDData;
    do {
        sp24 = var_v1 + 1;
        sp20 = var_s1 + 0x21E0;
        if (M2C_FIELD(var_s1, s8 *, 0x26) != 0) {
            temp_s2 = M2C_FIELD(var_s1, void **, 0x18);
            if (M2C_FIELD(temp_s2, s16 *, 0x3C) < 0x80) {
                M2C_FIELD(var_s1, s8 *, 0x2A) = -1;
                M2C_FIELD(var_s1, s8 *, 0x2B) = -1;
            } else {
                var_s4 = 0;
                var_s3 = var_s1 + 0x2A;
                do {
                    var_a1 = var_s4 * 4;
                    temp_a3 = ((s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s1, void **, 0x18), void **, 0x2C), u8 *, 8) >> var_a1) & 0xF;
                    if (temp_a3 != 0) {
                        if (temp_a3 != 1) {
                            var_a1 = M2C_FIELD(var_s1, s32 *, 8);
                            var_v1_2 = M2C_FIELD((temp_a3 + &gHitPartID), s8 *, -1) + var_s4;
                            var_a0 = (M2C_FIELD(var_a1, u8 *, 0x26) * 0x130) + (&gMotionModelID + 0x48) + (temp_a3 << 5);
                        } else {
                            temp_v0 = (var_s4 * 0xEC0) + var_s1;
                            var_a0 = M2C_FIELD(temp_v0, void **, 0x1260);
                            var_v1_2 = M2C_FIELD(temp_v0, s32 *, 0x1268);
                        }
                        if (var_a0 != NULL) {
                            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v1) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf5, 0x10($v1) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf6, 0x20($v1) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf7, 0x30($v1) */);
                            M2C_ERROR(/* unknown instruction: lqc2 $vf8, ($sp) */);
                            M2C_ERROR(/* unknown instruction: vmulax.xyzw $accxyzw, $vf4xyzw, $vf8x */);
                            M2C_ERROR(/* unknown instruction: vmadday.xyzw $accxyzw, $vf5xyzw, $vf8y */);
                            M2C_ERROR(/* unknown instruction: vmaddaz.xyzw $accxyzw, $vf6xyzw, $vf8z */);
                            M2C_ERROR(/* unknown instruction: vmaddw.xyzw $vf12xyzw, $vf7xyzw, $vf8w */);
                            M2C_ERROR(/* unknown instruction: sqc2 $vf12, ($sp) */);
                            temp_a0 = M2C_FIELD(temp_s2, void **, 0x2C);
                            temp_s0 = M2C_FIELD(((var_v1_2 * 0x90) + M2C_FIELD(var_s1, s32 *, 0xC) + (*(s32 *)0x70003FFC * 4)), s32 *, 0x80) + 0x30;
                            temp_v1 = M2C_FIELD(temp_a0, u16 *, 4);
                            if ((temp_v1 & 1) && !(temp_v1 & 0x4000)) {
                                temp_f0 = M2C_FIELD(temp_s2, f32 *, 0);
                                if (((f32) M2C_FIELD(temp_a0, u8 *, 0x18) <= temp_f0) && (temp_f0 <= (f32) M2C_FIELD(temp_a0, u8 *, 0xB))) {
                                    effect_charge_part(sp, (void *) var_a1);
                                } else {
                                    if ((u8) M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) >= 4U) {
                                        goto block_25;
                                    }
                                    if (*var_s3 != -1) {
block_25:
                                        if (temp_f0 < (f32) M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x2C), u8 *, 0x18)) {
                                            temp_a0_2 = *var_s3;
                                            if (temp_a0_2 != -1) {
                                                effect_charge_converge(temp_a0_2, temp_s0);
                                            }
                                            effect_charge(temp_s0);
                                        }
                                    } else {
                                        *var_s3 = init_converge_id(temp_a0, (void *) var_a1);
                                    }
                                }
                            } else {
                                *var_s3 = -1;
                            }
                            temp_s0_2 = M2C_FIELD(temp_s2, void **, 0x2C);
                            if (M2C_FIELD(temp_s0_2, u16 *, 4) & 8) {
                                temp_v1_2 = M2C_FIELD(temp_s2, s16 *, 0x3C);
                                if ((temp_v1_2 != 0x8D) && (temp_v1_2 != 0x99) && ((u8) M2C_FIELD(temp_s0_2, u8 *, 0xB) >= fptoui(0x8D, M2C_FIELD(temp_s2, f32 *, 0)))) {
                                    effect_rambu_part(sp);
                                }
                            }
                        }
                    }
                    var_s4 += 1;
                    var_s3 += 1;
                } while (var_s4 < 2);
            }
            if ((u32) ((u16) M2C_FIELD(temp_s2, s16 *, 0x3C) - 0x7B) < 2U) {
                temp_a0_3 = M2C_FIELD(var_s1, s8 *, 0x29);
                if (temp_a0_3 == -1) {
                    M2C_FIELD(var_s1, s8 *, 0x29) = init_converge_id((void *) temp_a0_3);
                    var_v1 = sp24;
                    if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                        SetVibration(1, 0x14, 0x60);
                        SetVibration(0, 0xA, 1);
                        goto block_75;
                    }
                } else {
                    effect_charge_converge_slow(temp_a0_3, temp_s2 + 0x150);
                    var_v1 = sp24;
                    if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                        SetVibration(0, 0x28, 0x40);
                        goto block_75;
                    }
                }
            } else {
                M2C_FIELD(var_s1, s8 *, 0x29) = -1;
                if (M2C_FIELD(temp_s2, f32 *, 0x1C0) == 0.0f) {
                    temp_v1_3 = M2C_FIELD(temp_s2, s16 *, 0x3C);
                    temp_a0_4 = (u16) M2C_FIELD(temp_s2, s16 *, 0x3C);
                    if (((temp_v1_3 == 0x8D) || (var_v0 = temp_a0_4 << 0x10, (temp_v1_3 == 0x99))) && (var_v0 = temp_a0_4 << 0x10, (M2C_FIELD(temp_s2, f32 *, 0) == 1.0f))) {
                        var_a2 = 0;
                        if (!(M2C_FIELD(temp_s2, s32 *, 0x194) & 0x4000) || !(*M2C_FIELD(temp_s2, s32 **, 0x24) & 0x08000000)) {
                            var_a2 = 1;
                        }
                        temp_v1_4 = M2C_FIELD(var_s1, s32 *, 8);
                        if (M2C_FIELD(temp_v1_4, u8 *, 0x17) != 0) {
                            effect_rambu_color(temp_s2 + 0x150, M2C_FIELD(temp_v1_4, u8 *, 0x29), var_a2);
                        } else {
                            temp_a0_5 = temp_s2 + 0x150;
                            if (SetViewOfRambu_Spot(temp_a0_5, temp_s2 + 0x40, var_a2) != 0) {
                                gGameModeSet |= 0x400;
                            } else {
                                gGameModeSet |= 0x1000;
                                SetVibration(1, 0x28, 0xFF);
                                SetVibration(0, 0x3C, 1);
                            }
                            effect_rambu_color(temp_a0_5, M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x29));
                        }
                    } else {
                        goto block_60;
                    }
                } else {
                    var_v0 = (u16) M2C_FIELD(temp_s2, s16 *, 0x3C) << 0x10;
block_60:
                    if ((var_v0 >> 0x10) != 0x6C) {
                        goto block_73;
                    }
                    if (rand((u16) M2C_FIELD(temp_s2, s16 *, 0x3C)) & 0xF) {
block_73:
                        if (M2C_FIELD(temp_s2, s16 *, 0x3C) == 0x33) {
                            effect_piyo(M2C_FIELD((M2C_FIELD(var_s1, s32 *, 0xC) + (*(s32 *)0x70003FFC * 4)), s32 *, 0x6B0) + 0x30);
                        }
                    } else {
                        if (M2C_FIELD(var_s1, s32 *, 0x1264) == 0) {

                        }
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v1) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, 0x10($v1) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf6, 0x20($v1) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf7, 0x30($v1) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf8, ($sp) */);
                        M2C_ERROR(/* unknown instruction: vmulax.xyzw $accxyzw, $vf4xyzw, $vf8x */);
                        M2C_ERROR(/* unknown instruction: vmadday.xyzw $accxyzw, $vf5xyzw, $vf8y */);
                        M2C_ERROR(/* unknown instruction: vmaddaz.xyzw $accxyzw, $vf6xyzw, $vf8z */);
                        M2C_ERROR(/* unknown instruction: vmaddw.xyzw $vf12xyzw, $vf7xyzw, $vf8w */);
                        M2C_ERROR(/* unknown instruction: sqc2 $vf12, ($sp) */);
                        sp10 = 0;
                        sp14 = 0;
                        sp18 = 1.0f;
                        sp1C = 1.0f;
                        M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf5, 0x10($v0) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf6, 0x20($v0) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf7, 0x30($v0) */);
                        M2C_ERROR(/* unknown instruction: lqc2 $vf8, ($a1) */);
                        M2C_ERROR(/* unknown instruction: vmulax.xyzw $accxyzw, $vf4xyzw, $vf8x */);
                        M2C_ERROR(/* unknown instruction: vmadday.xyzw $accxyzw, $vf5xyzw, $vf8y */);
                        M2C_ERROR(/* unknown instruction: vmaddaz.xyzw $accxyzw, $vf6xyzw, $vf8z */);
                        M2C_ERROR(/* unknown instruction: vmaddw.xyzw $vf12xyzw, $vf7xyzw, $vf8w */);
                        M2C_ERROR(/* unknown instruction: sqc2 $vf12, ($a1) */);
                        if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                            effect_tsubazeri_part(sp, &sp10);
                        } else {
                            effect_tsubazeri_part_light(sp, &sp10);
                        }
                    }
                }
block_75:
                var_v1 = sp24;
                if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                    if (M2C_FIELD(temp_s2, s16 *, 0x3E) != 0x4B) {
                        M2C_FIELD(var_s1, s8 *, 0x28) = -1;
                    } else if (M2C_FIELD(var_s1, s8 *, 0x28) == -1) {
                        M2C_FIELD(var_s1, s8 *, 0x28) = init_converge_id();
                    } else {
                        GetViewAtp(sp);
                        temp_a0_6 = M2C_FIELD(var_s1, s8 *, 0x28);
                        if (temp_a0_6 != -1) {
                            effect_charge_converge_bow(temp_a0_6, sp);
                        }
                        effect_charge(sp);
                    }
                    goto block_84;
                }
            }
        } else {
block_84:
            var_v1 = sp24;
        }
        var_s1 = sp20;
    } while (var_v1 < 0x1C);
}
