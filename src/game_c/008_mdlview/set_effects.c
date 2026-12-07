#include "frame_parity.h"
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* Effect dispatch draft with the original VU0 transform family restored. */
#include "004_view.h"
#include "region.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */
#if DW2_PAL
extern int fptosi(float) __attribute__((const));
/* EU: the rambu camera starts on the first 50 Hz frame (current / 1.2 == 1) */
#define RAMBU_FIRST_FRAME(f) (fptosi((f)->current / 1.2f) == 1)
#else
#define RAMBU_FIRST_FRAME(f) ((f)->current == 1.0f)
#endif
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the display model's fields this unit reads by offset, at their x86-64 places (include/008_mdlview.h;
   the weapon sides 0xed0 apart from 0x3d0); the 32-bit offsets are the PS2's. Its 0x0c and 0x26, which other
   objects share here, are given at their lines. */
#define DW2_EFX(o) (__SIZEOF_POINTER__ == 4 ? (o) : (o) == 0x18 ? 0x28 : (o) == 0x28 ? 0x40 : (o) == 0x29 ? 0x41 \
    : (o) == 0x2A ? 0x42 : (o) == 0x2B ? 0x43 : (o) == 0x1260 ? 0x1280 : (o) == 0x1264 ? 0x1288 \
    : (o) == 0x1268 ? 0x1290 : (o) == 0x2128 ? 0x2160 : (o))
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + DW2_EFX(offset)))
#else
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif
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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct EffectActor { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float current;
    unsigned char pad04[28]; void *dw2_p20;
    struct { int flags; } *entry;
    unsigned char pad28[0]; void *dw2_p28;
    EffectAnimation *animation;
    unsigned char pad30[0]; void *dw2_p30[3];
    short motion, next_motion;
    char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    ViewVec rotation;
    unsigned char pad50[112]; void *dw2_pc0[3]; unsigned char dw2_pad50_cc[4];
    char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float matrix[2][4][4];
    ViewVec pivot;
    unsigned char pad160[0x34];
    unsigned int controls;
    unsigned char pad198[20]; void *dw2_p1ac; unsigned char dw2_pad198_1b0[16];
    float wait;
} EffectActor;
#else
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
#endif

typedef struct EffectModelInfo {
    unsigned char prefix[0x17];
    unsigned char kind;
    unsigned char pad18[0x11];
    unsigned char effect_color;
} EffectModelInfo;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct EffectBone { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char prefix[0x80];
    float *matrix[2];
    unsigned char tail[0]; void *dw2_p88; unsigned char dw2_tail_8c[4];
} EffectBone;
#else
typedef struct EffectBone {
    unsigned char prefix[0x80];
    float *matrix[2];
    unsigned char tail[8];
} EffectBone;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the address in an integer as wide as a pointer, the matrix pointers by their size and offset (the
   same numbers on the 32-bit PC: int, 4 and 0x80) */
