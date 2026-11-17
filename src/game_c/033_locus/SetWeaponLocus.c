#include "033_locus.h"

/* Recovered TraceVector float ABI, table symbols, and history pointer strides.
 * Remaining model access and loop structure retain the decompiler draft. */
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

typedef struct WeaponMatrixPart {
    unsigned char prefix[0x80];
    const float *matrix[2];
    unsigned char tail[8];
} WeaponMatrixPart;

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
    s32 var_v1_2;
    void *temp_a0;
    void *temp_s3;
    void *temp_s8;
    void *temp_v0;
    void *temp_v0_2;
    void *var_s0;
    void *var_s5;

    var_v1 = 0;
    var_s5 = gDData;
    do {
        sp0 = var_v1 + 1;
        sp4 = var_s5 + 0x21E0;
        if (M2C_FIELD(var_s5, s8 *, 0x26) != 0) {
            temp_s8 = M2C_FIELD(var_s5, void **, 0x18);
            var_a4 = 0;
loop_3:
            if (*M2C_FIELD(temp_s8, s32 **, 0x24) >= 0) {
                var_v1_2 = var_a4 * 0xEC0;
                if (M2C_FIELD(temp_s8, s16 *, 0x3C) >= 0x80) {
                    temp_v0 = M2C_FIELD(temp_s8, void **, 0x2C);
                    if ((M2C_FIELD(temp_s8, f32 *, 0) <= ((f32) M2C_FIELD(temp_v0, u8 *, 0xB) + 8.0f)) && (temp_a0 = M2C_FIELD(var_s5, void **, 0x18), temp_a3 = ((s32) M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x2C), u8 *, 8) >> (var_a4 * 4)) & 0xF, (temp_a3 != 0))) {
                        if (temp_a3 == 1) {
                            temp_v0_2 = (var_a4 * 0xEC0) + var_s5;
                            var_s0 = M2C_FIELD(temp_v0_2, void **, 0x1260);
                            var_s1 = M2C_FIELD(temp_v0_2, s32 *, 0x1268);
                        } else {
                            int character = M2C_FIELD(M2C_FIELD(var_s5, void **, 8), u8 *, 0x26);
                            var_s1 = gHitPartID[temp_a3 - 1] + var_a4;
                            var_s0 = gCharaParam[character].hits[temp_a3 - 1].values;
                        }
                        sp8 = var_a4 + 1;
                        if (var_s0 != NULL) {
                            var_f20 = 1.0f;
                            if (M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x2C), u16 *, 4) & 0x1000) {
                                var_f20 = 2.0f;
                            }
                            temp_v0_3 = var_a4 * 0xEC0;
                            temp_s3 = temp_v0_3 + var_s5 + 0x3B0;
                            set_locus_tex_on(var_s5 + (temp_v0_3 + 0x3B0), ((u16) M2C_FIELD(temp_v0, u16 *, 4) >> 3) & 1);
                            update_weapon_trace(temp_s3, var_s0,
                                                M2C_FIELD(var_s5, WeaponMatrixPart **, 0xC)[var_s1]
                                                    .matrix[*(s32 *)0x70003FFC],
                                                var_f20);
                        }
                    } else {
                        goto block_28;
                    }
                } else {
                    goto block_29;
                }
            } else {
block_28:
                var_v1_2 = var_a4 * 0xEC0;
block_29:
                sp8 = var_a4 + 1;
                M2C_FIELD((var_v1_2 + var_s5), s32 *, 0x1250) = 0;
            }
            var_a4 = sp8;
            if (var_a4 < 2) {
                goto loop_3;
            }
        }
        var_v1 = sp0;
        var_s5 = sp4;
    } while (var_v1 < 0x1C);
}
