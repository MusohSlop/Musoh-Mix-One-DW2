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
M2C_UNK KPutsFade();           /* extern */
M2C_UNK KPutsLoopPlConvert();           /* extern */
u32 KPutsMain();               /* extern */
s32 KPutsSeatSub(); /* extern */
extern s8 D_00423538[];
extern volatile u32 gResV_div;
extern s8 kc[];

void KPutsLoop(s32 arg0) {
    M2C_UNK *var_a0_2;
    s32 *var_a3;
    s32 *var_v1;
    s32 temp_s0;
    s32 var_a7;
    s32 var_v0_2;
    u16 temp_a0;
    u16 temp_v0;
    u16 var_a0;
    u16 var_s0;
    u32 temp_s2;
    u32 temp_v1_3;
    u32 var_a1;
    u32 var_a2;
    u32 var_a4;
    u32 var_a5;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_4;
    void *var_v0;

    var_s0 = M2C_FIELD(kc, u16 *, 0x12E3A);
    if ((s32) var_s0 >= 4) {
        var_a0 = 0;
        var_v1 = kc + 0x12E40;
loop_2:
        if (*var_v1 != 0) {
            var_a0 += 1;
            var_v1 += 0x10;
            if (var_a0 >= 4U) {
                var_s0 = 4;
            } else {
                goto loop_2;
            }
        } else {
            var_s0 = var_a0;
        }
    }
    temp_s2 = KPutsMain(arg0, 0, 0x100);
    temp_v1 = kc + 0x6E70;
    temp_s0 = KPutsSeatSub(var_s0, 0, (s32) ((M2C_FIELD(temp_v1, s32 *, 0x12E30) * gResV_div) - 0x10) / (s32) gResV_div, 0x280, (u32) (M2C_FIELD(temp_v1, s32 *, 0x12E1C) + 0x20) / (u32) gResV_div, 0x10, gResV_div);
    var_v0 = kc + 0x6E70;
    if (temp_s2 < 0x100U) {
        var_v0 = kc + 0x6E70;
        if (M2C_FIELD((temp_v1 + 0x10000 + (temp_s2 * 0x10)), s32 *, 0x2E80) != 0) {
            KPutsLoopPlConvert(temp_s2, 0xB4);
            var_v0 = kc + 0x6E70;
        }
    }
    temp_v0 = M2C_FIELD(var_v0, u16 *, 0x12E38);
    var_a7 = temp_s0 << 0x10;
    if (temp_v0 != 0x100) {
        KPutsFade(temp_v0, 1, 0x10);
        temp_a0 = M2C_FIELD(var_v0, u16 *, 0x12E38);
        if ((temp_a0 < 0x100U) && (M2C_FIELD((var_v0 + 0x10000 + (temp_a0 * 0x10)), s32 *, 0x2E80) != 0)) {
            temp_v1_2 = (temp_a0 * 0x28) + D_00423538;
            M2C_FIELD(temp_v1_2, s32 *, 0) = 1;
            M2C_FIELD(temp_v1_2, s32 *, 4) = 3;
            M2C_FIELD(temp_v1_2, s32 *, 0x20) = 0x10;
            M2C_FIELD(temp_v1_2, s32 *, 0x24) = 0;
        }
        var_a7 = temp_s0 << 0x10;
        var_a3 = kc + 0x12E80;
        var_a0_2 = D_00423538;
        var_a1 = 0;
        var_a4 = 0;
        var_a5 = 0;
        var_a2 = 0;
        do {
            if ((*var_a3 != 0) && (M2C_FIELD(var_a0_2, s32 *, 0) != 0) && (M2C_FIELD(var_a0_2, s32 *, 4) == 3)) {
                temp_v1_3 = M2C_FIELD(var_a0_2, u32 *, 0x24);
                var_a2 += 1;
                if (temp_v1_3 >= var_a4) {
                    var_a4 = temp_v1_3;
                    var_a5 = var_a1;
                }
            }
            var_a1 += 1;
            var_a0_2 += 0x28;
            var_a3 += 0x10;
        } while (var_a1 < 0x101U);
        var_v0_2 = var_a7 | temp_s2;
        if (var_a2 >= 4U) {
            temp_v1_4 = (var_a5 * 0x28) + D_00423538;
            M2C_FIELD(temp_v1_4, s32 *, 0x24) = (s32) M2C_FIELD(temp_v1_4, s32 *, 0x20);
            goto block_24;
        }
    } else {
block_24:
        var_v0_2 = var_a7 | temp_s2;
    }
    M2C_FIELD((kc + 0x6E70), s32 *, 0x12E38) = var_v0_2;
}
