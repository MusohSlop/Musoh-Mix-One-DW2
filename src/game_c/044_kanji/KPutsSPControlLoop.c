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
s32 KspbufSelect();                /* extern */
extern s8 D_0041e538[];
extern volatile s32 gScreenX;
extern volatile s32 gScreenY;
extern s8 kc[];

void KPutsSPControlLoop(s32 arg0) {
    s16 temp_a2;
    s16 temp_a3_3;
    s16 temp_a4_2;
    s16 temp_a5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_a4;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a4;
    s32 var_v1;
    void *temp_a7;
    void *temp_s0;

    temp_s0 = (arg0 * 0x50) + D_0041e538;
    if ((M2C_FIELD(kc, s32 *, 0x176C4) != 0) && (M2C_FIELD(temp_s0, s32 *, 0) != 0)) {
        temp_a7 = KspbufSelect(1, arg0, arg0) + 0x20;
        temp_a4 = M2C_FIELD(temp_s0, s32 *, 8);
        temp_v0 = M2C_FIELD(temp_s0, s32 *, 0x10);
        temp_a0 = M2C_FIELD(temp_s0, s32 *, 0xC);
        temp_a3 = M2C_FIELD(temp_s0, s32 *, 0x24);
        if ((temp_v0 >= temp_a3) && ((temp_a3 + 0x280) >= temp_a4)) {
            var_a4 = (gScreenX + temp_a4) - temp_a3;
            var_v1 = gScreenY + temp_a0;
        } else {
            temp_v1 = M2C_FIELD(temp_s0, s32 *, 0x24);
            temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 0x20);
            if ((temp_a0_2 < (temp_v1 + 0x280)) && (temp_a3_2 = M2C_FIELD(temp_s0, s32 *, 8), ((temp_a3_2 < 0x280) != 0))) {
                var_a4 = gScreenX + temp_a3_2 + (temp_a0_2 - temp_v1);
                var_v1 = gScreenY + M2C_FIELD(temp_s0, s32 *, 0xC);
            } else {
                var_a4 = gScreenX + 0x280;
                var_v1 = gScreenY + M2C_FIELD(temp_s0, s32 *, 0xC);
            }
        }
        M2C_FIELD(temp_a7, s32 *, 0x6C) = 0xFFFF;
        M2C_FIELD(temp_a7, s32 *, 0x24) = 0xFFFF;
        temp_a5 = var_v1 * 0x10;
        M2C_FIELD(temp_a7, s32 *, 0x3C) = 0xFFFF;
        M2C_FIELD(temp_a7, s32 *, 0x54) = 0xFFFF;
        temp_a3_3 = (var_a4 + (temp_v0 - temp_a4)) * 0x10;
        temp_a2 = (var_v1 + (M2C_FIELD(temp_s0, s32 *, 0x14) - temp_a0)) * 0x10;
        temp_a4_2 = var_a4 * 0x10;
        temp_a0_3 = M2C_FIELD(temp_s0, s32 *, 0x20);
        M2C_FIELD(temp_a7, s16 *, 0x3A) = temp_a5;
        M2C_FIELD(temp_a7, s16 *, 0x50) = temp_a4_2;
        M2C_FIELD(temp_a7, s16 *, 0x68) = temp_a3_3;
        M2C_FIELD(temp_a7, s16 *, 0x6A) = temp_a2;
        M2C_FIELD(temp_a7, s16 *, 0x20) = temp_a4_2;
        M2C_FIELD(temp_a7, s16 *, 0x22) = temp_a5;
        M2C_FIELD(temp_a7, s16 *, 0x38) = temp_a3_3;
        M2C_FIELD(temp_a7, s16 *, 0x52) = temp_a2;
        M2C_FIELD(temp_s0, s32 *, 0x24) = (s32) ((s32) (M2C_FIELD(temp_s0, s32 *, 0x24) + M2C_FIELD(temp_s0, s32 *, 0x1C)) % (s32) ((temp_a0_3 <= 0) ? 1 : temp_a0_3));
    }
}
