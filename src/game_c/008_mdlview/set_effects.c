/* Effect dispatch draft with the original VU0 transform family restored. */
#include "004_view.h"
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
int SetViewOfRambu_Spot(const ViewVec *, const ViewVec *, int);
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

typedef struct EffectAnimation {
    unsigned char prefix[4];
    unsigned short flags;
    unsigned char pad06[2];
    unsigned char effect_parts;
    unsigned char pad09[2];
    unsigned char particle_end_frame;
    unsigned char pad0c[12];
    unsigned char particle_start_frame;
} EffectAnimation;

typedef struct EffectActor {
    float current;
    unsigned char pad04[0x20];
    struct { int flags; } *entry;
    unsigned char pad28[4];
    EffectAnimation *animation;
    unsigned char pad30[12];
    short motion, next_motion;
    ViewVec rotation;
    unsigned char pad50[0x80];
    float matrix[2][4][4];
    ViewVec pivot;
    unsigned char pad160[0x34];
    unsigned int controls;
    unsigned char pad198[0x28];
    float wait;
} EffectActor;

typedef struct EffectModelInfo {
    unsigned char prefix[0x17];
    unsigned char kind;
    unsigned char pad18[0x11];
    unsigned char effect_color;
} EffectModelInfo;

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
    int enable_rambu_camera;
    f32 temp_f0;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_a3;
    EffectModelInfo *rambu_model;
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
    EffectAnimation *action;
    ViewVec *effect_origin;
    s8 *temp_s0;
    EffectAnimation *particle_action;
    EffectActor *frame;
    s8 *temp_v0;
    s8 *var_a0;
    s8 *var_s1;

    var_v1 = 0;
    var_s1 = gDData;
    do {
        sp24 = var_v1 + 1;
        sp20 = var_s1 + 0x21E0;
        if (M2C_FIELD(var_s1, s8 *, 0x26) != 0) {
            frame = M2C_FIELD(var_s1, EffectActor **, 0x18);
            if (frame->motion >= 0x80) {
                var_s4 = 0;
                var_s3 = var_s1 + 0x2A;
                do {
                    var_a1 = var_s4 * 4;
                    temp_a3 = ((s32) M2C_FIELD(var_s1, EffectActor **, 0x18)->animation->effect_parts >> var_a1) & 0xF;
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
                            action = frame->animation;
                            temp_s0 = (s8 *)(matrix + 12);
                            temp_v1 = action->flags;
                            if ((temp_v1 & 1) && !(temp_v1 & 0x4000)) {
                                temp_f0 = frame->current;
                                if (((f32) action->particle_start_frame <= temp_f0) && (temp_f0 <= (f32) action->particle_end_frame)) {
                                    effect_charge_part(sp);
                                } else {
                                    if ((u8) M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) < 4U && *var_s3 == -1) {
                                        *var_s3 = init_converge_id();
                                    } else if (temp_f0 < (f32) frame->animation->particle_start_frame) {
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
                            particle_action = frame->animation;
                            if (particle_action->flags & 8) {
                                temp_v1_2 = frame->motion;
                                if ((temp_v1_2 != 0x8D) && (temp_v1_2 != 0x99) && (fptoui(frame->current) <= (u8) particle_action->particle_end_frame)) {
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
            if ((u32) ((u16) frame->motion - 0x7B) < 2U) {
                temp_a0_3 = M2C_FIELD(var_s1, s8 *, 0x29);
                if (temp_a0_3 == -1) {
                    M2C_FIELD(var_s1, s8 *, 0x29) = init_converge_id();
                    if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                        SetVibration(1, 0x14, 0x60);
                        SetVibration(0, 0xA, 1);
                        goto block_75;
                    }
                } else {
                    effect_charge_converge_slow(temp_a0_3, &frame->pivot);
                    if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                        SetVibration(0, 0x28, 0x40);
                        goto block_75;
                    }
                }
            } else {
                M2C_FIELD(var_s1, s8 *, 0x29) = -1;
                if (frame->wait == 0.0f) {
                    temp_v1_3 = frame->motion;
                    temp_a0_4 = (u16) frame->motion;
                    if (((temp_v1_3 == 0x8D) || (var_v0 = (u32)temp_a0_4 << 0x10, (temp_v1_3 == 0x99))) && (var_v0 = (u32)temp_a0_4 << 0x10, (frame->current == 1.0f))) {
                        enable_rambu_camera = 0;
                        if (!(frame->controls & 0x4000) || !(frame->entry->flags & 0x08000000)) {
                            enable_rambu_camera = 1;
                        }
                        rambu_model = M2C_FIELD(var_s1, EffectModelInfo **, 8);
                        if (rambu_model->kind == 0) {
                            effect_origin = &frame->pivot;
                            if (SetViewOfRambu_Spot(effect_origin, &frame->rotation, enable_rambu_camera) != 0) {
                                gGameModeSet |= 0x400;
                            } else {
                                gGameModeSet |= 0x1000;
                                SetVibration(1, 0x28, 0xFF);
                                SetVibration(0, 0x3C, 1);
                            }
                            effect_rambu_color(effect_origin, M2C_FIELD(var_s1, EffectModelInfo **, 8)->effect_color);
                        } else {
                            effect_rambu_color(&frame->pivot, rambu_model->effect_color);
                        }
                    } else {
                        goto block_60;
                    }
                } else {
                    var_v0 = (u32)(u16)frame->motion << 0x10;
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
                        ee_vu0_apply_matrix(direction, frame->matrix[*(s32 *)0x70003FFC], direction);
                        if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                            effect_tsubazeri_part(sp, direction);
                        } else {
                            effect_tsubazeri_part_light(sp, direction);
                        }
                    } else {
                        if (frame->motion == 0x33) {
                            effect_piyo(effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), 11) + 12);
                        }
                    }
                }
block_75:
                if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
                    if (frame->next_motion != 0x4B) {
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
