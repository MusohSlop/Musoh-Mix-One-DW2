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
M2C_UNK IncreaseSpecialPower();      /* extern */
M2C_UNK RenewItemResult();             /* extern */

void check_status(void *arg0) {
    f32 temp_f1;
    s16 temp_a0;
    s16 temp_v0_2;
    s16 temp_v0_4;
    s16 temp_v1;
    s32 *temp_v1_3;
    u16 temp_v0;
    u8 temp_v0_3;
    void *temp_s0;
    void *temp_v1_2;

    temp_s0 = arg0 + 0x50;
    if (!(M2C_FIELD(temp_s0, u16 *, 0x198) & 0x10)) {
        temp_v1 = M2C_FIELD(temp_s0, s16 *, 0x3C);
        if (temp_v1 != 0x4C) {
            if (temp_v1 < 0x80) {
                goto block_18;
            }
            temp_v1_2 = M2C_FIELD(temp_s0, void **, 0x2C);
            if (!(M2C_FIELD(temp_v1_2, u16 *, 4) & 8)) {
                goto block_18;
            }
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x50);
            if (!((f32) M2C_FIELD(temp_v1_2, u8 *, 0xA) <= temp_f1)) {
                goto block_18;
            }
            if (!(temp_f1 <= (f32) M2C_FIELD(temp_v1_2, u8 *, 0xB))) {
block_18:
                temp_a0 = M2C_FIELD(arg0, s16 *, 0x10);
                if ((((s32) (M2C_FIELD(arg0, s16 *, 0xC) * 0x64) / temp_a0) < 0x1E) && (M2C_FIELD(arg0, s16 *, 0x12) < temp_a0)) {
                    temp_v0 = M2C_FIELD(temp_s0, u16 *, 0x1B6) + 1;
                    M2C_FIELD(temp_s0, u16 *, 0x1B6) = temp_v0;
                    if (!(temp_v0 & 3)) {
                        IncreaseSpecialPower(arg0, 1);
                    }
                }
            } else {
                goto block_17;
            }
        } else {
block_17:
            temp_v0_2 = M2C_FIELD(arg0, s16 *, 0x12) - 1;
            M2C_FIELD(arg0, s16 *, 0x12) = (s16) ((temp_v0_2 <= -1) ? 0 : temp_v0_2);
        }
    } else {
        M2C_FIELD(arg0, s16 *, 0x12) = (s16) (u16) M2C_FIELD(arg0, s16 *, 0x10);
    }
    temp_v1_3 = M2C_FIELD(temp_s0, s32 **, 0x24);
    if (*temp_v1_3 & 0x80) {
        M2C_FIELD(temp_s0, u16 *, 0x1B0) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x1B0) + 1);
    } else {
        M2C_FIELD(temp_s0, u16 *, 0x1B0) = 0U;
    }
    if ((M2C_FIELD(temp_s0, s16 *, 0x3C) == 0x4D) && (M2C_FIELD(arg0, f32 *, 0x50) == 0.0f)) {
        temp_v0_3 = M2C_FIELD(arg0, u8 *, 0x1E);
        M2C_FIELD(temp_s0, f32 *, 8) = (f32) (1.0f / (150000.0f / (f32) (temp_v0_3 * temp_v0_3)));
    }
    if (!(*temp_v1_3 & 0x40)) {
        if ((s16) (u16) M2C_FIELD(temp_s0, s16 *, 0x3C) != 0x33) {
            M2C_FIELD(temp_s0, u16 *, 0x1B2) = 0U;
        } else {
            goto block_32;
        }
    } else {
block_32:
        temp_v0_4 = M2C_FIELD(temp_s0, u16 *, 0x1B2) + 1;
        M2C_FIELD(temp_s0, u16 *, 0x1B2) = (u16) temp_v0_4;
        if (temp_v0_4 == 1) {
            M2C_FIELD(temp_s0, u16 *, 0x1B4) = 0U;
        }
        if (M2C_FIELD(temp_s0, s32 *, 0x194) & 0x3F) {
            M2C_FIELD(temp_s0, u16 *, 0x1B4) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x1B4) + 1);
        }
    }
    RenewItemResult(arg0, temp_v1_3);
}
