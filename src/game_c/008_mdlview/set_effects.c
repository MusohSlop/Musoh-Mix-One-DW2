/* Effect dispatch draft with the original VU0 transform family restored. */
#include "ee_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define NULL 0
#define M2C_UNK s32
typedef long long s128;

#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
void GetViewAtp(void *);
void SetVibration(int, int, int);
int SetViewOfRambu_Spot(void *, void *, int);
void effect_charge(void *);
void effect_charge_converge(int, void *);
void effect_charge_converge_bow(int, void *);
void effect_charge_converge_slow(int, void *);
void effect_charge_part(void *);
void effect_piyo(void *);
void effect_rambu_color(void *, int);
void effect_rambu_part(void *);
void effect_tsubazeri_part(void *, void *);
void effect_tsubazeri_part_light(void *, void *);
int init_converge_id(void);
int rand(void);
unsigned int fptoui(float);
extern void *gDData;
extern s32 gGameModeSet;
extern signed char gHitPartID[];
extern char gMotionModelID[];

typedef struct EffectBone {
    unsigned char prefix[0x80];
    float *matrix[2];
    unsigned char tail[8];
} EffectBone;

static __inline__ float *effect_bone_matrix(EffectBone *bones, int bone)
{
    return bones[bone].matrix[*(int *)0x70003FFC];
}

