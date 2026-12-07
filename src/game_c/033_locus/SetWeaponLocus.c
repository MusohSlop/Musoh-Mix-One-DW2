#include "frame_parity.h"
#include "033_locus.h"
#include "region.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */

/* Europe (PAL, 50 Hz): per-frame rates are x1.2. */
#if DW2_PAL
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define PAL_SCALE(x) (x)
#endif

/* Weapon trail update with native motion, attack, and trace records. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_SYNC() (0)
#define M2C_BREAK() (0)
#define M2C_TRAP_IF(cond) (0)
#define NULL 0
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the display model's offsets in its x86-64 layout (0x2250 a model, a weapon side 0xed0 from 0x3d0;
   include/008_mdlview.h, native-m64-run's brief); the 32-bit ones are the PS2's */
#define DM64(o32, o64) (__SIZEOF_POINTER__ == 8 ? (o64) : (o32))
#endif
void TraceVector(const float *, float [2][3][8], const float *, float);
void make_approx_func(float *, float *);           /* extern */
void set_locus_tex_on(void *, s32);              /* extern */
extern void *gDData;
extern signed char gHitPartID[];
typedef struct WeaponHit {
    float values[8];
} __attribute__((aligned(8))) WeaponHit;

typedef struct CharacterParam {
    WeaponHit hits[9];
    unsigned char tail[16];
} CharacterParam;

extern CharacterParam gCharaParam[39];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct WeaponMatrixPart { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char prefix[0x80];
    const float *matrix[2];
    unsigned char tail[0]; void *dw2_p88; unsigned char dw2_tail_8c[4];
} WeaponMatrixPart;
#else
typedef struct WeaponMatrixPart {
    unsigned char prefix[0x80];
    const float *matrix[2];
    unsigned char tail[8];
} WeaponMatrixPart;
#endif

typedef struct {
    u32 reserved;
    u16 flags;
    u8 reserved6[2];
    u8 mask;
    u8 reserved9[2];
    u8 end_frame;
} WeaponAttack;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float frame;
    u8 reserved4[28]; void *dw2_p20;
    const s32 *state;
    u8 reserved28[0]; void *dw2_p28;
    const WeaponAttack *attack;
    u8 reserved30[0]; void *dw2_p30[3];
    s16 motion;
} WeaponMotion;
#else
typedef struct {
    float frame;
    u8 reserved4[0x20];
    const s32 *state;
    u8 reserved28[4];
    const WeaponAttack *attack;
    u8 reserved30[12];
    s16 motion;
} WeaponMotion;
#endif

typedef struct WeaponTrace {
 float points[2][3][8], coefficients[2][3][4];
 Locus packet[2];
 int count;
} WeaponTrace;
static __inline__ void update_weapon_trace(WeaponTrace *trace, const float *shape,
                                         const float *matrix, float scale)
{
 int end, axis, sample;
 TraceVector(shape,trace->points,matrix,scale);
 if(!trace->count)
  for(end=0;end<2;end++)
   for(axis=0;axis<3;axis++)
    for(sample=1;sample<8;sample++)
     trace->points[end][axis][sample]=trace->points[end][axis][0];
 if(trace->count<8)trace->count++;
 for(end=0;end<2;end++)
  for(axis=0;axis<3;axis++)
   make_approx_func(trace->points[end][axis],trace->coefficients[end][axis]);
}

