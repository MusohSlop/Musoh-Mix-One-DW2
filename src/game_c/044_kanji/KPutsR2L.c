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
s32 KPutsMain();               /* extern */
s32 KPutsSeatSub(); /* extern */
M2C_UNK KPutsSpAnimeSet(); /* extern */
M2C_UNK KWindowCentering();                      /* extern */
extern s8 D_00423538[];
extern volatile s32 gResV_div;
extern s8 kc[];

s32 KPutsR2L(s32 arg0, u32 arg1) {
    s32 temp_s4;
    s32 temp_s6;
    s32 temp_v0;
    u32 *temp_a0;
    u32 temp_s3;
    u32 var_a0;
    u32 var_s0;
    void *temp_s1;
    void *temp_v1;

    temp_s1 = kc + 0x10000;
    temp_s3 = arg1 & 0xFFFF;
    M2C_FIELD(kc, s32 *, 0x12DEC) = 0;
    M2C_FIELD(kc, s32 *, 0x12DF0) = 0;
    M2C_FIELD(kc, s32 *, 0x12E04) = 0;
    M2C_FIELD(kc, s32 *, 0x12E08) = 0;
    M2C_FIELD(kc, s32 *, 0x12E30) = (s32) ((s32) (M2C_FIELD(kc, s32 *, 0x12E30) * gResV_div) / (s32) gResV_div);
    KWindowCentering(gResV_div);
    temp_s6 = KPutsMain(arg0, 0xC, 0x100);
    temp_s4 = KPutsSeatSub(arg1 >> 0x10, 0, (s32) ((M2C_FIELD(kc, s32 *, 0x12E30) * gResV_div) - 0x10) / (s32) gResV_div, 0x280, (s32) (((M2C_FIELD(kc, s32 *, 0x12E08) + 1) * M2C_FIELD(kc, s32 *, 0x12E1C)) + 0x20) / (s32) gResV_div, 0x10);
    temp_v0 = temp_s3 * 0x10;
    if ((temp_s3 < 0x100U) && (M2C_FIELD((temp_s1 + temp_v0), s32 *, 0x2E80) != 0)) {
        temp_a0 = kc + 0x12E8C + temp_v0;
        var_s0 = M2C_FIELD((temp_s1 + temp_v0), u32 *, 0x2E88);
        if ((u32) *temp_a0 >= var_s0) {
            var_a0 = var_s0;
            do {
                var_s0 += 1;
                KPutsSpAnimeSet(var_a0, 2, 0xC, 0, 0, 0, 0, 0, 0);
                var_a0 = var_s0;
            } while ((u32) *temp_a0 >= var_s0);
        }
        if ((1 != 0) && (*(kc + 0x6E70 + 0x12E80 + temp_v0) != 0)) {
            temp_v1 = (temp_s3 * 0x28) + D_00423538;
            M2C_FIELD(temp_v1, s32 *, 0) = 1;
            M2C_FIELD(temp_v1, s32 *, 4) = 3;
            M2C_FIELD(temp_v1, s32 *, 0x20) = 0xC;
            M2C_FIELD(temp_v1, s32 *, 0x24) = 0;
        }
    }
    return (temp_s4 << 0x10) | temp_s6;
}