void set_effects(void) {
    float sp[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float *matrix;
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
            if (M2C_FIELD(temp_s2, s16 *, 0x3C) >= 0x80) {
                var_s4 = 0;
                var_s3 = var_s1 + 0x2A;
                do {
                    var_a1 = var_s4 * 4;
                    temp_a3 = ((s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s1, void **, 0x18), void **, 0x2C), u8 *, 8) >> var_a1) & 0xF;
                    if (temp_a3 != 0) {
                        if (temp_a3 == 1) {
                            temp_v0 = (var_s4 * 0xEC0) + var_s1;
                            var_a0 = M2C_FIELD(temp_v0, void **, 0x1260);
                            var_v1_2 = M2C_FIELD(temp_v0, s32 *, 0x1268);
                        } else {
                            var_a1 = M2C_FIELD(var_s1, s32 *, 8);
                            var_v1_2 = M2C_FIELD((temp_a3 + gHitPartID), s8 *, -1) + var_s4;
                            var_a0 = (M2C_FIELD(var_a1, u8 *, 0x26) * 0x130) + (gMotionModelID + 0x48) + (temp_a3 << 5);
                        }
                        if (var_a0 != NULL) {
                            sp[0] = M2C_FIELD(var_a0, float *, 0) + M2C_FIELD(var_a0, float *, 12) * 0.5f;
                            sp[1] = 0.0f;
                            sp[2] = 0.0f;
                            sp[3] = 1.0f;
                            matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), var_v1_2);
                            ee_vu0_apply_matrix(sp, matrix, sp);
                            temp_a0 = M2C_FIELD(temp_s2, void **, 0x2C);
                            temp_s0 = (s8 *)(matrix + 12);
                            temp_v1 = M2C_FIELD(temp_a0, u16 *, 4);
                            if ((temp_v1 & 1) && !(temp_v1 & 0x4000)) {
                                temp_f0 = M2C_FIELD(temp_s2, f32 *, 0);
                                if (((f32) M2C_FIELD(temp_a0, u8 *, 0x18) <= temp_f0) && (temp_f0 <= (f32) M2C_FIELD(temp_a0, u8 *, 0xB))) {
                                    effect_charge_part(sp);
                                } else {
                                    if ((u8) M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) < 4U && *var_s3 == -1) {
                                        *var_s3 = init_converge_id();
                                    } else if (temp_f0 < (f32) M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x2C), u8 *, 0x18)) {
                                        temp_a0_2 = *var_s3;
                                        if (temp_a0_2 != -1) {
                                            effect_charge_converge(temp_a0_2, temp_s0);
                                        }
                                        effect_charge(temp_s0);
                                    }
                                }
                            } else {
                                *var_s3 = -1;
                            }
                            temp_s0_2 = M2C_FIELD(temp_s2, void **, 0x2C);
                            if (M2C_FIELD(temp_s0_2, u16 *, 4) & 8) {
                                temp_v1_2 = M2C_FIELD(temp_s2, s16 *, 0x3C);
                                if ((temp_v1_2 != 0x8D) && (temp_v1_2 != 0x99) && (fptoui(M2C_FIELD(temp_s2, f32 *, 0)) <= (u8) M2C_FIELD(temp_s0_2, u8 *, 0xB))) {
                                    effect_rambu_part(sp);
                                }
                            }
                        }
                    }
                    var_s4 += 1;
                    var_s3 += 1;
                } while (var_s4 < 2);
            } else {
                M2C_FIELD(var_s1, s8 *, 0x2A) = -1;
                M2C_FIELD(var_s1, s8 *, 0x2B) = -1;
            }
            if ((u32) ((u16) M2C_FIELD(temp_s2, s16 *, 0x3C) - 0x7B) < 2U) {
                temp_a0_3 = M2C_FIELD(var_s1, s8 *, 0x29);
                if (temp_a0_3 == -1) {
                    M2C_FIELD(var_s1, s8 *, 0x29) = init_converge_id();
                    if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                        SetVibration(1, 0x14, 0x60);
                        SetVibration(0, 0xA, 1);
                        goto block_75;
                    }
                } else {
                    effect_charge_converge_slow(temp_a0_3, temp_s2 + 0x150);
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
                        if (M2C_FIELD(temp_v1_4, u8 *, 0x17) == 0) {
                            temp_a0_5 = temp_s2 + 0x150;
                            if (SetViewOfRambu_Spot(temp_a0_5, temp_s2 + 0x40, var_a2) != 0) {
                                gGameModeSet |= 0x400;
                            } else {
                                gGameModeSet |= 0x1000;
                                SetVibration(1, 0x28, 0xFF);
                                SetVibration(0, 0x3C, 1);
                            }
                            effect_rambu_color(temp_a0_5, M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x29));
                        } else {
                            effect_rambu_color(temp_s2 + 0x150, M2C_FIELD(temp_v1_4, u8 *, 0x29));
                        }
                    } else {
                        goto block_60;
                    }
                } else {
                    var_v0 = (u16) M2C_FIELD(temp_s2, s16 *, 0x3C) << 0x10;
block_60:
                    if ((var_v0 >> 0x10) == 0x6C && !(rand() & 0xF)) {
                        var_v1_2 = M2C_FIELD(var_s1, s32 *, 0x1264) ? M2C_FIELD(var_s1, s32 *, 0x1268) : M2C_FIELD(var_s1, s32 *, 0x2128);
                        matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), var_v1_2);
                        sp[0] = 30.0f;
                        sp[1] = 0.0f;
                        sp[2] = 0.0f;
                        sp[3] = 1.0f;
                        ee_vu0_apply_matrix(sp, matrix, sp);
                        direction[0] = 0;
                        direction[1] = 0;
                        direction[2] = 1.0f;
                        direction[3] = 1.0f;
                        ee_vu0_apply_matrix(direction, temp_s2 + 0xD0 + (*(s32 *)0x70003FFC * 64), direction);
                        if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                            effect_tsubazeri_part(sp, direction);
                        } else {
                            effect_tsubazeri_part_light(sp, direction);
                        }
                    } else {
                        if (M2C_FIELD(temp_s2, s16 *, 0x3C) == 0x33) {
                            effect_piyo(effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), 11) + 12);
                        }
                    }
                }
block_75:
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
        }
        var_v1 = sp24;
        var_s1 = sp20;
    } while (var_v1 < 0x1C);
}