void SetWeaponLocus(void) {
    s32 sp0;
    void *sp4;
    s32 sp8;
    float var_f20;
    s32 temp_a3;
    s32 temp_v0_3;
    s32 var_a4;
    s32 var_s1;
    s32 var_v1;
    const WeaponMotion *temp_a0;
    void *temp_s3;
    const WeaponMotion *temp_s8;
    const WeaponAttack *temp_v0;
    void *temp_v0_2;
    void *var_s0;
    void *var_s5;

    var_v1 = 0;
    var_s5 = gDData;
    do {
        sp0 = var_v1 + 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        sp4 = var_s5 + DM64(0x21E0, 0x2250);
#else
        sp4 = var_s5 + 0x21E0;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (M2C_FIELD(var_s5, s8 *, DM64(0x26, 0x3e)) != 0) {
#else
        if (M2C_FIELD(var_s5, s8 *, 0x26) != 0) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            temp_s8 = M2C_FIELD(var_s5, const WeaponMotion **, DM64(0x18, 0x28));
#else
            temp_s8 = M2C_FIELD(var_s5, const WeaponMotion **, 0x18);
#endif
            var_a4 = 0;
            do {
            if (*temp_s8->state >= 0) {
                if (temp_s8->motion >= 0x80) {
                    const WeaponAttack *frame_attack = temp_s8->attack;
                    float limit = (f32)frame_attack->end_frame + PAL_SCALE(8.0f);
                    temp_v0 = frame_attack;
                    if (!(temp_s8->frame <= limit))
                        goto block_28;
                    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        const WeaponMotion *mask_motion = M2C_FIELD(var_s5, const WeaponMotion **, DM64(0x18, 0x28));
#else
                        const WeaponMotion *mask_motion = M2C_FIELD(var_s5, const WeaponMotion **, 0x18);
#endif
                        temp_a3 = ((s32)mask_motion->attack->mask >> (var_a4 * 4)) & 0xF;
                        temp_a0 = mask_motion;
                        if (!temp_a3)
                            goto block_28;
                    }
                    {
                        if (temp_a3 == 1) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            temp_v0_2 = (var_a4 * DM64(0xEC0, 0xED0)) + var_s5;
                            var_s1 = M2C_FIELD(temp_v0_2, s32 *, DM64(0x1268, 0x1290));
                            var_s0 = M2C_FIELD(temp_v0_2, void **, DM64(0x1260, 0x1280));
#else
                            temp_v0_2 = (var_a4 * 0xEC0) + var_s5;
                            var_s1 = M2C_FIELD(temp_v0_2, s32 *, 0x1268);
                            var_s0 = M2C_FIELD(temp_v0_2, void **, 0x1260);
#endif
                        } else {
                            int character = M2C_FIELD(M2C_FIELD(var_s5, void **, 8), u8 *, 0x26);
                            var_s1 = gHitPartID[temp_a3 - 1] + var_a4;
                            var_s0 = gCharaParam[character].hits[temp_a3 - 1].values;
                        }
                        sp8 = var_a4 + 1;
                        if (var_s0 != NULL) {
                            var_f20 = 1.0f;
                            if (temp_a0->attack->flags & 0x1000) {
                                var_f20 = 2.0f;
                            }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            temp_v0_3 = var_a4 * DM64(0xEC0, 0xED0);
#else
                            temp_v0_3 = var_a4 * 0xEC0;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            temp_s3 = (void *)(temp_v0_3 + (__INTPTR_TYPE__)var_s5);
#else
                            temp_s3 = (void *)(temp_v0_3 + (s32)var_s5);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            temp_s3 += DM64(0x3B0, 0x3D0);
                            set_locus_tex_on(var_s5 + (temp_v0_3 + DM64(0x3B0, 0x3D0)), ((u16) temp_v0->flags >> 3) & 1);
                            update_weapon_trace(temp_s3, var_s0,
                                                M2C_FIELD(var_s5, WeaponMatrixPart **, DM64(0xC, 0x10))[var_s1]
                                                    .matrix[DW2_FRAME_PARITY],
                                                var_f20);
#else
                            temp_s3 += 0x3B0;
                            set_locus_tex_on(var_s5 + (temp_v0_3 + 0x3B0), ((u16) temp_v0->flags >> 3) & 1);
                            update_weapon_trace(temp_s3, var_s0,
                                                M2C_FIELD(var_s5, WeaponMatrixPart **, 0xC)[var_s1]
                                                    .matrix[DW2_FRAME_PARITY],
                                                var_f20);
#endif
                        }
                    }
                } else {
                    goto block_29;
                }
            } else {
block_28:
block_29:
                sp8 = var_a4 + 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                M2C_FIELD((var_a4 * DM64(0xEC0, 0xED0) + var_s5), s32 *, DM64(0x1250, 0x1270)) = 0;
#else
                M2C_FIELD((var_a4 * 0xEC0 + var_s5), s32 *, 0x1250) = 0;
#endif
            }
            var_a4 = sp8;
            } while (var_a4 < 2);
        }
        var_v1 = sp0;
        var_s5 = sp4;
    } while (var_v1 < DISP_UNITS);
}