static __inline__ float *effect_bone_matrix(EffectBone *bones, int bone, int size)
{
    __INTPTR_TYPE__ t = bone * size;
    t += (__INTPTR_TYPE__)bones;
    t += DW2_FRAME_PARITY * (int)sizeof(float *);
    return *(float **)(t + (int)__builtin_offsetof(EffectBone, matrix));
}
#else
static __inline__ float *effect_bone_matrix(EffectBone *bones, int bone, int size)
{
    int t = bone * size;
    t += (int)bones;
    t += DW2_FRAME_PARITY * 4;
    return *(float **)(t + 0x80);
}
#endif
void set_effects(void) {
    float sp[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float *matrix;
#if DW2_REGION >= DW2_REGION_EU
    s32 sp24; /* EU: the loop counter takes the first spill slot (32) */
    s8 *sp20;
#else
    s8 *sp20;
    s32 sp24;
#endif
    int enable_rambu_camera;
    f32 temp_f0;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_a3;
    EffectModelInfo *rambu_model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __INTPTR_TYPE__ var_a1;   /* (PC: the unit pointer, pointer-sized) */
#else
    s32 var_a1;
#endif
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
    s8 *mb;
    s32 bone_size;

    bone_size = sizeof(EffectBone);
    var_v1 = 0;
    var_s1 = gDData;
    do {
        sp24 = var_v1 + 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        sp20 = var_s1 + (__SIZEOF_POINTER__ == 8 ? 0x2250 : 0x21E0);
#else
        sp20 = var_s1 + 0x21E0;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (M2C_FIELD(var_s1, s8 *, (__SIZEOF_POINTER__ == 8 ? 0x3e : 0x26)) != 0) {
#else
        if (M2C_FIELD(var_s1, s8 *, 0x26) != 0) {
#endif
            frame = M2C_FIELD(var_s1, EffectActor **, 0x18);
            if (frame->motion >= 0x80) {
                var_s4 = 0;
                do {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    var_s3 = var_s1 + (__SIZEOF_POINTER__ == 8 ? 0x42 : 0x2A) + var_s4;
#else
                    var_s3 = var_s1 + 0x2A + var_s4;
#endif
                    temp_a3 = ((s32) M2C_FIELD(var_s1, EffectActor **, 0x18)->animation->effect_parts >> (var_s4 * 4)) & 0xF;
                    if (temp_a3 != 0) {
                        if (temp_a3 == 1) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            temp_v0 = (var_s4 * (__SIZEOF_POINTER__ == 8 ? 0xED0 : 0xEC0)) + var_s1;
#else
                            temp_v0 = (var_s4 * 0xEC0) + var_s1;
#endif
                            var_v1_2 = M2C_FIELD(temp_v0, s32 *, 0x1268);
                            var_a0 = M2C_FIELD(temp_v0, void **, 0x1260);
                        } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            var_a1 = M2C_FIELD(var_s1, __INTPTR_TYPE__ *, 8);
#else
                            var_a1 = M2C_FIELD(var_s1, s32 *, 8);
#endif
                            var_v1_2 = gHitPartID[temp_a3 - 1] + var_s4;
                            mb = (s8 *)((M2C_FIELD(var_a1, u8 *, 0x26) * 0x130) + (gMotionModelID + 0x48));
                            var_a0 = mb + (temp_a3 << 5);
                        }
                        if (var_a0 != NULL) {
                            sp[0] = M2C_FIELD(var_a0, float *, 0) + M2C_FIELD(var_a0, float *, 12) * 0.5f;
                            sp[1] = 0.0f;
                            sp[2] = 0.0f;
                            sp[3] = 1.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, (__SIZEOF_POINTER__ == 8 ? 0x10 : 0xC)), var_v1_2, bone_size);
#else
                            matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), var_v1_2, bone_size);
#endif
                            ee_vu0_apply_matrix(sp, matrix, sp);
                            action = frame->animation;
                            temp_s0 = (s8 *)(matrix + 12);
                            temp_v1 = action->flags;
                            if ((temp_v1 & 1) && !(temp_v1 & 0x4000)) {
                                if (((f32) action->particle_start_frame <= frame->current) && (frame->current <= (f32) action->particle_end_frame)) {
                                    effect_charge_part(sp);
                                } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                                    if ((u8) M2C_FIELD(M2C_FIELD(var_s1, __INTPTR_TYPE__ *, 8), u8 *, 0x17) < 4U && *var_s3 == -1) {
#else
                                    if ((u8) M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) < 4U && *var_s3 == -1) {
#endif
                                        *var_s3 = init_converge_id();
                                    } else if (frame->current < (f32) frame->animation->particle_start_frame) {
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
                } while (var_s4 < 2);
            } else {
                M2C_FIELD(var_s1, s8 *, 0x2A) = -1;
                M2C_FIELD(var_s1, s8 *, 0x2B) = -1;
            }
            if (frame->motion == 0x7B || frame->motion == 0x7C) {
                temp_a0_3 = M2C_FIELD(var_s1, s8 *, 0x29);
                if (temp_a0_3 == -1) {
                    M2C_FIELD(var_s1, s8 *, 0x29) = init_converge_id();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (M2C_FIELD(M2C_FIELD(var_s1, __INTPTR_TYPE__ *, 8), u8 *, 0x17) == 0) {
#else
                    if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
#endif
                        SetVibration(1, 0x14, 0x60);
                        SetVibration(0, 0xA, 1);
                    }
                } else {
                    effect_charge_converge_slow(temp_a0_3, &frame->pivot);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (M2C_FIELD(M2C_FIELD(var_s1, __INTPTR_TYPE__ *, 8), u8 *, 0x17) == 0) {
#else
                    if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
#endif
                        SetVibration(0, 0x28, 0x40);
                    }
                }
            } else {
                M2C_FIELD(var_s1, s8 *, 0x29) = -1;
                if (frame->wait == 0.0f && (frame->motion == 0x8D || frame->motion == 0x99) && RAMBU_FIRST_FRAME(frame)) {
                    enable_rambu_camera = 0;
                    if (!(frame->controls & 0x4000) || !(frame->entry->flags & 0x08000000)) {
                        enable_rambu_camera = 1;
                    }
                    rambu_model = M2C_FIELD(var_s1, EffectModelInfo **, 8);
                    /* NO MUSOU PAUSE (0x20fbb8): the player's Musou starts as the computer's does */
                    if (MOD_PICK(NO_MUSOU_PAUSE, rambu_model->kind == 0, 0)) {
                        if (SetViewOfRambu_Spot(&frame->pivot, &frame->rotation, enable_rambu_camera) != 0) {
                            gGameModeSet |= 0x400;
                        } else {
                            gGameModeSet |= 0x1000;
                            SetVibration(1, 0x28, 0xFF);
                            SetVibration(0, 0x3C, 1);
                        }
                        effect_rambu_color(&frame->pivot, M2C_FIELD(var_s1, EffectModelInfo **, 8)->effect_color);
                    } else {
                        effect_rambu_color(&frame->pivot, rambu_model->effect_color);
                    }
                } else if (frame->motion == 0x6C && !(rand() & 0xF)) {
                    {
                        if (M2C_FIELD(var_s1, s32 *, 0x1264))
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, (__SIZEOF_POINTER__ == 8 ? 0x10 : 0xC)), M2C_FIELD(var_s1, s32 *, 0x1268), bone_size);
#else
                            matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), M2C_FIELD(var_s1, s32 *, 0x1268), bone_size);
#endif
                        else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, (__SIZEOF_POINTER__ == 8 ? 0x10 : 0xC)), M2C_FIELD(var_s1, s32 *, 0x2128), bone_size);
