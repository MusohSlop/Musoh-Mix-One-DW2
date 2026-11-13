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
M2C_UNK run_frame_motion(s32, void *, s32, s32, f32); /* extern */
M2C_UNK set_interpolate_motion(s32, void *, s32, s32, M2C_UNK, f32); /* extern */

void RunFaceMotion(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s5;
    s32 var_v1;
    void *temp_s4;
    void *var_a0;
    void *var_a3;
    void *var_s1;
    void *var_v1_2;

    temp_s4 = arg0 + 0x2140;
    if (M2C_FIELD(arg0, s32 *, 0x21D8) != 1) {
        var_v1 = 0;
        var_s1 = temp_s4;
        if (M2C_FIELD(temp_s4, s32 *, 0x80) > 0) {
            do {
                temp_f12 = M2C_FIELD(var_s1, f32 *, 0);
                if (temp_f12 < 0.0f) {
                    var_s5 = 0;
                    temp_a0 = M2C_FIELD(var_s1, s32 *, 8);
                    temp_s0 = M2C_FIELD(var_s1, s32 *, 0x10);
                    temp_s2 = M2C_FIELD(var_s1, s32 *, 0x14);
                    if (temp_f12 < 0.0f) {
                        var_a2 = temp_s0;
                        if (M2C_FIELD(var_s1, s32 *, 0xC) == 0) {
                            var_s5 = 1;
                            set_interpolate_motion(temp_a0, arg0, var_a2, temp_s2, 0, M2C_FIELD(var_s1, f32 *, 4));
                            var_a2 = temp_s0;
                        }
                        var_a3 = M2C_FIELD(arg0, s32 *, 0xC) + (var_a2 * 0x90);
                        if (temp_s2 >= var_a2) {
                            do {
                                var_a2 += 1;
                                var_a1 = 0;
                                var_a0 = var_a3 + 0x10;
loop_10:
                                var_a1 += 1;
                                if (((s32) M2C_FIELD(var_a3, u8 *, 0x8D) >> (var_a1 + 3)) & 1) {
                                    temp_f0 = M2C_FIELD(var_a0, f32 *, 0);
                                    M2C_FIELD(var_a0, f32 *, 0) = (f32) (temp_f0 + ((M2C_FIELD(var_a0, f32 *, 0x20) - temp_f0) / -temp_f12));
                                }
                                var_a0 += 4;
                                if (var_a1 < 3) {
                                    goto loop_10;
                                }
                                var_a1_2 = 0;
                                var_v1_2 = var_a3;
loop_14:
                                var_a1_2 += 1;
                                if (((s32) M2C_FIELD(var_a3, u8 *, 0x8D) >> var_a1_2) & 1) {
                                    temp_f0_2 = M2C_FIELD(var_v1_2, f32 *, 0);
                                    M2C_FIELD(var_v1_2, f32 *, 0) = (f32) (temp_f0_2 + ((M2C_FIELD(var_v1_2, f32 *, 0x20) - temp_f0_2) / -temp_f12));
                                }
                                var_v1_2 += 4;
                                if (var_a1_2 < 3) {
                                    goto loop_14;
                                }
                                M2C_FIELD(var_a3, s8 *, 0x8C) = 0;
                                var_a3 += 0x90;
                            } while (temp_s2 >= var_a2);
                        }
                    } else {
                        run_frame_motion(temp_a0, arg0, temp_s0, temp_s2, temp_f12);
                    }
                    if (var_s5 != 0) {
                        M2C_FIELD(var_s1, s32 *, 0xC) = 1;
                    }
                    M2C_FIELD(var_s1, f32 *, 0) = (f32) (M2C_FIELD(var_s1, f32 *, 0) + 1.0f);
                }
                var_v1 += 1;
                var_s1 += 0x20;
            } while (var_v1 < M2C_FIELD(temp_s4, s32 *, 0x80));
        }
    }
}
