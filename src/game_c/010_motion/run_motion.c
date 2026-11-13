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
M2C_UNK RunFaceMotion();                      /* extern */
M2C_UNK run_frame_motion(s32, void *, s32, s32, s32, f32); /* extern */
M2C_UNK set_interpolate_motion(); /* extern */

void run_motion(void *arg0, void *arg1) {
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    s32 temp_a0;
    s32 var_a2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a4;
    s32 var_s2;
    s32 var_s4;
    void *var_a0;
    void *var_a1;
    void *var_v1;

    if (M2C_FIELD(arg1, s32 *, 0x21D8) == 0) {
        var_s2 = 0x21;
        var_a4 = *M2C_FIELD(arg0, s32 **, 0x24) & 0x4000;
    } else {
        var_a4 = 0;
        var_s2 = M2C_FIELD(arg1, s16 *, 0x22) - 1;
    }
    temp_f20 = M2C_FIELD(arg0, f32 *, 0);
    var_s4 = 0;
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x30);
    if (temp_f20 < 0.0f) {
        var_a2 = 0;
        if (M2C_FIELD(arg1, s8 *, 0x27) == 0) {
            var_s4 = 1;
            set_interpolate_motion(temp_a0, arg1, 0, var_s2, var_a4, 0);
            var_a2 = 0;
        }
        temp_f12 = -temp_f20;
        var_a0 = M2C_FIELD(arg1, s32 *, 0xC) + (0 * 0x90);
        if (var_s2 >= 0) {
            do {
                var_a3 = 0;
                var_a1 = var_a0 + 0x10;
loop_9:
                var_a3 += 1;
                if (((s32) M2C_FIELD(var_a0, u8 *, 0x8D) >> (var_a3 + 3)) & 1) {
                    temp_f1 = M2C_FIELD(var_a1, f32 *, 0);
                    M2C_FIELD(var_a1, f32 *, 0) = (f32) (temp_f1 + ((M2C_FIELD(var_a1, f32 *, 0x20) - temp_f1) / temp_f12));
                }
                var_a1 += 4;
                if (var_a3 < 3) {
                    goto loop_9;
                }
                var_a3_2 = 0;
                var_v1 = var_a0;
loop_13:
                var_a3_2 += 1;
                if (((s32) M2C_FIELD(var_a0, u8 *, 0x8D) >> var_a3_2) & 1) {
                    temp_f1_2 = M2C_FIELD(var_v1, f32 *, 0);
                    M2C_FIELD(var_v1, f32 *, 0) = (f32) (temp_f1_2 + ((M2C_FIELD(var_v1, f32 *, 0x20) - temp_f1_2) / temp_f12));
                }
                var_v1 += 4;
                if (var_a3_2 < 3) {
                    goto loop_13;
                }
                M2C_FIELD(var_a0, s8 *, 0x8C) = 0;
                var_a2 += 1;
                var_a0 += 0x90;
            } while (var_s2 >= var_a2);
        }
    } else {
        run_frame_motion(temp_a0, arg1, 0, var_s2, var_a4, temp_f20);
    }
    if (var_s4 != 0) {
        M2C_FIELD(arg1, s8 *, 0x27) = 1;
    }
    if (M2C_FIELD(arg0, f32 *, 0) >= 0.0f) {
        M2C_FIELD(arg1, s8 *, 0x27) = 0;
    }
    RunFaceMotion(arg1);
}
