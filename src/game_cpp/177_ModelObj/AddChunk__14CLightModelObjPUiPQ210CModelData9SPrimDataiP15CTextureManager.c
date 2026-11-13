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
void *AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager(void *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_t8;
    s32 var_t9;
    u16 temp_v1;
    s8 *temp_a4;
    s8 *temp_a4_10;
    s8 *temp_a4_11;
    s8 *temp_a4_12;
    s8 *temp_a4_13;
    s8 *temp_a4_14;
    s8 *temp_a4_15;
    s8 *temp_a4_16;
    s8 *temp_a4_17;
    s8 *temp_a4_18;
    s8 *temp_a4_19;
    s8 *temp_a4_20;
    s8 *temp_a4_2;
    s8 *temp_a4_3;
    s8 *temp_a4_4;
    s8 *temp_a4_5;
    s8 *temp_a4_6;
    s8 *temp_a4_7;
    s8 *temp_a4_8;
    s8 *temp_a4_9;
    s8 *temp_t5;
    s8 *temp_v1_2;
    s8 *var_a4;
    s8 *var_a5;

    var_a4 = arg1;
    var_a5 = arg2;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), s32 *, 0x28) != 0) {
        M2C_FIELD(var_a4, s32 *, 4) = 0;
        M2C_FIELD(var_a4, s32 *, 0) = 0x10000001;
        temp_a4 = var_a4 + 8;
        M2C_FIELD(var_a4, s32 *, 8) = 0x11000000;
        temp_a4_2 = temp_a4 + 4;
        M2C_FIELD(temp_a4, s32 *, 4) = 0x60010013;
        temp_a4_3 = temp_a4_2 + 4;
        M2C_FIELD(temp_a4_2, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0x120);
        temp_a4_4 = temp_a4_3 + 4;
        M2C_FIELD(temp_a4_3, s32 *, 4) = 0;
        temp_a4_5 = temp_a4_4 + 4;
        M2C_FIELD(temp_a4_4, s32 *, 4) = 0;
        M2C_FIELD(temp_a4_5, s32 *, 4) = 0;
        var_a4 = temp_a4_5 + 4 + 4;
    }
    temp_a3 = var_a5 + (arg3 * 0x10);
    var_t9 = 0;
    var_t8 = 0xFFFFFFFF;
    if (var_a5 != temp_a3) {
        temp_t5 = arg0 + 0x108;
        do {
            temp_v0 = M2C_FIELD(var_a5, s32 *, 8);
            var_t9 += 1;
            if (temp_v0 != var_t8) {
                var_t8 = temp_v0;
                var_t9 = 0;
            }
            temp_v1 = (u16) M2C_FIELD(var_a5, s32 *, 8);
            if (temp_v1 != 2) {
                temp_v0_2 = var_t9 < 2;
                if (temp_v1 != 8) {
                    if (temp_v0_2 != 0) {
                        M2C_FIELD(var_a4, s32 *, 0) = 0x10000000;
                        M2C_FIELD(var_a4, s32 *, 4) = 0;
                        temp_a4_6 = var_a4 + 8;
                        M2C_FIELD(var_a4, s32 *, 8) = 0x60018111;
                        temp_a4_7 = temp_a4_6 + 4;
                        M2C_FIELD(temp_a4_6, s32 *, 4) = 0;
                        temp_a4_8 = temp_a4_7 + 4;
                        M2C_FIELD(temp_a4_7, s32 *, 4) = 0x40000004;
                        M2C_FIELD(temp_a4_8, s32 *, 4) = (s32) ((M2C_FIELD(var_a5, u16 *, 0xA) * 0xC0) + *(temp_t5 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)) + 0x80);
                        temp_a4_9 = temp_a4_8 + 8;
                        M2C_FIELD(temp_a4_8, s32 *, 8) = 0;
                        M2C_FIELD(temp_a4_9, s32 *, 4) = 0x6C048112;
                        var_a4 = temp_a4_9 + 4 + 4;
                    }
                    goto block_15;
                }
                if (temp_v0_2 != 0) {
                    M2C_FIELD(var_a4, s32 *, 0) = 0x10000000;
                    M2C_FIELD(var_a4, s32 *, 4) = 0;
                    temp_a4_10 = var_a4 + 8;
                    M2C_FIELD(var_a4, s32 *, 8) = 0x60018111;
                    temp_a4_11 = temp_a4_10 + 4;
                    M2C_FIELD(temp_a4_10, s32 *, 4) = 0;
                    temp_a4_12 = temp_a4_11 + 4;
                    M2C_FIELD(temp_a4_11, s32 *, 4) = 0x40000004;
                    M2C_FIELD(temp_a4_12, s32 *, 4) = (s32) ((M2C_FIELD(var_a5, u16 *, 0xA) * 0xC0) + *(temp_t5 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)) + 0x80);
                    temp_a4_13 = temp_a4_12 + 8;
                    M2C_FIELD(temp_a4_12, s32 *, 8) = 0;
                    M2C_FIELD(temp_a4_13, s32 *, 4) = 0x6C048112;
                    var_a4 = temp_a4_13 + 4 + 4;
                }
                M2C_FIELD(var_a4, s32 *, 8) = 0;
                M2C_FIELD(var_a4, s32 *, 4) = (s32) M2C_FIELD(var_a5, s32 *, 0);
                M2C_FIELD(var_a4, s32 *, 0) = (s32) (M2C_FIELD(var_a5, s32 *, 4) | 0x40000000);
                M2C_FIELD(var_a4, s32 *, 0xC) = 0;
                temp_v1_2 = M2C_FIELD(arg0, void **, 0x134);
                var_a4 += 0x10;
                M2C_FIELD(var_a4, s32 *, 8) = 0;
                M2C_FIELD(var_a4, s32 *, 0) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0xC) | 0x40000000);
                M2C_FIELD(var_a4, s32 *, 4) = (s32) M2C_FIELD((temp_v1_2 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)), s32 *, 0x10);
                M2C_FIELD(var_a4, s32 *, 0xC) = 0;
                M2C_FIELD(arg0, void **, 0x134) = (void *) (temp_v1_2 + 0x18);
            } else {
                if (var_t9 < 2) {
                    M2C_FIELD(var_a4, s32 *, 0) = 0x10000000;
                    M2C_FIELD(var_a4, s32 *, 4) = 0;
                    temp_a4_14 = var_a4 + 8;
                    M2C_FIELD(var_a4, s32 *, 8) = 0x60018111;
                    temp_a4_15 = temp_a4_14 + 4;
                    M2C_FIELD(temp_a4_14, s32 *, 4) = 1;
                    temp_a4_16 = temp_a4_15 + 4;
                    M2C_FIELD(temp_a4_15, s32 *, 4) = 0x40000008;
                    M2C_FIELD(temp_a4_16, s32 *, 4) = (s32) ((M2C_FIELD(var_a5, u16 *, 0xA) * 0xC0) + *(temp_t5 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)));
                    temp_a4_17 = temp_a4_16 + 8;
                    M2C_FIELD(temp_a4_16, s32 *, 8) = 0;
                    temp_a4_18 = temp_a4_17 + 4;
                    M2C_FIELD(temp_a4_17, s32 *, 4) = 0x6C088112;
                    temp_a4_19 = temp_a4_18 + 4;
                    M2C_FIELD(temp_a4_18, s32 *, 4) = 0x40000004;
                    M2C_FIELD(temp_a4_19, void **, 4) = (void *) ((M2C_FIELD(arg0, s32 *, 0x118) << 6) + arg0 + 0x60);
                    temp_a4_20 = temp_a4_19 + 8;
                    M2C_FIELD(temp_a4_19, s32 *, 8) = 0;
                    M2C_FIELD(temp_a4_20, s32 *, 4) = 0x6C04811A;
                    var_a4 = temp_a4_20 + 4 + 4;
                }
block_15:
                M2C_FIELD(var_a4, s32 *, 8) = 0;
                M2C_FIELD(var_a4, s32 *, 0) = (s32) (M2C_FIELD(var_a5, s32 *, 4) | 0x40000000);
                M2C_FIELD(var_a4, s32 *, 4) = (s32) M2C_FIELD(var_a5, s32 *, 0);
                M2C_FIELD(var_a4, s32 *, 0xC) = 0;
            }
            var_a5 += 0x10;
            var_a4 += 0x10;
        } while (var_a5 != temp_a3);
    }
    return var_a4;
}
