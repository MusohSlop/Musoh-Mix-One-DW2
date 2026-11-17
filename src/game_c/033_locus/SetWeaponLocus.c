/* Recovered TraceVector float ABI, table symbols, and history pointer strides.
 * Remaining model access and loop structure retain the decompiler draft. */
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
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
void TraceVector(const float *, void *, const float *, float);  /* extern */
M2C_UNK make_approx_func(void *, void *);           /* extern */
M2C_UNK set_locus_tex_on(void *, s32);              /* extern */
extern void *gDData;
extern signed char gHitPartID[];
extern char gCharaParam[];

void SetWeaponLocus(void) {
    s32 sp0;
    void *sp4;
    s32 sp8;
    float var_f20;
    f32 *temp_a3_2;
    f32 *var_a0;
    f32 *var_v0;
    s32 temp_a3;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a4;
    s32 var_a4_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    void *temp_a0;
    void *temp_s3;
    void *temp_s8;
    void *temp_v0;
    void *temp_v0_2;
    void *var_s0;
    void *var_s0_2;
    void *var_s1_2;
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
                            var_s1 = gHitPartID[temp_a3 - 1] + var_a4;
                            var_s0 = (void *)((u32)(gCharaParam - 32) + (M2C_FIELD(M2C_FIELD(var_s5, void **, 8), u8 *, 0x26) * 0x130) + (temp_a3 << 5));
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
                            TraceVector(var_s0, temp_s3, M2C_FIELD(((var_s1 * 0x90) + M2C_FIELD(var_s5, s32 *, 0xC) + (*(s32 *)0x70003FFC * 4)), const float **, 0x80), var_f20);
                            if (M2C_FIELD(temp_s3, s32 *, 0xEA0) == 0) {
                                var_a1 = 0;
                                var_a4_2 = 0;
                                do {
                                    var_a0 = var_a4_2 + temp_s3;
                                    var_a2 = 0;
                                    temp_a3_2 = var_a0;
                                    var_s2 = 2;
loop_16:
                                    var_v1_3 = 6;
                                    var_v0 = (float *)((char *)temp_a3_2 + var_a2 + 4);
loop_17:
                                    var_v1_3 -= 1;
                                    *var_v0 = *var_a0;
                                    var_v0++;
                                    if (var_v1_3 >= 0) {
                                        goto loop_17;
                                    }
                                    var_a0 += 8;
                                    var_s2 -= 1;
                                    var_a2 += 0x20;
                                    if (var_s2 >= 0) {
                                        goto loop_16;
                                    }
                                    var_a1 += 1;
                                    var_a4_2 += 0x60;
                                } while (var_a1 < 2);
                            }
                            temp_v1 = M2C_FIELD(temp_s3, s32 *, 0xEA0);
                            if (temp_v1 < 8) {
                                M2C_FIELD(temp_s3, s32 *, 0xEA0) = (s32) (temp_v1 + 1);
                            }
                            var_a1_2 = 0;
                            do {
                                var_v0_2 = var_a1_2 * 0x30;
                                var_s2_2 = 2;
                                var_s1_2 = (var_a1_2 * 0x60) + temp_s3;
                                var_s0_2 = temp_s3 + (var_v0_2 + 0xC0);
loop_24:
                                make_approx_func(var_s1_2, var_s0_2);
                                var_s0_2 += 0x10;
                                var_s2_2 -= 1;
                                var_s1_2 += 0x20;
                                if (var_s2_2 >= 0) {
                                    goto loop_24;
                                }
                                var_a1_2 += 1;
                            } while (var_a1_2 < 2);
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
