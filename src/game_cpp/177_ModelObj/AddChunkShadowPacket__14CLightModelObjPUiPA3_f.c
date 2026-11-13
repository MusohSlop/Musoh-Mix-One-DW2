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
M2C_UNK sceVu0MulMatrix();       /* extern */

void *AddChunkShadowPacket__14CLightModelObjPUiPA3_f(void *arg0, void *arg1, s32 arg2) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s128 sp10;
    s128 var_a4;
    s32 temp_a0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 temp_v1_4;
    u16 temp_v1_3;
    s8 *temp_a0;
    s8 *temp_s0;
    s8 *temp_s0_10;
    s8 *temp_s0_11;
    s8 *temp_s0_12;
    s8 *temp_s0_13;
    s8 *temp_s0_14;
    s8 *temp_s0_15;
    s8 *temp_s0_16;
    s8 *temp_s0_17;
    s8 *temp_s0_18;
    s8 *temp_s0_2;
    s8 *temp_s0_3;
    s8 *temp_s0_4;
    s8 *temp_s0_5;
    s8 *temp_s0_6;
    s8 *temp_s0_7;
    s8 *temp_s0_8;
    s8 *temp_s0_9;
    s8 *temp_s6;
    s8 *temp_v1;
    s8 *var_a0;
    s8 *var_a2;
    s8 *var_s0;
    s8 *var_s1;
    s8 *var_s5;

    sp8 = 0xFFFF0000;
    var_a4 = 0;
    var_s0 = arg1;
    temp_v1 = M2C_FIELD(arg0, void **, 0x114);
    sp0 = arg2;
    temp_a0 = M2C_FIELD(temp_v1, void **, 0);
    sp8 = 0xFFFFFFFF;
    var_s1 = M2C_FIELD(temp_v1, s32 *, 4) + (M2C_FIELD(temp_a0, s32 *, 0x34) * 0x10);
    var_s5 = M2C_FIELD(arg0, void **, 0x130);
    temp_v1_2 = var_s1 + (M2C_FIELD(temp_a0, s32 *, 0x28) * 0x10);
    sp4 = temp_v1_2;
    if (var_s1 != temp_v1_2) {
        temp_s6 = arg0 + 0x108;
        do {
            temp_v0 = M2C_FIELD(var_s1, s32 *, 8);
            var_a4 += 1;
            if (temp_v0 != sp8) {
                sp8 = temp_v0;
                var_a4 = 0;
            }
            temp_v1_3 = (u16) M2C_FIELD(var_s1, s32 *, 8);
            if (temp_v1_3 != 2) {
                temp_v0_2 = var_a4 < 2;
                if (temp_v1_3 != 8) {
                    if (temp_v0_2 != 0) {
                        M2C_FIELD(var_s0, s32 *, 0) = 0x10000000;
                        M2C_FIELD(var_s0, s32 *, 4) = 0;
                        temp_s0 = var_s0 + 8;
                        M2C_FIELD(var_s0, s32 *, 8) = 0x60018111;
                        temp_s0_2 = temp_s0 + 4;
                        M2C_FIELD(temp_s0, s32 *, 4) = 0;
                        temp_s0_3 = temp_s0_2 + 4;
                        M2C_FIELD(temp_s0_2, s32 *, 4) = 0x10000004;
                        M2C_FIELD(temp_s0_3, s32 *, 4) = 0;
                        temp_s0_4 = temp_s0_3 + 8;
                        M2C_FIELD(temp_s0_3, s32 *, 8) = 0;
                        M2C_FIELD(temp_s0_4, s32 *, 4) = 0x6C048112;
                        temp_s0_5 = temp_s0_4 + 4 + 4;
                        var_a0 = temp_s0_5;
                        var_s0 = temp_s0_5 + 0x40;
                        sp10 = var_a4;
                        var_a2 = (M2C_FIELD(var_s1, u16 *, 0xA) * 0xC0) + *(temp_s6 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)) + 0x80;
                        goto block_10;
                    }
                    goto block_14;
                }
                if (temp_v0_2 != 0) {
                    M2C_FIELD(var_s0, s32 *, 0) = 0x10000000;
                    M2C_FIELD(var_s0, s32 *, 4) = 0;
                    temp_s0_6 = var_s0 + 8;
                    M2C_FIELD(var_s0, s32 *, 8) = 0x60018111;
                    temp_s0_7 = temp_s0_6 + 4;
                    M2C_FIELD(temp_s0_6, s32 *, 4) = 0;
                    temp_s0_8 = temp_s0_7 + 4;
                    M2C_FIELD(temp_s0_7, s32 *, 4) = 0x10000004;
                    M2C_FIELD(temp_s0_8, s32 *, 4) = 0;
                    temp_s0_9 = temp_s0_8 + 8;
                    M2C_FIELD(temp_s0_8, s32 *, 8) = 0;
                    M2C_FIELD(temp_s0_9, s32 *, 4) = 0x6C048112;
                    temp_s0_10 = temp_s0_9 + 4 + 4;
                    var_s0 = temp_s0_10 + 0x40;
                    sp10 = var_a4;
                    sceVu0MulMatrix(temp_s0_10, sp0, (M2C_FIELD(var_s1, u16 *, 0xA) * 0xC0) + *(temp_s6 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)) + 0x80);
                }
                M2C_FIELD(var_s0, s32 *, 8) = 0;
                M2C_FIELD(var_s0, s32 *, 0) = (s32) (M2C_FIELD(var_s1, s32 *, 4) | 0x40000000);
                M2C_FIELD(var_s0, s32 *, 4) = (s32) M2C_FIELD(var_s1, s32 *, 0);
                M2C_FIELD(var_s0, s32 *, 0xC) = 0;
                var_s0 += 0x10;
                M2C_FIELD(var_s0, s32 *, 8) = 0;
                temp_v1_4 = M2C_FIELD(var_s5, s32 *, 0xC) | 0x40000000;
                temp_a0_2 = M2C_FIELD((var_s5 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)), s32 *, 0x10);
                var_s5 += 0x18;
                M2C_FIELD(var_s0, s32 *, 0) = temp_v1_4;
                M2C_FIELD(var_s0, s32 *, 4) = temp_a0_2;
            } else {
                if (var_a4 < 2) {
                    M2C_FIELD(var_s0, s32 *, 4) = 0;
                    M2C_FIELD(var_s0, s32 *, 0) = 0x10000000;
                    temp_s0_11 = var_s0 + 8;
                    M2C_FIELD(var_s0, s32 *, 8) = 0x60018111;
                    temp_s0_12 = temp_s0_11 + 4;
                    M2C_FIELD(temp_s0_11, s32 *, 4) = 1;
                    temp_s0_13 = temp_s0_12 + 4;
                    M2C_FIELD(temp_s0_12, s32 *, 4) = 0x40000008;
                    M2C_FIELD(temp_s0_13, s32 *, 4) = (s32) ((M2C_FIELD(var_s1, u16 *, 0xA) * 0xC0) + *(temp_s6 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)));
                    temp_s0_14 = temp_s0_13 + 8;
                    M2C_FIELD(temp_s0_13, s32 *, 8) = 0;
                    temp_s0_15 = temp_s0_14 + 4;
                    M2C_FIELD(temp_s0_14, s32 *, 4) = 0x6C088112;
                    temp_s0_16 = temp_s0_15 + 4;
                    M2C_FIELD(temp_s0_15, s32 *, 4) = 0x10000004;
                    M2C_FIELD(temp_s0_16, s32 *, 4) = 0;
                    temp_s0_17 = temp_s0_16 + 8;
                    M2C_FIELD(temp_s0_16, s32 *, 8) = 0;
                    M2C_FIELD(temp_s0_17, s32 *, 4) = 0x6C04811A;
                    temp_s0_18 = temp_s0_17 + 4 + 4;
                    var_a0 = temp_s0_18;
                    sp10 = var_a4;
                    var_s0 = temp_s0_18 + 0x40;
                    var_a2 = (M2C_FIELD(arg0, s32 *, 0x118) << 6) + arg0 + 0x60;
block_10:
                    sceVu0MulMatrix(var_a0, sp0, var_a2);
                    var_a4 = sp10;
                }
block_14:
                M2C_FIELD(var_s0, s32 *, 8) = 0;
                M2C_FIELD(var_s0, s32 *, 0) = (s32) (M2C_FIELD(var_s1, s32 *, 4) | 0x40000000);
                M2C_FIELD(var_s0, s32 *, 4) = (s32) M2C_FIELD(var_s1, s32 *, 0);
            }
            M2C_FIELD(var_s0, s32 *, 0xC) = 0;
            var_s1 += 0x10;
            var_s0 += 0x10;
        } while (var_s1 != sp4);
    }
    return var_s0;
}
