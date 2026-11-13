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

void *KspbufSelect();         /* extern */
extern s8 D_0041e538[];
extern volatile s32 gScreenX;
extern volatile s32 gScreenY;
extern s8 kc[];

void KPutsLoopPlConvert(s32 arg0, u32 arg1) {
    s32 temp_a0_4;
    s32 temp_a2;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    u32 *temp_a0_3;
    u32 *temp_a1;
    u32 var_s0;
    u32 var_s0_2;
    u32 var_v0;
    s8 *temp_a0;
    void *temp_a0_2;
    void *temp_a0_5;
    void *temp_v0_2;
    void *var_s2;
    void *var_v1;

    if (M2C_FIELD(kc, u16 *, 0x12E38) == 0x100) {
        temp_v0 = arg0 * 0x10;
        var_s4 = temp_v0;
        var_s5 = ((u16) M2C_FIELD(KspbufSelect(1, M2C_FIELD((kc + 0x10000 + temp_v0), u32 *, 0x2E88), M2C_FIELD(kc, u16 *, 0x12E38), arg0), u16 *, 0x40) >> 4) - gScreenX;
    } else {
        temp_a0 = kc + 0x12E88;
        var_s4 = arg0 * 0x10;
        temp_a0_2 = (*((M2C_FIELD(kc, u16 *, 0x12E38) * 0x10) + temp_a0) * 0x50) + (temp_a0 + 0x4840);
        var_s5 = M2C_FIELD(temp_a0_2, s32 *, 0x20) - M2C_FIELD(temp_a0_2, s32 *, 0x24);
    }
    var_s7 = 0;
    var_s6 = 0;
    temp_a0_3 = kc + 0x12E8C + var_s4;
    var_s0 = M2C_FIELD((kc + 0x10000 + var_s4), u32 *, 0x2E88);
    var_s3 = 0;
    if ((u32) *temp_a0_3 >= var_s0) {
        var_s2 = (var_s0 * 0x50) + D_0041e538;
        do {
            temp_v0_2 = KspbufSelect(1, var_s0) + 0x20;
            temp_a0_4 = ((u16) M2C_FIELD(temp_v0_2, u16 *, 0x22) >> 4) - gScreenY;
            temp_a2 = ((u16) M2C_FIELD(temp_v0_2, u16 *, 0x6A) >> 4) - gScreenY;
            if (var_s6 == 0) {
                var_s6 = temp_a0_4;
                var_s7 = temp_a2;
            }
            temp_a0_5 = var_s2;
            temp_v1 = var_s3 + ((((u16) M2C_FIELD(temp_v0_2, u16 *, 0x68) >> 4) - gScreenX) - (((u16) M2C_FIELD(temp_v0_2, u16 *, 0x20) >> 4) - gScreenX));
            M2C_FIELD(temp_a0_5, s32 *, 8) = var_s3;
            M2C_FIELD(temp_a0_5, s32 *, 0x10) = temp_v1;
            M2C_FIELD(temp_a0_5, s32 *, 0) = 1;
            var_s0 += 1;
            M2C_FIELD(temp_a0_5, s32 *, 0xC) = var_s6;
            M2C_FIELD(temp_a0_5, s32 *, 4) = 6;
            var_s2 = temp_a0_5 + 0x50;
            M2C_FIELD(temp_a0_5, s32 *, 0x14) = var_s7;
            M2C_FIELD(temp_a0_5, s32 *, 0x18) = 0;
            M2C_FIELD(temp_a0_5, s32 *, 0x1C) = 0;
            M2C_FIELD(temp_a0_5, u32 *, 0x20) = arg1;
            M2C_FIELD(temp_a0_5, s32 *, 0x24) = 0;
            var_s3 = temp_v1 + 1;
        } while ((u32) *temp_a0_3 >= var_s0);
    }
    temp_s3 = var_s3 + 0x280;
    temp_a1 = kc + 0x12E8C + var_s4;
    var_s0_2 = M2C_FIELD((kc + 0x10000 + var_s4), u32 *, 0x2E88);
    if ((u32) *temp_a1 >= var_s0_2) {
        var_v1 = (var_s0_2 * 0x50) + D_0041e538;
        do {
            M2C_FIELD(var_v1, s32 *, 0x18) = temp_s3;
            if (arg1 != 0) {
                if (arg1 == 0) {
                    M2C_BREAK(0);
                }
                var_v0 = 0x280U / arg1;
            } else {
                var_v0 = 0x280;
            }
            M2C_FIELD(var_v1, u32 *, 0x1C) = var_v0;
            var_s0_2 += 1;
            M2C_FIELD(var_v1, s32 *, 0x20) = temp_s3;
            M2C_FIELD(var_v1, s32 *, 0x24) = (s32) (temp_s3 - ((temp_s3 >= var_s5) ? var_s5 : temp_s3));
            var_v1 += 0x50;
        } while ((u32) *temp_a1 >= var_s0_2);
    }
}
