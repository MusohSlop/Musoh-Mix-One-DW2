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
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
f32 powf(f32, f32);                                 /* extern */
extern f32 ApproxCoeffA;
extern M2C_UNK ApproxCoeffB;
extern s64 gLocusTex0;

void InitLocusData(s32 arg0) {
    void *sp0;
    f32 *temp_s1;
    f32 *var_a0;
    f32 *var_a1_3;
    f32 *var_s1;
    f32 *var_s3;
    f32 *var_v0;
    f32 *var_v0_2;
    f32 *var_v1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 var_f12;
    f32 var_f12_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_4;
    s32 var_a2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s0_6;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s4;
    u32 temp_a0;
    void *temp_v1_2;
    void *var_a0_2;
    void *var_a1_5;
    void *var_s5;
    void *var_v1_2;

    var_s2 = 0;
    sp0 = arg0 + 0x120;
    do {
        var_a1 = 0;
loop_2:
        temp_v0 = var_a1 * 4;
        if (var_s2 == 0) {
            var_a2 = var_s2 * 0x10;
            if (var_a1 == 0) {
                ApproxCoeffA = 8.0f;
                var_s4 = 1;
            } else {
                goto block_6;
            }
        } else {
            var_a2 = var_s2 * 0x10;
block_6:
            *(temp_v0 + (var_s2 * 0x10) + &ApproxCoeffA) = 0;
            temp_s1 = temp_v0 + var_a2 + &ApproxCoeffA;
            var_s4 = var_a1 + 1;
            var_s0 = 0;
            do {
                temp_f12 = (f32) var_s0 / 7.0f;
                var_s0 += 1;
                *temp_s1 += powf(temp_f12, (f32) (var_s2 + var_a1));
            } while (var_s0 < 8);
        }
        var_a1 = var_s4;
        if (var_a1 < 4) {
            goto loop_2;
        }
        var_s2 += 1;
    } while (var_s2 < 4);
    var_s2_2 = 0;
    var_s5 = NULL;
    var_s3 = (f32 *)0x4034B0;
    do {
        var_f12 = 0.0f;
        if (var_s2_2 > 0) {
            var_v1 = (f32 *)0x4034B0;
            var_v0 = (f32 *)((var_s2_2 * 4) + 0x4034B0);
            var_s0_2 = var_s2_2;
            do {
                temp_f0 = *var_v0;
                var_s0_2 -= 1;
                temp_f1 = *var_v1;
                var_v0 += 0x10;
                var_v1 += 0x14;
                var_f12 += temp_f0 * temp_f0 * temp_f1;
            } while (var_s0_2 != 0);
        }
        var_a1_2 = var_s2_2 + 1;
        *var_s3 -= var_f12;
        if (var_a1_2 < 4) {
            do {
                var_f12_2 = 0.0f;
                var_s0_3 = 0;
                temp_v1 = var_a1_2 * 4;
                if (var_s2_2 > 0) {
                    var_v0_2 = (f32 *)0x4034B0;
                    var_a1_3 = (f32 *)((var_s2_2 * 4) + 0x4034B0);
                    var_a0 = (f32 *)(temp_v1 + 0x4034B0);
                    var_s0_4 = var_s2_2;
                    do {
                        temp_f0_2 = *var_a0;
                        var_s0_4 -= 1;
                        temp_f1_2 = *var_v0_2;
                        var_a0 += 0x10;
                        temp_f2 = *var_a1_3;
                        var_v0_2 += 0x14;
                        var_a1_3 += 0x10;
                        var_f12_2 += temp_f0_2 * temp_f1_2 * temp_f2;
                    } while (var_s0_4 != 0);
                    var_s0_3 = var_s2_2;
                }
                var_a1_2 += 1;
                *(f32 *)(0x4034B0 + (s32) (temp_v1 + (var_s2_2 * 0x10))) = (f32) ((*(f32 *)(0x4034B0 + (s32) (temp_v1 + (var_s0_3 * 0x10))) - var_f12_2) / *(f32 *)(0x4034B0 + (s32) var_s5));
            } while (var_a1_2 < 4);
        }
        var_s1 = (var_s2_2 << 5) + &ApproxCoeffB;
        var_s0_5 = 0;
loop_22:
        temp_f12_2 = (f32) var_s0_5 / 7.0f;
        var_s0_5 += 1;
        *var_s1 = powf(temp_f12_2, (f32) var_s2_2);
        var_s1 += 4;
        if (var_s0_5 < 8) {
            goto loop_22;
        }
        var_s2_2 += 1;
        var_s5 += 0x14;
        var_s3 += 0x14;
    } while (var_s2_2 < 4);
    var_a1_4 = 0;
    var_a0_2 = sp0;
    do {
        M2C_FIELD(var_a0_2, s32 *, 0) = 0x11000000;
        M2C_FIELD(var_a0_2, s32 *, 4) = 0;
        M2C_FIELD(var_a0_2, s32 *, 8) = 0;
        var_a1_5 = var_a0_2 + 0x60;
        M2C_FIELD(var_a0_2, s32 *, 0xC) = 0x5000006B;
        var_s2_3 = 0;
        M2C_FIELD(var_a0_2, s64 *, 0x10) = (s64) ((0x10000000 << 0x20) | 3);
        M2C_FIELD(var_a0_2, s64 *, 0x18) = 0xE;
        M2C_FIELD(var_a0_2, s64 *, 0x20) = (s64) gLocusTex0;
        M2C_FIELD(var_a0_2, s64 *, 0x28) = 7;
        M2C_FIELD(var_a0_2, s64 *, 0x30) = 0x48;
        M2C_FIELD(var_a0_2, s64 *, 0x38) = 0x43;
        M2C_FIELD(var_a0_2, s64 *, 0x40) = 0x51FF9;
        M2C_FIELD(var_a0_2, s64 *, 0x48) = 0x48;
        M2C_FIELD(var_a0_2, s64 *, 0x50) = (s64) ((0x31264000 << 0x20) | 0x8022);
        M2C_FIELD(var_a0_2, s64 *, 0x58) = 0x512;
loop_26:
        temp_a0 = (0x10 - var_s2_3) * 2;
        var_s0_6 = 0;
        var_v1_2 = var_a1_5 + 0x10;
loop_27:
        M2C_FIELD(var_v1_2, s32 *, -4) = 0;
        M2C_FIELD(var_v1_2, f32 *, -0x10) = (f32) ((f32) var_s2_3 * 0.0625f);
        M2C_FIELD(var_v1_2, f32 *, -8) = 1.0f;
        var_a1_5 = var_a1_5 + 0x10 + 0x20;
        M2C_FIELD(var_v1_2, f32 *, -0xC) = (f32) var_s0_6;
        temp_v1_2 = var_v1_2 + 0x10;
        M2C_FIELD(temp_v1_2, u32 *, -4) = temp_a0;
        M2C_FIELD(temp_v1_2, s32 *, -0x10) = 0;
        M2C_FIELD(temp_v1_2, s32 *, -0xC) = 0;
        M2C_FIELD(temp_v1_2, s32 *, -8) = 0;
        if (var_s0_6 == 0) {
            M2C_FIELD(temp_v1_2, u32 *, -4) = (u32) (temp_a0 >> 2);
        }
        M2C_FIELD(var_v1_2, s32 *, 0x10) = 0;
        var_s0_6 += 1;
        M2C_FIELD(temp_v1_2, s32 *, 4) = 0;
        M2C_FIELD(temp_v1_2, s32 *, 8) = 0;
        M2C_FIELD(temp_v1_2, s32 *, 0xC) = 0;
        var_v1_2 = temp_v1_2 + 0x20;
        if (var_s0_6 < 2) {
            goto loop_27;
        }
        var_s2_3 += 1;
        if (var_s2_3 < 0x11) {
            goto loop_26;
        }
        var_a1_4 += 1;
        var_a0_2 += 0x6C0;
    } while (var_a1_4 < 2);
}
