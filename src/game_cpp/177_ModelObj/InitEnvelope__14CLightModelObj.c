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
M2C_UNK _$_Q214CLightModelObj13CEnvelopePrim(); /* extern */
M2C_UNK __builtin_vec_delete();               /* extern */
s32 *__builtin_vec_new();                        /* extern */
s32 *memalign();                        /* extern */
M2C_UNK memset();           /* extern */

s32 InitEnvelope__14CLightModelObj(void *arg0) {
    s128 sp0;
    s128 var_a3;
    s32 *temp_a0_2;
    s32 *temp_v0;
    s32 *temp_v0_4;
    s32 *var_a0_2;
    s32 temp_a0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    void **temp_v0_2;
    s8 *temp_a1;
    s8 *temp_a1_2;
    s8 *temp_s0;
    s8 *temp_s3;
    s8 *var_a0;
    s8 *var_s0;
    s8 *var_s0_2;
    s8 *var_s1;
    s8 *var_s3;

    temp_a1 = M2C_FIELD(arg0, void **, 0x130);
    if (temp_a1 != NULL) {
        temp_s0 = (M2C_FIELD(temp_a1, s32 *, -0x10) * 0x18) + temp_a1;
        if (temp_a1 != temp_s0) {
            var_s0 = temp_s0 - 0x18;
loop_3:
            _$_Q214CLightModelObj13CEnvelopePrim(var_s0, 0);
            if (M2C_FIELD(arg0, void **, 0x130) != var_s0) {
                var_s0 -= 0x18;
                goto loop_3;
            }
        }
        __builtin_vec_delete(M2C_FIELD(arg0, void **, 0x130) - 0x10);
    }
    M2C_FIELD(arg0, void **, 0x130) = NULL;
    temp_s1 = M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), s32 *, 0x18);
    if (temp_s1 != 0) {
        var_s2 = temp_s1 - 1;
        temp_v0 = __builtin_vec_new((temp_s1 * 0x18) + 0x10);
        temp_s3 = temp_v0 + 0x10;
        *temp_v0 = temp_s1;
        var_s0_2 = temp_s3;
        if (temp_s1 != 0) {
            var_a0 = var_s0_2;
            do {
                var_s0_2 += 0x18;
                memset(var_a0, 0, 0x18);
                var_s2 -= 1;
                var_a0 = var_s0_2;
            } while (var_s2 != -1);
        }
        M2C_FIELD(arg0, void **, 0x130) = temp_s3;
        var_v0 = 0;
        if (temp_s3 != NULL) {
            temp_v0_2 = M2C_FIELD(arg0, void ***, 0x114);
            var_s1 = temp_s3;
            var_s6 = 0;
            var_s3 = M2C_FIELD(temp_v0_2, void **, 4);
            if (M2C_FIELD(M2C_FIELD(temp_v0_2, void **, 0), s32 *, 0x28) > 0) {
loop_13:
                if (((u16) M2C_FIELD(var_s3, u16 *, 8) >> 3) & 1) {
                    temp_a1_2 = M2C_FIELD(var_s3, void **, 0);
                    M2C_FIELD(var_s1, void **, 0) = var_s3;
                    var_s2_2 = 0;
                    var_a3 = 0x68000000;
                    temp_v0_3 = M2C_FIELD(temp_a1_2, s32 *, 4) & 0x7FFF;
                    temp_a0 = temp_v0_3 * 6;
                    M2C_FIELD(var_s1, s32 *, 8) = temp_v0_3;
                    temp_s0_2 = 4 - ((temp_a0 + 2) & 3);
                    temp_s0_3 = ((temp_s0_2 ^ 4) == 0) ? 0 : temp_s0_2;
                    M2C_FIELD(var_s1, u32 *, 0xC) = (u32) ((u32) (temp_a0 + (temp_s0_3 + 2)) >> 2);
                    M2C_FIELD(var_s1, void **, 4) = (void *) (temp_a1_2 + (M2C_FIELD(var_s3, s32 *, 4) * 0x10));
loop_15:
                    sp0 = var_a3;
                    temp_v0_4 = memalign(0x10, M2C_FIELD(var_s1, u32 *, 0xC) * 0x10);
                    *(var_s1 + 0x10 + (var_s2_2 * 4)) = temp_v0_4;
                    if (temp_v0_4 != NULL) {
                        temp_v0_5 = M2C_FIELD(var_s1, s32 *, 8);
                        *temp_v0_4 = ((temp_v0_5 * 2) + 1) | var_a3 | ((temp_v0_5 << 0x11) | 0x8000);
                        temp_a0_2 = temp_v0_4 + ((M2C_FIELD(var_s1, s32 *, 8) * 0x18) + 4);
                        *temp_a0_2 = 0x17000000;
                        var_a0_2 = temp_a0_2 + 4;
                        if (temp_s0_3 > 0) {
                            var_v0_2 = temp_s0_3;
                            do {
                                *var_a0_2 = 0;
                                var_v0_2 -= 1;
                                var_a0_2 += 4;
                            } while (var_v0_2 != 0);
                        }
                        var_s2_2 += 1;
                        if (var_s2_2 < 2) {
                            goto loop_15;
                        }
                        var_v0_3 = 1;
                    } else {
                        var_v0_3 = 0;
                    }
                    if (var_v0_3 != 0) {
                        var_s1 += 0x18;
                        goto block_29;
                    }
                    return 0;
                }
block_29:
                var_s6 += 1;
                var_s3 += 0x10;
                if (var_s6 >= M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), void **, 0), s32 *, 0x28)) {
                    goto block_30;
                }
                goto loop_13;
            }
            goto block_30;
        }
        /* Duplicate return node #31. Try simplifying control flow for better match */
        return var_v0;
    }
block_30:
    var_v0 = 1;
    return var_v0;
}
