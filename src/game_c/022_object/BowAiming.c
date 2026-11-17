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
extern void BowLockOn(void *player);
extern s8 gstatus[];

void BowAiming(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 negative_limit;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(temp_a1, s16 *, 0x3C) == 0x4C) {
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
        goto block_8;
    }
    if (M2C_FIELD(arg0, s64 *, 8) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
block_8:
        temp_f1 = M2C_FIELD(temp_a1, f32 *, 0x1D0);
        if (M2C_FIELD(gstatus, s32 *, 0x48) == 1) {
            var_f1 = temp_f1 - ((((f32) M2C_FIELD(arg0, s32 *, 0xC) / 127.0f) * 3.1415927f) / 180.0f);
        } else {
            var_f1 = temp_f1 + ((((f32) M2C_FIELD(arg0, s32 *, 0xC) / 127.0f) * 3.1415927f) / 180.0f);
        }
        M2C_FIELD(temp_a1, f32 *, 0x1D0) = var_f1;
        temp_f0 = M2C_FIELD(temp_a1, f32 *, 0x40);
        temp_f2 = M2C_FIELD(temp_a1, f32 *, 0x1D0) - temp_f0;
        if (temp_f2 > 3.1415927f) {
            var_f1_2 = temp_f2 - 6.2831855f;
        } else {
            var_f1_2 = temp_f2;
            if (var_f1_2 <= -3.1415927f) {
                var_f1_2 += 6.2831855f;
            }
        }
        if (var_f1_2 < -0.5235988f) {
            temp_f2_2 = temp_f0 - 0.5235988f;
            if (temp_f2_2 > 3.1415927f) {
                var_f1_3 = temp_f2_2 - 6.2831855f;
            } else {
                var_f1_3 = temp_f2_2;
                negative_limit = -3.1415927f;
                goto block_23;
            }
            goto block_25;
        }
        if (var_f1_2 > 0.5235988f) {
            var_f1_3 = temp_f0 + 0.5235988f;
            if (var_f1_3 > 3.1415927f) {
                var_f1_3 -= 6.2831855f;
            } else {
                negative_limit = -3.1415927f;
block_23:
                if (var_f1_3 <= negative_limit) {
                    var_f1_3 += 6.2831855f;
                }
            }
block_25:
            M2C_FIELD(temp_a1, f32 *, 0x1D0) = var_f1_3;
        }
        temp_f2_3 = M2C_FIELD(temp_a1, f32 *, 0x44);
        temp_f1_2 = M2C_FIELD(temp_a1, f32 *, 0x1D4) + ((((f32) (s32) M2C_FIELD(arg0, s64 *, 8) / 127.0f) * 3.1415927f) / 180.0f);
        temp_f2_4 = temp_f1_2 - temp_f2_3;
        M2C_FIELD(temp_a1, f32 *, 0x1D4) = temp_f1_2;
        if (temp_f2_4 > 3.1415927f) {
            var_f1_4 = temp_f2_4 - 6.2831855f;
        } else {
            var_f1_4 = temp_f2_4;
            if (var_f1_4 <= -3.1415927f) {
                var_f1_4 += 6.2831855f;
            }
        }
        if (var_f1_4 < -0.7853982f) {
            var_f2 = temp_f2_3 - 0.7853982f;
            if (var_f2 > 3.1415927f)
                goto block_35;
            goto block_36;
        }
        if (var_f1_4 > 0.7853982f) {
            var_f2 = temp_f2_3 + 0.7853982f;
            if (var_f2 > 3.1415927f) {
block_35:
                var_f2 -= 6.2831855f;
            } else {
block_36:
                if (var_f2 <= -3.1415927f) {
                    var_f2 += 6.2831855f;
                }
            }
block_38:
            M2C_FIELD(temp_a1, f32 *, 0x1D4) = var_f2;
        }
        return;
    }
    BowLockOn(arg0);
}
