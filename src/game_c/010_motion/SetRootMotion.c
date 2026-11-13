/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int s128 __attribute__((mode(TI)));
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

void SetRootMotion(s32 *arg0, void *arg1, f32 fparg0) {
    f32 *temp_a3;
    f32 *var_a0;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f1;
    s32 temp_a4;
    s32 temp_t6;
    s32 var_a2;
    s32 var_a5;
    s32 var_a7;
    s32 var_t4;
    s32 var_v0;
    u32 temp_v0;
    u32 temp_v1;
    void *temp_v0_2;
    void *var_a3;

    temp_t6 = *arg0;
    var_a3 = arg0 + 8;
    var_a2 = 0;
    var_t4 = 0;
    if (temp_t6 > 0) {
loop_2:
        temp_v0 = M2C_FIELD(var_a3, u32 *, 0);
        temp_a3 = var_a3 + 4;
        temp_v1 = (temp_v0 >> 8) & 0x1F;
        temp_a4 = (temp_v0 >> 0xD) & 7;
        if (!(temp_v0 & 0xFF)) {
            var_f0 = M2C_FIELD(var_a3, f32 *, 4);
            if (temp_a4 == 1) {
                var_a7 = var_a2 + 1;
                var_a5 = temp_v1 < 6U;
            } else {
                var_a7 = var_a2 + 1;
                var_f1 = 0.0f;
                var_v0 = 0;
                var_a5 = temp_v1 < 6U;
                if (var_f0 <= fparg0) {
                    var_a0 = temp_a3;
                    do {
                        var_f1 = *var_a0;
                        var_a0 += temp_a4 * 4;
                        var_v0 += temp_a4;
                    } while (*var_a0 <= fparg0);
                }
                temp_v0_2 = (var_v0 * 4) + temp_a3;
                temp_f0 = (fparg0 - var_f1) / (M2C_FIELD(temp_v0_2, f32 *, 0) - var_f1);
                temp_f1 = temp_f0 * temp_f0;
                var_f0 = (temp_f1 * temp_f0 * M2C_FIELD(temp_v0_2, f32 *, 4)) + (temp_f1 * M2C_FIELD(temp_v0_2, f32 *, 8)) + (temp_f0 * M2C_FIELD(temp_v0_2, f32 *, 0xC)) + M2C_FIELD(temp_v0_2, f32 *, 0x10);
            }
            M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), s8 *, 0x8C) = 0;
            if (var_a5 != 0) {
                switch (temp_v1) {
                case 0:
                    *(f32 *)M2C_FIELD(arg1, void **, 0xC) = var_f0;
                    break;
                case 1:
                    M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), f32 *, 4) = var_f0;
                    break;
                case 2:
                    M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), f32 *, 8) = var_f0;
                    break;
                case 3:
                    M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), f32 *, 0x10) = var_f0;
                    break;
                case 4:
                    M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), f32 *, 0x14) = var_f0;
                    break;
                case 5:
                    M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), f32 *, 0x18) = var_f0;
                    break;
                }
            }
            var_a2 = var_a7;
            if (var_a2 < 6) {
                goto block_18;
            }
        } else {
block_18:
            var_t4 += 1;
            var_a3 = temp_a3 + (temp_a4 * (temp_v0 >> 0x12) * 4);
            if (var_t4 < temp_t6) {
                goto loop_2;
            }
        }
    }
}
