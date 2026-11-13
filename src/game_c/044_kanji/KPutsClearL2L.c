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
M2C_UNK KPutsSpAnimeSet(); /* extern */
extern s8 D_0041e494[];
extern s8 D_00423538[];
extern s8 kc[];

void KPutsClearL2L(u32 arg0) {
    s32 temp_v0;
    u32 *temp_a0_2;
    u32 temp_s1;
    u32 temp_s4;
    u32 var_a0;
    u32 var_s0;
    void *temp_a0;
    void *temp_v0_2;
    void *temp_v1;

    temp_s4 = arg0 >> 0x10;
    temp_s1 = arg0 & 0xFFFF;
    if (temp_s1 < 0x100U) {
        temp_v0 = temp_s1 * 0x10;
        temp_a0 = kc + 0x10000;
        if (M2C_FIELD((temp_a0 + temp_v0), s32 *, 0x2E80) != 0) {
            temp_a0_2 = kc + 0x12E8C + temp_v0;
            var_s0 = M2C_FIELD((temp_a0 + temp_v0), u32 *, 0x2E88);
            if ((u32) *temp_a0_2 >= var_s0) {
                var_a0 = var_s0;
                do {
                    var_s0 += 1;
                    KPutsSpAnimeSet(var_a0, 2, 0xC, 0, 0, 0, 0, 0, 0);
                    var_a0 = var_s0;
                } while ((u32) *temp_a0_2 >= var_s0);
            }
            if ((1 != 0) && (*(kc + 0x6E70 + 0x12E80 + temp_v0) != 0)) {
                temp_v1 = (temp_s1 * 0x28) + D_00423538;
                M2C_FIELD(temp_v1, s32 *, 0) = 1;
                M2C_FIELD(temp_v1, s32 *, 4) = 3;
                M2C_FIELD(temp_v1, s32 *, 0x20) = 0xC;
                M2C_FIELD(temp_v1, s32 *, 0x24) = 0;
            }
        }
    }
    if ((temp_s4 < 4U) && (*(kc + 0x12E40 + (temp_s4 * 0x10)) != 0)) {
        temp_v0_2 = (temp_s4 * 0x28) + D_0041e494;
        M2C_FIELD(temp_v0_2, s32 *, 8) = 0x30;
        M2C_FIELD(temp_v0_2, s32 *, 0x10) = 1;
        M2C_FIELD(temp_v0_2, s32 *, 0x20) = 0xC;
        M2C_FIELD(temp_v0_2, s32 *, 0x24) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0) = 1;
        M2C_FIELD(temp_v0_2, s32 *, 4) = 1;
        M2C_FIELD(temp_v0_2, s32 *, 0xC) = 0;
    }
}
