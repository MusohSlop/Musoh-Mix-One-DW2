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
extern "C" {
void *AddChunk__15CTextureManagerPUiii(...); /* extern */

void *AddChunk__9CModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    s32 sp0;
    s128 sp10;
    s128 sp20;
    s128 sp30;
    s128 sp40;
    s128 var_a4;
    s128 var_a6;
    s128 var_a7;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s6;
    s32 var_s8;
    u16 temp_v0;
    u16 temp_v1;
    u16 var_t4;
    s8 *temp_a5;
    s8 *temp_a5_10;
    s8 *temp_a5_11;
    s8 *temp_a5_12;
    s8 *temp_a5_13;
    s8 *temp_a5_14;
    s8 *temp_a5_15;
    s8 *temp_a5_16;
    s8 *temp_a5_17;
    s8 *temp_a5_18;
    s8 *temp_a5_19;
    s8 *temp_a5_20;
    s8 *temp_a5_2;
    s8 *temp_a5_3;
    s8 *temp_a5_4;
    s8 *temp_a5_5;
    s8 *temp_a5_6;
    s8 *temp_a5_7;
    s8 *temp_a5_8;
    s8 *temp_a5_9;
    s8 *temp_s4;
    s8 *temp_v1_2;
    s8 *var_a5;
    s8 *var_s0;

    var_a5 = arg1;
    sp0 = arg4;
    var_s0 = arg2;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), s32 *, 0x28) != 0) {
        M2C_FIELD(var_a5, s32 *, 4) = 0;
        M2C_FIELD(var_a5, s32 *, 0) = 0x10000001;
        temp_a5 = var_a5 + 8;
        M2C_FIELD(var_a5, s32 *, 8) = 0x11000000;
        temp_a5_2 = temp_a5 + 4;
        M2C_FIELD(temp_a5, s32 *, 4) = 0x60010013;
        temp_a5_3 = temp_a5_2 + 4;
        M2C_FIELD(temp_a5_2, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0x120);
        temp_a5_4 = temp_a5_3 + 4;
        M2C_FIELD(temp_a5_3, s32 *, 4) = 0;
        temp_a5_5 = temp_a5_4 + 4;
        M2C_FIELD(temp_a5_4, s32 *, 4) = 0;
        M2C_FIELD(temp_a5_5, s32 *, 4) = 0;
        var_a5 = temp_a5_5 + 4 + 4;
    }
    var_t4 = -1U;
    var_a4 = 0;
    var_s8 = 0xFFFFFFFF;
    if (arg3 > 0) {
        var_s6 = arg3;
        var_a7 = 0x10000000;
        temp_s4 = arg0 + 0x108;
        var_a6 = 0xC0;
        do {
            temp_v0 = M2C_FIELD(var_s0, u16 *, 0xE);
            if (temp_v0 != var_t4) {
                sp10 = var_a4;
                sp20 = var_a6;
                sp30 = var_a7;
                sp40 = (s128) temp_v0;
                var_t4 = temp_v0;
                var_a5 = AddChunk__15CTextureManagerPUiii(sp0, var_a5, temp_v0, 0, var_a4, var_a5, var_a6, var_a7);
            }
            temp_v0_2 = M2C_FIELD(var_s0, s32 *, 8);
            var_a4 += 1;
            if (temp_v0_2 != var_s8) {
                var_s8 = temp_v0_2;
                var_a4 = 0;
            }
            temp_v1 = (u16) M2C_FIELD(var_s0, s32 *, 8);
            if (temp_v1 != 2) {
                temp_v0_3 = var_a4 < 2;
                if (temp_v1 != 8) {
                    if (temp_v0_3 != 0) {
                        M2C_FIELD(var_a5, s32 *, 0) = (s32) var_a7;
                        M2C_FIELD(var_a5, s32 *, 4) = 0;
                        temp_a5_6 = var_a5 + 8;
                        M2C_FIELD(var_a5, s32 *, 8) = 0x60018111;
                        temp_a5_7 = temp_a5_6 + 4;
                        M2C_FIELD(temp_a5_6, s32 *, 4) = 0;
                        temp_a5_8 = temp_a5_7 + 4;
                        M2C_FIELD(temp_a5_7, s32 *, 4) = 0x40000004;
                        M2C_FIELD(temp_a5_8, s32 *, 4) = (s32) ((M2C_FIELD(var_s0, u16 *, 0xA) * var_a6) + *(temp_s4 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)) + 0x80);
                        temp_a5_9 = temp_a5_8 + 8;
                        M2C_FIELD(temp_a5_8, s32 *, 8) = 0;
                        M2C_FIELD(temp_a5_9, s32 *, 4) = 0x6C048112;
                        var_a5 = temp_a5_9 + 4 + 4;
                    }
                    goto block_17;
                }
                if (temp_v0_3 != 0) {
                    M2C_FIELD(var_a5, s32 *, 0) = (s32) var_a7;
                    M2C_FIELD(var_a5, s32 *, 4) = 0;
                    temp_a5_10 = var_a5 + 8;
                    M2C_FIELD(var_a5, s32 *, 8) = 0x60018111;
                    temp_a5_11 = temp_a5_10 + 4;
                    M2C_FIELD(temp_a5_10, s32 *, 4) = 0;
                    temp_a5_12 = temp_a5_11 + 4;
                    M2C_FIELD(temp_a5_11, s32 *, 4) = 0x40000004;
                    M2C_FIELD(temp_a5_12, s32 *, 4) = (s32) ((M2C_FIELD(var_s0, u16 *, 0xA) * var_a6) + *(temp_s4 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)) + 0x80);
                    temp_a5_13 = temp_a5_12 + 8;
                    M2C_FIELD(temp_a5_12, s32 *, 8) = 0;
                    M2C_FIELD(temp_a5_13, s32 *, 4) = 0x6C048112;
                    var_a5 = temp_a5_13 + 4 + 4;
                }
                M2C_FIELD(var_a5, s32 *, 8) = 0;
                M2C_FIELD(var_a5, s32 *, 4) = (s32) M2C_FIELD(var_s0, s32 *, 0);
                M2C_FIELD(var_a5, s32 *, 0) = (s32) (M2C_FIELD(var_s0, s32 *, 4) | 0x40000000);
                M2C_FIELD(var_a5, s32 *, 0xC) = 0;
                temp_v1_2 = M2C_FIELD(arg0, void **, 0x134);
                var_a5 += 0x10;
                M2C_FIELD(var_a5, s32 *, 8) = 0;
                M2C_FIELD(var_a5, s32 *, 0) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0xC) | 0x40000000);
                M2C_FIELD(var_a5, s32 *, 4) = (s32) M2C_FIELD((temp_v1_2 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)), s32 *, 0x10);
                M2C_FIELD(var_a5, s32 *, 0xC) = 0;
                M2C_FIELD(arg0, void **, 0x134) = (void *) (temp_v1_2 + 0x18);
            } else {
                if (var_a4 < 2) {
                    M2C_FIELD(var_a5, s32 *, 0) = (s32) var_a7;
                    M2C_FIELD(var_a5, s32 *, 4) = 0;
                    temp_a5_14 = var_a5 + 8;
                    M2C_FIELD(var_a5, s32 *, 8) = 0x60018111;
                    temp_a5_15 = temp_a5_14 + 4;
                    M2C_FIELD(temp_a5_14, s32 *, 4) = 1;
                    temp_a5_16 = temp_a5_15 + 4;
                    M2C_FIELD(temp_a5_15, s32 *, 4) = 0x40000008;
                    M2C_FIELD(temp_a5_16, s32 *, 4) = (s32) ((M2C_FIELD(var_s0, u16 *, 0xA) * var_a6) + *(temp_s4 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)));
                    temp_a5_17 = temp_a5_16 + 8;
                    M2C_FIELD(temp_a5_16, s32 *, 8) = 0;
                    temp_a5_18 = temp_a5_17 + 4;
                    M2C_FIELD(temp_a5_17, s32 *, 4) = 0x6C088112;
                    temp_a5_19 = temp_a5_18 + 4;
                    M2C_FIELD(temp_a5_18, s32 *, 4) = 0x40000004;
                    M2C_FIELD(temp_a5_19, void **, 4) = (void *) ((M2C_FIELD(arg0, s32 *, 0x118) << 6) + arg0 + 0x60);
                    temp_a5_20 = temp_a5_19 + 8;
                    M2C_FIELD(temp_a5_19, s32 *, 8) = 0;
                    M2C_FIELD(temp_a5_20, s32 *, 4) = 0x6C04811A;
                    var_a5 = temp_a5_20 + 4 + 4;
                }
block_17:
                M2C_FIELD(var_a5, s32 *, 8) = 0;
                M2C_FIELD(var_a5, s32 *, 0) = (s32) (M2C_FIELD(var_s0, s32 *, 4) | 0x40000000);
                M2C_FIELD(var_a5, s32 *, 4) = (s32) M2C_FIELD(var_s0, s32 *, 0);
                M2C_FIELD(var_a5, s32 *, 0xC) = 0;
            }
            var_a5 += 0x10;
            var_s6 -= 1;
            var_s0 += 0x10;
        } while (var_s6 != 0);
    }
    return var_a5;
}
}
