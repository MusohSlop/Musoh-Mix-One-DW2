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
s32 Kajyuu();           /* extern */
s32 KspbufSelect();                /* extern */
extern s8 D_0041e560[];
extern s8 kc[];

void KPutsSPControlLeftFade(s32 arg0) {
    s16 temp_v0_2;
    s16 temp_v0_3;
    s32 temp_a0;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_a3_3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s64 temp_a1;
    s64 temp_a4;
    s64 temp_a5;
    void *temp_s3;
    void *temp_s4;

    temp_s4 = (arg0 * 0x50) + D_0041e560;
    if ((M2C_FIELD(kc, s32 *, 0x176C4) != 0) && (M2C_FIELD(temp_s4, s32 *, 0) != 0)) {
        temp_a3 = M2C_FIELD(temp_s4, s32 *, 0x24);
        temp_s3 = KspbufSelect(1, arg0, arg0) + 0x20;
        temp_v1 = M2C_FIELD(temp_s4, s32 *, 0x20);
        if (temp_v1 < temp_a3) {
            temp_v1_2 = (((-1 << 0x10) | 0xFF) << 0x10) | 0xFFFF;
            M2C_FIELD(temp_s3, s64 *, 0x58) = (s64) ((M2C_FIELD(temp_s3, s64 *, 0x58) & temp_v1_2) | 0x80000000);
            M2C_FIELD(temp_s3, s64 *, 8) = 0x31C;
            M2C_FIELD(temp_s3, s64 *, 0x10) = (s64) ((M2C_FIELD(temp_s3, s64 *, 0x10) & temp_v1_2) | 0x80000000);
            M2C_FIELD(temp_s3, s64 *, 0x28) = (s64) ((M2C_FIELD(temp_s3, s64 *, 0x28) & temp_v1_2) | 0x80000000);
            M2C_FIELD(temp_s3, s64 *, 0x40) = (s64) ((M2C_FIELD(temp_s3, s64 *, 0x40) & temp_v1_2) | 0x80000000);
            M2C_FIELD(temp_s4, s32 *, 0) = 0;
        } else {
            M2C_FIELD(temp_s3, s64 *, 8) = 0x35C;
            temp_s0 = (s32) (temp_v1 + ((u32) temp_v1 >> 0x1F)) >> 1;
            temp_s1 = (temp_s0 >= temp_a3) ? 0 : (temp_a3 - temp_s0);
            temp_s2 = Kajyuu(0, temp_v1 - temp_a3, 0x80, temp_a3);
            temp_a3_2 = M2C_FIELD(temp_s4, s32 *, 0x20);
            temp_a0 = (((-1 << 0x10) | 0xFF) << 0x10) | 0xFFFF;
            temp_s2_2 = temp_s2 << 0x18;
            temp_v0 = Kajyuu(0, (temp_v1 - temp_s0) - temp_s1, 0x80, temp_s1) << 0x18;
            temp_s1_2 = M2C_FIELD(temp_s4, s32 *, 0x24);
            temp_a1 = (M2C_FIELD(temp_s3, s64 *, 0x58) & temp_a0) | temp_v0;
            temp_a5 = (M2C_FIELD(temp_s3, s64 *, 0x28) & temp_a0) | temp_v0;
            temp_a3_3 = (s32) (temp_a3_2 + ((u32) temp_a3_2 >> 0x1F)) >> 1;
            temp_a4 = (M2C_FIELD(temp_s3, s64 *, 0x10) & temp_a0) | temp_s2_2;
            M2C_FIELD(temp_s3, s64 *, 0x10) = temp_a4;
            M2C_FIELD(temp_s3, s64 *, 0x28) = temp_a5;
            M2C_FIELD(temp_s3, s64 *, 0x40) = (s64) ((M2C_FIELD(temp_s3, s64 *, 0x40) & temp_a0) | temp_s2_2);
            M2C_FIELD(temp_s3, s64 *, 0x58) = temp_a1;
            if (temp_a3_3 >= temp_s1_2) {
                temp_s0_2 = temp_a3_3 - temp_s1_2;
                temp_v0_2 = Kajyuu(M2C_FIELD(temp_s4, s32 *, 8), temp_s0_2, M2C_FIELD(temp_s4, s32 *, 0xC), temp_s1_2, temp_a4, temp_a5) * 0x10;
                M2C_FIELD(temp_s3, s16 *, 0x60) = temp_v0_2;
                M2C_FIELD(temp_s3, s16 *, 0x30) = temp_v0_2;
                temp_v0_3 = Kajyuu(M2C_FIELD(temp_s4, s32 *, 0x10), temp_s0_2, M2C_FIELD(temp_s4, s32 *, 0x14), temp_s1_2) * 0x10;
                M2C_FIELD(temp_s3, s16 *, 0x68) = temp_v0_3;
                M2C_FIELD(temp_s3, s16 *, 0x38) = temp_v0_3;
            }
            M2C_FIELD(temp_s4, s32 *, 0x24) = (s32) (M2C_FIELD(temp_s4, s32 *, 0x24) + 1);
        }
    }
}
