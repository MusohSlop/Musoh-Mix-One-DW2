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
M2C_UNK KPutsSetRGBAll(); /* extern */
M2C_UNK KPutsSpAnimeSet(); /* extern */
void *KspbufSelect();              /* extern */
extern s8 VGT_TAG[];
extern volatile u32 gResV_div;
extern volatile s32 gScreenX;
extern volatile s32 gScreenY;
extern s32 gulClutData;
extern void *gulTexData;
extern s8 kc[];

void KMakeSp(s32 arg0, s32 arg1, s32 arg2) {
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_4;
    s16 temp_a1;
    s16 temp_v0_2;
    s16 temp_v0_4;
    s16 temp_v1;
    s16 temp_v1_2;
    s32 temp_a0_3;
    s32 temp_a2_2;
    s32 temp_a2_4;
    s32 temp_a4;
    s32 temp_a5_2;
    s32 temp_a5_3;
    s32 temp_hi;
    s32 temp_lo;
    s32 temp_v0_3;
    s64 temp_a2;
    s64 temp_a3;
    s64 temp_a5;
    void *temp_a2_3;
    void *temp_s0;
    void *temp_s5;
    void *temp_v0;

    if ((arg2 != 0) || (M2C_FIELD(kc, s32 *, 0x12DE0) != 1)) {
        temp_s5 = kc + 0x10000;
        if (((u32) M2C_FIELD(kc, u32 *, 0x176C4) >= 0x100U) || (M2C_FIELD(((M2C_FIELD(kc, u32 *, 0x176C4) * 0x18) + temp_s5), s32 *, 0x3E80) == 0)) {
            M2C_FIELD(kc, s32 *, 0x12E20) = (s32) M2C_FIELD(kc, s32 *, 0x12E04);
            M2C_FIELD(kc, s32 *, 0x12E24) = (s32) M2C_FIELD(kc, s32 *, 0x12E08);
        } else {
            M2C_FIELD((temp_s5 + (arg0 * 0x10)), u32 *, 0x2E8C) = (u32) M2C_FIELD(kc, u32 *, 0x176C4);
            temp_v0 = KspbufSelect(1, M2C_FIELD(kc, u32 *, 0x176C4), arg0);
            M2C_FIELD(temp_v0, s32 *, 0) = 0x11000000;
            M2C_FIELD(temp_v0, s64 *, 0x10) = (s64) M2C_FIELD(VGT_TAG, s64 *, 0);
            M2C_FIELD(temp_v0, s32 *, 0xC) = 0x50000008;
            temp_a5 = ((0x80100006 << 0x10) | 0xA944) << 0x10;
            M2C_FIELD(temp_v0, s32 *, 4) = 0;
            temp_s0 = temp_v0 + 0x20;
            M2C_FIELD(temp_v0, s64 *, 0x18) = (s64) M2C_FIELD(VGT_TAG, s64 *, 8);
            M2C_FIELD(temp_v0, s32 *, 8) = 0;
            temp_a4 = (((u64) M2C_FIELD(gulTexData, u64 *, 0x40) >> 6) | temp_a5) & ((((0xFFF8001F << 0x10) | 0xFFFF) << 0x10) | 0xFFFF);
            temp_a2 = ((u64) M2C_FIELD(((M2C_FIELD(kc, s32 *, 0x12E0C) << 5) + gulClutData), u64 *, 0x2300) >> 6) << 0x25;
            temp_a3 = temp_a4 | temp_a2;
            M2C_FIELD(temp_v0, s64 *, 0x20) = temp_a3;
            M2C_FIELD(temp_s0, s64 *, 8) = 0x31C;
            KPutsSetRGBAll(temp_s0, M2C_FIELD(kc, s32 *, 0x12E14), temp_a2, temp_a3, temp_a4, temp_a5, 0x31C);
            M2C_FIELD(temp_s0, s32 *, 0x6C) = 0xFFFF;
            M2C_FIELD(temp_s0, s32 *, 0x24) = 0xFFFF;
            M2C_FIELD(temp_s0, s32 *, 0x3C) = 0xFFFF;
            M2C_FIELD(temp_s0, s32 *, 0x54) = 0xFFFF;
            temp_a5_2 = gScreenY + M2C_FIELD(kc, s32 *, 0x12E30) + ((u32) (M2C_FIELD(kc, s32 *, 0x12E24) * M2C_FIELD(kc, s32 *, 0x12E1C)) / (u32) gResV_div) + M2C_FIELD(kc, s32 *, 0x12DF0);
            temp_a2_2 = gScreenX + M2C_FIELD(kc, s32 *, 0x12E2C) + (M2C_FIELD(kc, s32 *, 0x12E20) * M2C_FIELD(kc, u32 *, 0x12E18)) + M2C_FIELD(kc, s32 *, 0x12DEC);
            temp_a0 = temp_a2_2 * 0x10;
            M2C_FIELD(temp_s0, s16 *, 0x50) = temp_a0;
            M2C_FIELD(temp_s0, s16 *, 0x20) = temp_a0;
            temp_a0_2 = temp_a5_2 * 0x10;
            temp_v0_2 = (((M2C_FIELD(kc, s32 *, 0x12E04) - M2C_FIELD(kc, s32 *, 0x12E20)) * M2C_FIELD(kc, u32 *, 0x12E18)) + temp_a2_2) * 0x10;
            M2C_FIELD(temp_s0, s16 *, 0x3A) = temp_a0_2;
            M2C_FIELD(temp_s0, s16 *, 0x22) = temp_a0_2;
            M2C_FIELD(temp_s0, s16 *, 0x68) = temp_v0_2;
            M2C_FIELD(temp_s0, s16 *, 0x38) = temp_v0_2;
            temp_v1 = ((((M2C_FIELD(kc, s32 *, 0x12E08) - M2C_FIELD(kc, s32 *, 0x12E24)) + 1) * ((u32) M2C_FIELD(kc, u32 *, 0x12E18) / (u32) gResV_div)) + temp_a5_2) * 0x10;
            temp_a2_3 = temp_s5 + (M2C_FIELD(kc, u32 *, 0x176C4) * 0x18);
            M2C_FIELD(temp_s0, s16 *, 0x6A) = temp_v1;
            M2C_FIELD(temp_s0, s16 *, 0x52) = temp_v1;
            temp_a0_3 = M2C_FIELD(temp_a2_3, s32 *, 0x3E90);
            temp_v0_3 = M2C_FIELD(temp_a2_3, s32 *, 0x3E94);
            temp_hi = temp_a0_3 % 42;
            temp_lo = temp_a0_3 / 42;
            temp_a2_4 = (temp_hi * 0x18) + 1;
            temp_a5_3 = (temp_lo * 0x18) + 1;
            temp_a1 = temp_a2_4 * 0x10;
            M2C_FIELD(temp_s0, s16 *, 0x48) = temp_a1;
            M2C_FIELD(temp_s0, s16 *, 0x18) = temp_a1;
            temp_v0_4 = (temp_a5_3 + (((((temp_v0_3 / 42) - temp_lo) * 0x18) + 0x18) - 2)) * 0x10;
            M2C_FIELD(temp_s0, s16 *, 0x62) = temp_v0_4;
            M2C_FIELD(temp_s0, s16 *, 0x4A) = temp_v0_4;
            temp_a0_4 = temp_a5_3 * 0x10;
            M2C_FIELD(temp_s0, s16 *, 0x32) = temp_a0_4;
            temp_v1_2 = (temp_a2_4 + (((((temp_v0_3 % 42) - temp_hi) * 0x18) + 0x18) - 2)) * 0x10;
            M2C_FIELD(temp_s0, s16 *, 0x1A) = temp_a0_4;
            M2C_FIELD(temp_s0, s16 *, 0x60) = temp_v1_2;
            M2C_FIELD(temp_s0, s16 *, 0x30) = temp_v1_2;
            if (arg1 != 0) {
                KPutsSpAnimeSet(M2C_FIELD(kc, u32 *, 0x176C4), 1, arg1, 0, 0, 0, 0, 0, 0);
            }
            M2C_FIELD(kc, u32 *, 0x176C4) = (u32) (M2C_FIELD(kc, u32 *, 0x176C4) + 1);
            M2C_FIELD(kc, s32 *, 0x12E24) = (s32) M2C_FIELD(kc, s32 *, 0x12E08);
            M2C_FIELD(kc, s32 *, 0x12E20) = (s32) M2C_FIELD(kc, s32 *, 0x12E04);
        }
    }
}