#else
                            matrix = effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), M2C_FIELD(var_s1, s32 *, 0x2128), bone_size);
#endif
                        sp[0] = 30.0f;
                        sp[1] = 0.0f;
                        sp[2] = 0.0f;
                        sp[3] = 1.0f;
                        ee_vu0_apply_matrix(sp, matrix, sp);
                        direction[0] = 0;
                        direction[1] = 0;
                        direction[2] = 1.0f;
                        direction[3] = 1.0f;
                        ee_vu0_apply_matrix(direction, frame->matrix[DW2_FRAME_PARITY], direction);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        if (M2C_FIELD(M2C_FIELD(var_s1, __INTPTR_TYPE__ *, 8), u8 *, 0x17) == 0) {
#else
                        if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
#endif
                            effect_tsubazeri_part(sp, direction);
                        } else {
                            effect_tsubazeri_part_light(sp, direction);
                        }
                    }
                } else if (frame->motion == 0x33) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    effect_piyo(effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, (__SIZEOF_POINTER__ == 8 ? 0x10 : 0xC)), 11, sizeof(EffectBone)) + 12);
#else
                    effect_piyo(effect_bone_matrix(M2C_FIELD(var_s1, EffectBone **, 0xC), 11, sizeof(EffectBone)) + 12);
#endif
                }
            }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (M2C_FIELD(M2C_FIELD(var_s1, __INTPTR_TYPE__ *, 8), u8 *, 0x17) == 0) {
#else
            if (M2C_FIELD(M2C_FIELD(var_s1, s32 *, 8), u8 *, 0x17) == 0) {
#endif
                if (frame->next_motion == 0x4B) {
                    if (M2C_FIELD(var_s1, s8 *, 0x28) == -1) {
                        M2C_FIELD(var_s1, s8 *, 0x28) = init_converge_id();
                    } else {
                        GetViewAtp(sp);
                        temp_a0_6 = M2C_FIELD(var_s1, s8 *, 0x28);
                        if (temp_a0_6 != -1) {
                            effect_charge_converge_bow(temp_a0_6, sp);
                        }
                        effect_charge(sp);
                    }
                } else {
                    M2C_FIELD(var_s1, s8 *, 0x28) = -1;
                }
            }
        }
        var_v1 = sp24;
        var_s1 = sp20;
    } while (var_v1 < DISP_UNITS);
}
