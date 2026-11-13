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
static char sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
extern "C" {
M2C_UNK Inverse__7CMatrix(...);                  /* extern */
M2C_UNK Trace__FPCce(...);          /* extern */
M2C_UNK Unit__7CMatrix(...);                      /* extern */
s32 *__builtin_vec_new(...);                /* extern */
s32 __opRA3_A3_f__7CMatrix(...);                 /* extern */
s32 memalign(...);                         /* extern */
M2C_UNK sceVu0CopyMatrix(...);              /* extern */
M2C_UNK sceVu0MulMatrix(...);       /* extern */
static M2C_UNK D_003b6fa8;                          /* unable to generate initializer: unknown type; const */

s32 InitEnvelope__10CModelData(void *arg0) {
    s32 sp40;
    s32 *temp_v0_2;
    s32 *temp_v0_4;
    s32 *temp_v0_7;
    s32 *var_a2;
    s32 *var_s0;
    s32 *var_s1_2;
    s32 *var_s8;
    s32 temp_a0;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_s1;
    s32 var_s1_3;
    s32 var_s2;
    s32 var_s5;
    s32 var_v0;
    s32 var_v1;
    u16 temp_v0_6;
    u32 var_a0_2;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a1_2;
    void *temp_a2;
    void *temp_s4;
    void *var_a4;
    void *var_s0_2;
    void *var_s7;
    void *var_v0_2;

    var_v0 = 1;
    if (M2C_FIELD(arg0, s32 *, 0x24) != 0) {
        temp_a1 = M2C_FIELD(arg0, s32 *, 0x1C);
        if ((temp_a1 == 0) || (temp_v0 = memalign(0x10, temp_a1 << 5), M2C_FIELD(arg0, s32 *, 0x14) = temp_v0, (temp_v0 != 0))) {
            temp_a0 = M2C_FIELD(arg0, s32 *, 0x20);
            if (temp_a0 != 0) {
                temp_v0_2 = __builtin_vec_new((temp_a0 * 8) + 0x10);
                temp_v1 = M2C_FIELD(arg0, s32 *, 0x20);
                temp_a1_2 = temp_v0_2 + 0x10;
                *temp_v0_2 = temp_v1;
                var_a0 = temp_v1 - 1;
                var_v0_2 = temp_a1_2;
                if (temp_v1 != 0) {
                    do {
                        M2C_FIELD(var_v0_2, s32 *, 0) = 0;
                        var_a0 -= 1;
                        M2C_FIELD(var_v0_2, s32 *, 4) = 0;
                        var_v0_2 += 8;
                    } while (var_a0 != -1);
                }
                M2C_FIELD(arg0, void **, 0xC) = temp_a1_2;
                var_v0 = 0;
                if (temp_a1_2 != NULL) {
                    goto block_8;
                }
                /* Duplicate return node #37. Try simplifying control flow for better match */
                return var_v0;
            }
block_8:
            temp_v0_3 = M2C_FIELD(arg0, s32 *, 0x24);
            if (temp_v0_3 != 0) {
                temp_v0_4 = __builtin_vec_new(temp_v0_3 * 0x50);
                temp_v0_5 = M2C_FIELD(arg0, s32 *, 0x24);
                var_s0 = temp_v0_4;
                var_s1 = temp_v0_5 - 1;
                if (temp_v0_5 != 0) {
                    do {
                        var_s1 -= 1;
                        Unit__7CMatrix(var_s0);
                        M2C_FIELD(var_s0, s32 *, 0x40) = 0;
                        M2C_FIELD(var_s0, s32 *, 0x48) = 0;
                        M2C_FIELD(var_s0, s32 *, 0x44) = 0;
                        var_s0 += 0x50;
                    } while (var_s1 != -1);
                }
                M2C_FIELD(arg0, s32 **, 0x10) = temp_v0_4;
                if (temp_v0_4 == NULL) {
                    goto block_13;
                }
                goto block_14;
            }
block_14:
            var_s5 = 0;
            var_s7 = M2C_FIELD(arg0, void **, 0xC);
            var_s8 = M2C_FIELD(arg0, s32 **, 0x10);
            sp40 = M2C_FIELD(arg0, s32 *, 0x14);
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x10) > 0) {
loop_16:
                temp_s4 = M2C_FIELD(arg0, s32 *, 8) + (var_s5 * 0x90);
                temp_a0_2 = M2C_FIELD(temp_s4, void **, 0x80);
                if ((M2C_FIELD(temp_a0_2, s32 *, 0xC) * M2C_FIELD(temp_a0_2, u16 *, 0xA)) != 0) {
                    M2C_FIELD(var_s8, s32 *, 0x40) = var_s5;
                    M2C_FIELD(var_s8, void **, 0x44) = (void *) (temp_a0_2 + 0x40);
                    M2C_FIELD(temp_s4, s32 **, 0x8C) = var_s8;
                    M2C_FIELD(var_s8, s32 *, 0x48) = sp40;
                    var_s8 += 0x50;
                    sp40 += M2C_FIELD(temp_a0_2, s32 *, 0xC) << 5;
                }
                temp_v0_6 = M2C_FIELD(M2C_FIELD(temp_s4, void **, 0x80), u16 *, 8);
                if (temp_v0_6 != 0) {
                    M2C_FIELD(var_s7, s32 *, 4) = var_s5;
                    M2C_FIELD(temp_s4, void **, 0x88) = var_s7;
                    var_s2 = temp_v0_6 - 1;
                    temp_v0_7 = __builtin_vec_new(temp_v0_6 << 6, M2C_FIELD(arg0, void **, 0));
                    var_s1_2 = temp_v0_7;
                    if (temp_v0_6 != 0) {
                        do {
                            var_s2 -= 1;
                            Unit__7CMatrix(var_s1_2);
                            var_s1_2 += 0x40;
                        } while (var_s2 != -1);
                    }
                    M2C_FIELD(var_s7, s32 **, 0) = temp_v0_7;
                    if (temp_v0_7 != NULL) {
                        var_s0_2 = M2C_FIELD(temp_s4, void **, 0x84);
                        var_s1_3 = 0;
                        sceVu0CopyMatrix(sp, __opRA3_A3_f__7CMatrix(temp_s4));
                        Inverse__7CMatrix(sp);
                        if (M2C_FIELD(M2C_FIELD(temp_s4, void **, 0x80), u16 *, 8) != 0) {
                            do {
                                temp_a0_3 = (var_s1_3 << 6) + M2C_FIELD(var_s7, s32 **, 0);
                                var_s1_3 += 1;
                                sceVu0MulMatrix(temp_a0_3, sp, M2C_FIELD(arg0, s32 *, 8) + (M2C_FIELD(var_s0_2, s32 *, 0) * 0x90));
                                Trace__FPCce(&D_003b6fa8, var_s5, M2C_FIELD(var_s0_2, s32 *, 0));
                                var_s0_2 += (M2C_FIELD(var_s0_2, s32 *, 4) + 1) * 8;
                            } while (var_s1_3 < (s32) M2C_FIELD(M2C_FIELD(temp_s4, void **, 0x80), u16 *, 8));
                        }
                        var_s7 += 8;
                        goto block_27;
                    }
                    goto block_13;
                }
block_27:
                var_s5 += 1;
                if (var_s5 >= M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x10)) {
                    goto block_28;
                }
                goto loop_16;
            }
block_28:
            M2C_FIELD(arg0, s32 *, 0x18) = 0;
            var_a0_2 = 0;
            var_a4 = M2C_FIELD(arg0, void **, 4);
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x28) != 0) {
                do {
                    if (((u16) M2C_FIELD(var_a4, u16 *, 8) >> 3) & 1) {
                        temp_a2 = M2C_FIELD(var_a4, void **, 0);
                        M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + 1);
                        temp_a3 = M2C_FIELD(temp_a2, s32 *, 4) & 0x7FFF;
                        temp_v1_2 = (temp_a3 * 3) + 0xA;
                        var_a2 = temp_a2 + (((s32) ((temp_v1_2 > -1) ? temp_v1_2 : (temp_v1_2 + 3)) >> 2) * 0x10);
                        if (temp_a3 != 0) {
                            var_v1 = temp_a3;
                            do {
                                var_v1 -= 1;
                                *var_a2 = M2C_FIELD(M2C_FIELD((M2C_FIELD(arg0, s32 *, 8) + (M2C_FIELD(var_a4, u16 *, 0xA) * 0x90)), void **, 0x8C), s32 *, 0x48) + (*var_a2 << 5);
                                var_a2 += 4;
                            } while (var_v1 != 0);
                        }
                        temp_v0_8 = temp_a3 * 3;
                        temp_a0_4 = temp_v0_8 + 0xA;
                        M2C_FIELD(var_a4, s32 *, 4) = (s32) ((s32) ((temp_a0_4 > -1) ? temp_a0_4 : (temp_v0_8 + 0xD)) >> 2);
                    }
                    var_a0_2 += 1;
                    var_a4 += 0x10;
                } while (var_a0_2 < (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 *, 0x28));
            }
            var_v0 = 1;
            /* Duplicate return node #37. Try simplifying control flow for better match */
            return var_v0;
        }
block_13:
        return 0;
    }
    return var_v0;
}
}
