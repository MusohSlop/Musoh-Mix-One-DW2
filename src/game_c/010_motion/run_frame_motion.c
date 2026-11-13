/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define NULL 0
void run_frame_motion(s32 *arg0, void *arg1, u32 arg2, u32 arg3, f32 fparg0) {
    f32 *temp_a5;
    f32 *var_v1;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_a7;
    s32 temp_t8;
    s32 var_a0;
    s32 var_t5;
    s32 var_v0;
    s32 var_v0_2;
    u32 temp_a6;
    u32 temp_t4;
    u32 temp_t6;
    u32 temp_v0;
    void *temp_a4;
    void *temp_v0_2;
    void *var_a5;

    temp_t8 = *arg0;
    var_a5 = arg0 + 8;
    var_a0 = 0;
    if (temp_t8 > 0) {
        do {
            temp_v0 = M2C_FIELD(var_a5, u32 *, 0);
            temp_a5 = var_a5 + 4;
            temp_a6 = temp_v0 & 0xFF;
            temp_t6 = temp_v0 >> 0x12;
            temp_t4 = (temp_v0 >> 8) & 0x1F;
            temp_a7 = (temp_v0 >> 0xD) & 7;
            if (temp_a6 >= arg2) {
                var_v0 = temp_a7 * temp_t6;
                if (arg3 >= temp_a6) {
                    if (temp_a7 != 1) {
                        var_v0_2 = 0;
                        var_f1 = 0.0f;
                        var_t5 = temp_t4 < 6U;
                        if (M2C_FIELD(var_a5, f32 *, 4) <= fparg0) {
                            var_v1 = temp_a5;
                            do {
                                var_f1 = *var_v1;
                                var_v1 += temp_a7 * 4;
                                var_v0_2 += temp_a7;
                            } while (*var_v1 <= fparg0);
                        }
                        temp_v0_2 = (var_v0_2 * 4) + temp_a5;
                        temp_f0 = (fparg0 - var_f1) / (M2C_FIELD(temp_v0_2, f32 *, 0) - var_f1);
                        temp_f1 = temp_f0 * temp_f0;
                        var_f1_2 = (temp_f1 * temp_f0 * M2C_FIELD(temp_v0_2, f32 *, 4)) + (temp_f1 * M2C_FIELD(temp_v0_2, f32 *, 8)) + (temp_f0 * M2C_FIELD(temp_v0_2, f32 *, 0xC)) + M2C_FIELD(temp_v0_2, f32 *, 0x10);
                    } else {
                        var_f1_2 = M2C_FIELD(var_a5, f32 *, 4);
                        var_t5 = temp_t4 < 6U;
                    }
                    temp_a4 = (temp_a6 * 0x90) + M2C_FIELD(arg1, s32 *, 0xC);
                    M2C_FIELD(temp_a4, s8 *, 0x8C) = 0;
                    if (var_t5 != 0) {
                        switch (temp_t4) {
                        case 0:
                            M2C_FIELD(temp_a4, f32 *, 0) = var_f1_2;
                            break;
                        case 1:
                            M2C_FIELD(temp_a4, f32 *, 4) = var_f1_2;
                            break;
                        case 2:
                            M2C_FIELD(temp_a4, f32 *, 8) = var_f1_2;
                            break;
                        case 3:
                            M2C_FIELD(temp_a4, f32 *, 0x10) = var_f1_2;
                            break;
                        case 4:
                            M2C_FIELD(temp_a4, f32 *, 0x14) = var_f1_2;
                            if (temp_a6 == 0) {
                                M2C_FIELD(temp_a4, f32 *, 0x14) = (f32) (var_f1_2 * M2C_FIELD(arg1, f32 *, 0x21D0));
                            }
                            break;
                        case 5:
                            M2C_FIELD(temp_a4, f32 *, 0x18) = var_f1_2;
                            break;
                        }
                    }
                    goto block_20;
                }
            } else {
block_20:
                var_v0 = temp_a7 * temp_t6;
            }
            var_a0 += 1;
            var_a5 = temp_a5 + (var_v0 * 4);
        } while (var_a0 < temp_t8);
    }
}
