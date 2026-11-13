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
M2C_UNK memcpy();                /* extern */
M2C_UNK memset();               /* extern */
extern s8 D_00416e70[];
extern s8 D_0041acf0[];
extern s8 D_0041e538[];
extern s8 kc[];
extern u32 tmpno;

void KPutsVifcodeSort(void) {
    u32 sp0;
    u32 *sp4;
    s32 *temp_s3;
    s32 *var_a0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s6;
    s32 temp_v0_2;
    s32 var_a1_2;
    u32 *temp_a4;
    u32 *temp_s2;
    u32 *temp_v1;
    u32 *var_a1;
    u32 *var_a2;
    u32 *var_v1;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a1;
    u32 temp_a7;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_v0;
    u32 temp_v0_3;
    u32 temp_v0_4;
    u32 var_a3;
    u32 var_a5;
    u32 var_s5;
    u32 var_s5_2;
    u32 var_s5_3;

    var_a0 = kc + 0x12E80;
    var_a1 = &tmpno;
    var_s5 = 0;
    M2C_FIELD(kc, s32 *, 0x176C4) = 0;
    sp0 = 0;
    do {
        if (*var_a0 != 0) {
            *var_a1 = var_s5;
            var_a1 += 4;
            sp0 += 1;
        }
        var_s5 += 1;
        var_a0 += 0x10;
    } while (var_s5 < 0x100U);
    temp_a0 = sp0 - 1;
    if (sp0 != 0) {
        var_s5_2 = 0;
        if (temp_a0 != 0) {
            var_a1_2 = 0 * 4;
            do {
                var_a3 = var_s5_2 + 1;
                temp_a7 = var_a3;
                var_a5 = *(D_00416e70 + 0x2E88 + (*(var_a1_2 + &tmpno) * 0x10));
                if (var_a3 < sp0) {
                    temp_a4 = var_a1_2 + &tmpno;
                    var_a2 = &(&tmpno)[temp_a7];
                    do {
                        temp_a1 = *var_a2;
                        temp_a0_2 = *(D_00416e70 + 0x2E88 + (temp_a1 * 0x10));
                        if (temp_a0_2 < var_a5) {
                            temp_v0 = *temp_a4;
                            var_a5 = temp_a0_2;
                            *temp_a4 = temp_a1;
                            *var_a2 = temp_v0;
                        }
                        var_a3 += 1;
                        var_a2 += 4;
                    } while (var_a3 < sp0);
                }
                var_s5_2 = temp_a7;
                var_a1_2 = var_s5_2 * 4;
            } while (var_s5_2 < temp_a0);
        }
        var_s5_3 = 0;
        if (sp0 != 0) {
            sp4 = &tmpno;
            var_v1 = &tmpno;
            do {
                temp_v0_2 = *var_v1 * 0x10;
                temp_s3 = D_00416e70 + 0x2E8C + temp_v0_2;
                temp_s2 = D_00416e70 + 0x2E88 + temp_v0_2;
                temp_s6 = *temp_s3;
                temp_s0 = *temp_s2;
                temp_s1 = (temp_s6 - temp_s0) + 1;
                if (temp_s0 != M2C_FIELD(D_00416e70, u32 *, 0x76C4)) {
                    memcpy(D_0041acf0 + (M2C_FIELD(D_00416e70, u32 *, 0x76C4) * 0x18), D_0041acf0 + (temp_s0 * 0x18), temp_s1 * 0x18);
                    memcpy(D_0041e538 + (M2C_FIELD(D_00416e70, u32 *, 0x76C4) * 0x50), D_0041e538 + (temp_s0 * 0x50), temp_s1 * 0x50);
                    *temp_s2 = M2C_FIELD(D_00416e70, u32 *, 0x76C4);
                    temp_v0_3 = M2C_FIELD(D_00416e70, u32 *, 0x76C4) + temp_s1;
                    M2C_FIELD(D_00416e70, u32 *, 0x76C4) = temp_v0_3;
                    *temp_s3 = temp_v0_3 - 1;
                    temp_s0_2 = (temp_s0 < (u32) M2C_FIELD(D_00416e70, u32 *, 0x76C4)) ? M2C_FIELD(D_00416e70, u32 *, 0x76C4) : temp_s0;
                    temp_s1_2 = (temp_s6 - temp_s0_2) + 1;
                    memset(D_0041acf0 + (temp_s0_2 * 0x18), 0, temp_s1_2 * 0x18);
                    memset(D_0041e538 + (temp_s0_2 * 0x50), 0, temp_s1_2 * 0x50);
                } else {
                    *temp_s2 = temp_s0;
                    temp_v0_4 = M2C_FIELD(D_00416e70, u32 *, 0x76C4) + temp_s1;
                    M2C_FIELD(D_00416e70, u32 *, 0x76C4) = temp_v0_4;
                    *temp_s3 = temp_v0_4 - 1;
                }
                var_s5_3 += 1;
                temp_v1 = sp4 + 4;
                sp4 = temp_v1;
                var_v1 = temp_v1;
            } while (var_s5_3 < sp0);
        }
    }
}
