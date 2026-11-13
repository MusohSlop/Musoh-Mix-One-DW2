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
s32 bInViewVolume();                          /* extern */
M2C_UNK sceVif1PkAddCode();          /* extern */
M2C_UNK sceVif1PkAddDirectDataN(); /* extern */
M2C_UNK sceVif1PkAlign();   /* extern */
M2C_UNK sceVif1PkCloseDirectCode();           /* extern */
M2C_UNK sceVif1PkCnt();              /* extern */
M2C_UNK sceVif1PkOpenDirectCode();   /* extern */
M2C_UNK sceVif1PkRef(); /* extern */
M2C_UNK sceVif1PkTerminate();                 /* extern */
extern s8 gArrowBuf[];
extern s8 gArrowLW[];
extern s8 gArrowModel[];
extern s8 gVif1Packet[];

void DrawArrow(void) {
    f32 sp[4] __attribute__((aligned(16)));
    M2C_UNK *var_s0;
    s32 var_s1;
    s32 var_v0;
    s32 var_v1;
    void *temp_s0;

    var_s1 = 0;
    var_s0 = gArrowBuf;
    do {
        if (M2C_FIELD(var_s0, u16 *, 0x3C) != 0) {
            var_v0 = var_s1 << 6;
            if (M2C_FIELD(var_s0, s32 *, 0x34) >= 0x12C) {
                M2C_FIELD(var_s0, u16 *, 0x3C) = 0U;
                var_v1 = *(s32 *)0x70003FFC * 0xFD0;
                M2C_FIELD(var_s0, s16 *, 0x3E) = 0;
                goto block_11;
            }
            var_v0 = var_s1 << 6;
            if (bInViewVolume(var_s0 + 0x10) != 0) {
                M2C_FIELD(var_s0, s16 *, 0x3E) = 1;
                M2C_FIELD((var_v0 + (*(void *)0x70003FFC * 0xFD0) + gArrowLW), f32 *, 0x5C) = 1.0f;
            } else {
                M2C_FIELD(var_s0, s16 *, 0x3E) = 0;
                goto block_10;
            }
        } else {
            var_v0 = var_s1 << 6;
block_10:
            var_v1 = *(void *)0x70003FFC * 0xFD0;
block_11:
            M2C_FIELD((var_v0 + var_v1 + gArrowLW), s32 *, 0x5C) = 0;
        }
        var_s1 += 1;
        var_s0 += 0x40;
    } while (var_s1 < 0x32);
    temp_s0 = (*(void *)0x70003FFC << 5) + gVif1Packet;
    sceVif1PkCnt(temp_s0, 0);
    sceVif1PkAlign(temp_s0, 2, 0);
    sceVif1PkAddCode(temp_s0, 0x11000000);
    sceVif1PkAlign(temp_s0, 2, 3);
    sceVif1PkOpenDirectCode(temp_s0, 0);
    sceVif1PkAddDirectDataN(temp_s0, sp, 1, (0x10000000 << 0x20) | 0x8003, 0xE);
    sceVif1PkAddDirectDataN(temp_s0, sp, 1, 5, 9);
    sceVif1PkAddDirectDataN(temp_s0, sp, 1, 0x48, 0x43);
    sceVif1PkAddDirectDataN(temp_s0, sp, 1, 0x51FF9, 0x48);
    sceVif1PkCloseDirectCode(temp_s0);
    sceVif1PkTerminate(temp_s0);
    sceVif1PkRef(temp_s0, gArrowModel, 0x85, 0, 0, 0);
    sceVif1PkRef(temp_s0, (*(void *)0x70003FFC * 0xFD0) + gArrowLW, 0xFD, 0, 0, 0);
}
