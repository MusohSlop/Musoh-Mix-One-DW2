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
M2C_UNK KPutsSeatColor(); /* extern */
s32 SeatspSelect();                         /* extern */
extern s8 D_0041e494[];
extern s8 KGR_TAG[];
extern volatile s32 gScreenX;
extern volatile s32 gScreenY;
extern s8 kc[];

u32 KPutsSeatSub(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_a3;
    s32 temp_a4;
    s32 temp_s2;
    s32 temp_t4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a6;
    s32 var_v0;
    void *temp_a0_3;
    void *temp_v0_5;
    void *temp_v0_6;
    void *var_a2;

    if (arg0 < 4U) {
        temp_v0 = arg0 * 0x10;
        temp_v1 = M2C_FIELD((kc + 0x10000 + temp_v0), s32 *, 0x2E40);
        temp_s2 = temp_v1 == 0;
        if (temp_v1 == 0) {
            var_a0 = temp_v1 != 0;
            if ((u32) M2C_FIELD(kc, u32 *, 0x17620) >= 4U) {
                goto block_3;
            }
            goto block_5;
        }
        var_a0 = temp_v1 != 0;
block_5:
        temp_v0_2 = SeatspSelect(var_a0, arg0);
        temp_t4 = arg4 - 6;
        *(kc + 0x6E70 + 0x12E40 + temp_v0) = 1;
        var_a2 = temp_v0_2 + 0x20;
        var_a6 = 0;
        do {
            M2C_FIELD(var_a2, s64 *, -0x10) = (s64) M2C_FIELD(KGR_TAG, s64 *, 0);
            temp_a4 = gScreenX + arg1;
            temp_a3 = gScreenY + arg2;
            M2C_FIELD(var_a2, s64 *, -8) = (s64) M2C_FIELD(KGR_TAG, s64 *, 8);
            M2C_FIELD(var_a2, s32 *, -0x20) = 0x11000000;
            M2C_FIELD(var_a2, s32 *, -0x1C) = 0;
            M2C_FIELD(var_a2, s32 *, -0x18) = 0;
            M2C_FIELD(var_a2, s32 *, -0x14) = 0x50000006;
            M2C_FIELD(var_a2, s64 *, 0) = 0x34C;
            switch (var_a6) {                       /* irregular */
            default:
                var_a0_2 = temp_a4 + arg3;
                if (var_a6 != 2) {

                } else {
                    var_a1 = temp_a3 + arg4;
                    var_v0 = temp_a3 + temp_t4;
block_15:
                    temp_a0 = var_a0_2 * 0x10;
                    temp_v0_3 = var_v0 * 0x10;
                    temp_a1 = var_a1 * 0x10;
                    temp_v1_2 = temp_a4 * 0x10;
                    M2C_FIELD(var_a2, s16 *, 0x22) = temp_v0_3;
                    M2C_FIELD(var_a2, s16 *, 0x30) = temp_v1_2;
                    M2C_FIELD(var_a2, s16 *, 0x40) = temp_a0;
                    M2C_FIELD(var_a2, s16 *, 0x42) = temp_a1;
                    M2C_FIELD(var_a2, s16 *, 0x10) = temp_v1_2;
                    M2C_FIELD(var_a2, s16 *, 0x12) = temp_v0_3;
                    M2C_FIELD(var_a2, s32 *, 0x14) = 0xFFFF;
                    M2C_FIELD(var_a2, s16 *, 0x20) = temp_a0;
                    M2C_FIELD(var_a2, s32 *, 0x24) = 0xFFFF;
                    M2C_FIELD(var_a2, s16 *, 0x32) = temp_a1;
block_16:
                    M2C_FIELD(var_a2, s32 *, 0x34) = 0xFFFF;
                    M2C_FIELD(var_a2, s32 *, 0x44) = 0xFFFF;
                }
                break;
            case 0:
                temp_v0_4 = (temp_a4 + arg3) * 0x10;
                temp_v1_3 = (temp_a3 + 6) * 0x10;
                temp_a0_2 = temp_a4 * 0x10;
                temp_a1_2 = temp_a3 * 0x10;
                M2C_FIELD(var_a2, s16 *, 0x22) = temp_a1_2;
                M2C_FIELD(var_a2, s16 *, 0x30) = temp_a0_2;
                M2C_FIELD(var_a2, s16 *, 0x40) = temp_v0_4;
                M2C_FIELD(var_a2, s16 *, 0x42) = temp_v1_3;
                M2C_FIELD(var_a2, s16 *, 0x10) = temp_a0_2;
                M2C_FIELD(var_a2, s16 *, 0x12) = temp_a1_2;
                M2C_FIELD(var_a2, s32 *, 0x14) = 0xFFFF;
                M2C_FIELD(var_a2, s16 *, 0x20) = temp_v0_4;
                M2C_FIELD(var_a2, s32 *, 0x24) = 0xFFFF;
                M2C_FIELD(var_a2, s16 *, 0x32) = temp_v1_3;
                goto block_16;
            case 1:
                var_a0_2 = temp_a4 + arg3;
                var_a1 = temp_a3 + temp_t4;
                var_v0 = temp_a3 + 6;
                goto block_15;
            }
            var_a6 += 1;
            var_a2 += 0x70;
        } while (var_a6 < 3);
        temp_v0_5 = kc + 0x6E70;
        KPutsSeatColor(arg0, M2C_FIELD(temp_v0_5, s32 *, 0x12E10), var_a2, temp_a3, temp_a4, 0xFFFF, var_a6, 0x50000006);
        if ((temp_s2 == 1) && (arg5 != 0)) {
            temp_v0_6 = (M2C_FIELD(temp_v0_5, s32 *, 0x17620) * 0x28) + D_0041e494;
            M2C_FIELD(temp_v0_6, s32 *, 0xC) = 0x30;
            M2C_FIELD(temp_v0_6, s32 *, 0x20) = arg5;
            M2C_FIELD(temp_v0_6, s32 *, 0x24) = 0;
            M2C_FIELD(temp_v0_6, s32 *, 0) = temp_s2;
            M2C_FIELD(temp_v0_6, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_6, s32 *, 8) = 0;
            M2C_FIELD(temp_v0_6, s32 *, 0x10) = 0;
        }
        if (temp_s2 == 0) {
            *(kc + 0x6E70 + 0x17624 + (arg0 * 0x28)) = 0;
        }
        temp_a0_3 = kc + 0x6E70;
        M2C_FIELD(temp_a0_3, s32 *, 0x17620) = (s32) (M2C_FIELD(temp_a0_3, s32 *, 0x17620) + temp_s2);
        return arg0;
    }
block_3:
    return 0U;
}
