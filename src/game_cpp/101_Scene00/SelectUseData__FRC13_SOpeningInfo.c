/* First draft (m2c --valid-syntax), not yet cleaned up: types are placeholders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ({ __typeof__(expr) m2c_t = (expr); *(type *)&m2c_t; })
#define M2C_ERROR(desc) (0)
#define M2C_SYNC() (0)
#define M2C_BREAK() (0)
#define M2C_TRAP_IF(cond) (0)
#define NULL 0
#define M2C_UNK s32
typedef long long s128;
static s8 sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
s32 GetOppositeWeapon__Fi();                     /* extern */
s32 GetWeaponID__Fii(); /* extern */
s32 GetWeaponType__Fii();               /* extern */
u32 rand();                                         /* extern */
extern s32 bUseModel;
extern M2C_UNK bUseMotion;
extern M2C_UNK bUseTexture;
extern M2C_UNK bUseUserData;
static M2C_UNK D_003b38f0;                          /* unable to generate initializer: unknown type; const */
static s32 MODEL2FTX_TABLE[0x57] = {
    5,
    6,
    7,
    8,
    9,
    0xA,
    0xB,
    0xC,
    0xD,
    0xE,
    0xF,
    0x10,
    0x11,
    0x12,
    0x13,
    0x14,
    0x15,
    0x16,
    0x17,
    0x18,
    0x19,
    0x1A,
    0x1B,
    0x1C,
    0x1D,
    0x1E,
    0x1F,
    0x20,
    0x21,
    0x22,
    0x23,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    4,
    0x24,
    0x25,
    0x26,
    0x27,
    0x28,
    0x29,
    0x2A,
    0x2B,
    1,
    0x2C,
    0x2D,
    0x25,
    0x2E,
    0x26,
    0x27,
    0x2F,
    0x30,
    0x28,
    0x31,
    0x32,
    0x29,
    0x33,
    0x34,
    0x2A,
    0x35,
    0x2B,
    2,
    0x36,
    0x2A,
    0x37,
    0x38,
    0,
    3,
}; /* const */

void SelectUseData__FRC13_SOpeningInfo(void *arg0) {
    s32 sp60;
    s32 sp64;
    s32 sp68;
    u32 sp6C;
    s32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    M2C_UNK *var_a1;
    M2C_UNK *var_v0_7;
    s32 *temp_s8;
    s32 *temp_v0_5;
    s32 *var_a0;
    s32 *var_a0_2;
    s32 *var_a1_2;
    s32 *var_a1_3;
    s32 *var_a1_4;
    s32 *var_a2;
    s32 *var_a2_2;
    s32 *var_a2_3;
    s32 *var_a3;
    s32 *var_a4;
    s32 *var_s2;
    s32 *var_s3;
    s32 *var_v0;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_5;
    s32 *var_v0_6;
    s32 *var_v0_8;
    s32 *var_v0_9;
    s32 *var_v1;
    s32 *var_v1_2;
    s32 *var_v1_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_s1;
    s32 var_s1_10;
    s32 var_s1_11;
    s32 var_s1_12;
    s32 var_s1_13;
    s32 var_s1_14;
    s32 var_s1_15;
    s32 var_s1_16;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s1_8;
    s32 var_s1_9;
    s32 var_v0_10;
    s32 var_v0_4;
    u32 temp_a3;
    u32 temp_v0_11;
    u32 temp_v1_9;

    var_v0 = &bUseModel + 0x158;
    var_s1 = 0x56;
    do {
        *var_v0 = 0;
        var_s1 -= 1;
        var_v0 -= 4;
    } while (var_s1 >= 0);
    var_v0_2 = &bUseMotion + 0x4F4;
    temp_s8 = arg0 + 0xA0;
    var_s1_2 = 0x13D;
    do {
        *var_v0_2 = 0;
        var_s1_2 -= 1;
        var_v0_2 -= 4;
    } while (var_s1_2 >= 0);
    var_s1_3 = 0x38;
    var_v0_3 = &bUseTexture + 0xE0;
    do {
        *var_v0_3 = 0;
        var_s1_3 -= 1;
        var_v0_3 -= 4;
    } while (var_s1_3 >= 0);
    var_a1 = &D_003b38f0;
    var_a2 = sp;
    if ((s32) &D_003b38f0 & 7) {
        do {
            M2C_ERROR(/* unknown instruction: ldl $s1, 0x7($a1) */);
            M2C_ERROR(/* unknown instruction: ldr $s1, ($a1) */);
            M2C_ERROR(/* unknown instruction: ldl $s2, 0xf($a1) */);
            M2C_ERROR(/* unknown instruction: ldr $s2, 0x8($a1) */);
            M2C_ERROR(/* unknown instruction: ldl $s3, 0x17($a1) */);
            M2C_ERROR(/* unknown instruction: ldr $s3, 0x10($a1) */);
            M2C_ERROR(/* unknown instruction: ldl $s5, 0x1f($a1) */);
            M2C_ERROR(/* unknown instruction: ldr $s5, 0x18($a1) */);
            M2C_ERROR(/* unknown instruction: sdl $s1, 0x7($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $s1, ($a2) */);
            M2C_ERROR(/* unknown instruction: sdl $s2, 0xf($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $s2, 0x8($a2) */);
            M2C_ERROR(/* unknown instruction: sdl $s3, 0x17($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $s3, 0x10($a2) */);
            M2C_ERROR(/* unknown instruction: sdl $s5, 0x1f($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $s5, 0x18($a2) */);
            var_a1 += 0x20;
        } while (var_a1 != (&D_003b38f0 + 0x60));
    } else {
        do {
            M2C_FIELD(var_a2, s64 *, 0) = (s64) M2C_FIELD(var_a1, s64 *, 0);
            M2C_FIELD(var_a2, s64 *, 8) = (s64) M2C_FIELD(var_a1, s64 *, 8);
            M2C_FIELD(var_a2, s64 *, 0x10) = (s64) M2C_FIELD(var_a1, s64 *, 0x10);
            M2C_FIELD(var_a2, s64 *, 0x18) = (s64) M2C_FIELD(var_a1, s64 *, 0x18);
            var_a1 += 0x20;
            var_a2 += 0x20;
        } while (var_a1 != (&D_003b38f0 + 0x60));
    }
    sp60 = M2C_FIELD(arg0, s32 *, 0);
    var_a1_2 = arg0 + 0x64;
    sp64 = M2C_FIELD(arg0, s32 *, 0x10);
    var_a0 = &sp60 + 0x20;
    sp68 = M2C_FIELD(arg0, s32 *, 0x14);
    var_s1_4 = 6;
    sp6C = M2C_FIELD(arg0, u32 *, 0x24);
    sp70 = M2C_FIELD(arg0, s32 *, 0x34);
    sp74 = M2C_FIELD(arg0, s32 *, 0x38);
    sp78 = M2C_FIELD(arg0, s32 *, 0x48);
    sp7C = M2C_FIELD(arg0, s32 *, 0x58);
    do {
        temp_v0 = *var_a1_2;
        var_s1_4 -= 1;
        var_a1_2 += 4;
        *var_a0 = temp_v0;
        var_a0 += 4;
    } while (var_s1_4 >= 0);
    var_a4 = arg0 + 0xB8;
    var_a3 = arg0 + 0x88;
    var_a1_3 = &sp60 + 0x54;
    var_a2_2 = temp_s8;
    var_s1_5 = 2;
    do {
        temp_v0_2 = *var_a3;
        var_s1_5 -= 1;
        temp_a0 = *var_a2_2;
        var_a3 += 4;
        temp_v1 = *var_a4;
        var_a2_2 += 4;
        M2C_FIELD(var_a1_3, s32 *, -0x18) = temp_v0_2;
        var_a4 += 4;
        M2C_FIELD(var_a1_3, s32 *, -0xC) = temp_a0;
        M2C_FIELD(var_a1_3, s32 *, 0) = temp_v1;
        var_a1_3 += 4;
    } while (var_s1_5 >= 0);
    var_v1 = &sp60;
    var_s1_6 = 0x17;
    do {
        temp_v0_3 = *var_v1;
        var_s1_6 -= 1;
        var_v1 += 4;
        (&bUseModel)[temp_v0_3] = 1;
    } while (var_s1_6 >= 0);
    var_s3 = &sp60;
    var_s2 = sp;
    var_s1_7 = 0x17;
    do {
        temp_a0_2 = *var_s3;
        var_s1_7 -= 1;
        temp_a1 = *var_s2;
        var_s3 += 4;
        var_s2 += 4;
        temp_v0_4 = GetWeaponID__Fii(temp_a0_2, temp_a1);
        temp_v0_5 = &(&bUseModel)[GetOppositeWeapon__Fi(temp_v0_4)];
        (&bUseModel)[temp_v0_4] = 1;
        *temp_v0_5 = 1;
    } while (var_s1_7 >= 0);
    M2C_FIELD(&bUseModel, s32 *, 0x70) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x74) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x78) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xAC) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xB0) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xB4) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xBC) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x158) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xA0) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x7C) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xA4) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x88) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x84) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x90) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xD4) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xD8) = 1;
    (&bUseModel)[M2C_FIELD(arg0, s32 *, 4)] = 1;
    (&bUseModel)[M2C_FIELD(arg0, s32 *, 0x18)] = 1;
    (&bUseModel)[M2C_FIELD(arg0, s32 *, 0x28)] = 1;
    (&bUseModel)[M2C_FIELD(arg0, s32 *, 0x3C)] = 1;
    (&bUseModel)[M2C_FIELD(arg0, s32 *, 0x4C)] = 1;
    (&bUseModel)[M2C_FIELD(arg0, s32 *, 0x94)] = 1;
    (&bUseModel)[M2C_FIELD(arg0, s32 *, 0xC4)] = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xE4) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x110) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0xF8) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x140) = 1;
    M2C_FIELD(&bUseModel, s32 *, 0x144) = 1;
    if (M2C_FIELD(&bUseModel, s32 *, 0xDC) != 0) {
        M2C_FIELD(&bUseModel, s32 *, 0xFC) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x100) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x104) = 1;
    }
    if (M2C_FIELD(&bUseModel, s32 *, 0xE0) != 0) {
        M2C_FIELD(&bUseModel, s32 *, 0x108) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x10C) = 1;
    }
    if (M2C_FIELD(&bUseModel, s32 *, 0xE8) != 0) {
        M2C_FIELD(&bUseModel, s32 *, 0x114) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x118) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x11C) = 1;
    }
    if (M2C_FIELD(&bUseModel, s32 *, 0xEC) != 0) {
        M2C_FIELD(&bUseModel, s32 *, 0x120) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x124) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x128) = 1;
    }
    if (M2C_FIELD(&bUseModel, s32 *, 0xF0) != 0) {
        M2C_FIELD(&bUseModel, s32 *, 0x12C) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x130) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x134) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x148) = 1;
    }
    if (M2C_FIELD(&bUseModel, s32 *, 0xF4) != 0) {
        M2C_FIELD(&bUseModel, s32 *, 0x138) = 1;
        M2C_FIELD(&bUseModel, s32 *, 0x13C) = 1;
    }
    M2C_FIELD(&bUseModel, s32 *, 0x154) = 1;
    temp_a0_3 = M2C_FIELD(arg0, s32 *, 0);
    var_a2_3 = &bUseModel;
    var_a1_4 = MODEL2FTX_TABLE;
    var_s1_8 = 0x56;
    do {
        temp_v0_6 = *var_a1_4;
        var_s1_8 -= 1;
        temp_v1_2 = *var_a2_3;
        var_a1_4 += 4;
        var_a2_3 += 4;
        *((temp_v0_6 * 4) + &bUseTexture) = temp_v1_2;
    } while (var_s1_8 >= 0);
    if (temp_a0_3 == 0xD) {
        M2C_FIELD(&bUseMotion, s32 *, 8) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 4) = 1;
    } else {
        temp_v0_7 = GetWeaponType__Fii(GetWeaponID__Fii(temp_a0_3, 1, var_a2_3, &bUseModel, &bUseTexture), 0);
        switch (temp_v0_7) {                        /* switch 1; irregular */
        case 3:                                     /* switch 1 */
            temp_v1_3 = M2C_FIELD(arg0, s32 *, 0);
            if ((temp_v1_3 == 4) || (temp_v1_3 == 0x14)) {
                M2C_FIELD(&bUseMotion, s32 *, 0x18) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0xC) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x14) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x10) = 1;
            } else {
                M2C_FIELD(&bUseMotion, s32 *, 0x28) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x1C) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x24) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x20) = 1;
            }
            break;
        case 0:                                     /* switch 1 */
            M2C_FIELD(&bUseMotion, s32 *, 0x4C) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x44) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x48) = 1;
            break;
        case 1:                                     /* switch 1 */
            M2C_FIELD(&bUseMotion, s32 *, 0x34) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x2C) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x30) = 1;
            break;
        case 2:                                     /* switch 1 */
            M2C_FIELD(&bUseMotion, s32 *, 0x40) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x38) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3C) = 1;
            break;
        }
    }
    temp_v0_8 = GetWeaponType__Fii(GetWeaponID__Fii(M2C_FIELD(arg0, s32 *, 0x10), 2), 0);
    switch (temp_v0_8) {                            /* switch 2; irregular */
    default:                                        /* switch 2 */
        M2C_FIELD(&bUseMotion, s32 *, 0x64) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x60) = 1;
        break;
    case 2:                                         /* switch 2 */
        M2C_FIELD(&bUseMotion, s32 *, 0x54) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x50) = 1;
        break;
    case 3:                                         /* switch 2 */
        M2C_FIELD(&bUseMotion, s32 *, 0x74) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x70) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x78) = 1;
        break;
    }
    temp_v0_9 = GetWeaponType__Fii(GetWeaponID__Fii(M2C_FIELD(arg0, s32 *, 0x14), 2), 0);
    switch (temp_v0_9) {                            /* switch 3; irregular */
    default:                                        /* switch 3 */
        M2C_FIELD(&bUseMotion, s32 *, 0x6C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x68) = 1;
        break;
    case 2:                                         /* switch 3 */
        M2C_FIELD(&bUseMotion, s32 *, 0x5C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x58) = 1;
        break;
    case 3:                                         /* switch 3 */
        M2C_FIELD(&bUseMotion, s32 *, 0x80) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x7C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x84) = 1;
        break;
    }
    M2C_FIELD(&bUseMotion, s32 *, 0x88) = 1;
    var_s1_9 = 0xA;
    temp_a3 = M2C_FIELD(arg0, u32 *, 0x24);
    var_v1_2 = &bUseMotion + 0x8C;
    do {
        *var_v1_2 = 1;
        var_s1_9 -= 1;
        var_v1_2 += 4;
    } while (var_s1_9 >= 0);
    if ((temp_a3 == 0x14) || (var_v0_4 = temp_a3 < 0x1CU, (temp_a3 == 4))) {
        M2C_FIELD(&bUseMotion, s32 *, 0xD4) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0xA8) = 0;
        var_v0_4 = temp_a3 < 0x1CU;
    }
    if (var_v0_4 != 0) {
        switch (temp_a3) {                          /* switch 4 */
        case 5:                                     /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xC4) = 1;
            break;
        case 10:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xC8) = 1;
            break;
        case 16:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xD0) = 1;
            break;
        case 13:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xCC) = 1;
            break;
        case 4:                                     /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xD8) = 1;
            break;
        case 20:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xDC) = 1;
            break;
        case 11:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xE0) = 1;
            break;
        case 21:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xE4) = 1;
            break;
        case 19:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xE8) = 1;
            break;
        case 15:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xEC) = 1;
            break;
        case 0:                                     /* switch 4 */
        case 6:                                     /* switch 4 */
        case 8:                                     /* switch 4 */
        case 24:                                    /* switch 4 */
        case 25:                                    /* switch 4 */
        case 27:                                    /* switch 4 */
            M2C_FIELD(&bUseMotion, s32 *, 0xBC) = 1;
            break;
        default:
            M2C_FIELD(&bUseMotion, s32 *, 0xC0) = 1;
            break;
        }
    } else {
        M2C_FIELD(&bUseMotion, s32 *, 0xC0) = 1;
    }
    M2C_FIELD(&bUseMotion, s32 *, 0xB8) = 1;
    if (M2C_FIELD(arg0, s32 *, 0x34) == 0xD) {
        var_s1_10 = 0x14;
        var_v0_5 = &bUseMotion + 0xF0;
        do {
            *var_v0_5 = 1;
            var_s1_10 -= 1;
            var_v0_5 += 4;
        } while (var_s1_10 >= 0);
    } else {
        var_s1_11 = 0x15;
        var_v0_6 = &bUseMotion - 0x2508 + 0x134;
        do {
            *var_v0_6 = 1;
            var_s1_11 -= 1;
            var_v0_6 += 4;
        } while (var_s1_11 >= 0);
    }
    temp_v0_10 = GetWeaponType__Fii(GetWeaponID__Fii(M2C_FIELD(arg0, s32 *, 0x48), 5), 0);
    if (temp_v0_10 == 2) {
        M2C_FIELD(&bUseMotion, s32 *, 0x1C4) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x190) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x1C0) = 1;
        goto block_105;
    }
    if (temp_v0_10 >= 3) {
        if (temp_v0_10 != 3) {
            var_v0_7 = (M2C_UNK *)0x470000;
        } else {
            M2C_FIELD(&bUseMotion, s32 *, 0x1B4) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x18C) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x1BC) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x1B8) = 1;
            goto block_105;
        }
    } else {
        if (temp_v0_10 >= 0) {
            M2C_FIELD(&bUseMotion, s32 *, 0x1C4) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x194) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x1B0) = 1;
        }
block_105:
        var_v0_7 = &bUseMotion;
    }
    var_s1_12 = 5;
    var_v0_8 = var_v0_7 + 0x198;
    do {
        *var_v0_8 = 1;
        var_s1_12 -= 1;
        var_v0_8 += 4;
    } while (var_s1_12 >= 0);
    GetWeaponID__Fii(M2C_FIELD(arg0, s32 *, 0x58), 6);
    temp_v1_4 = M2C_FIELD(arg0, s32 *, 0x58);
    switch (temp_v1_4) {                            /* switch 5; irregular */
    case 12:                                        /* switch 5 */
        M2C_FIELD(&bUseMotion, s32 *, 0x1D8) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x1D4) = 1;
        break;
    case 21:                                        /* switch 5 */
        M2C_FIELD(&bUseMotion, s32 *, 0x1CC) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x1C8) = 1;
        break;
    case 19:                                        /* switch 5 */
        M2C_FIELD(&bUseMotion, s32 *, 0x1E0) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x1DC) = 1;
        break;
    default:                                        /* switch 5 */
        temp_v0_11 = rand();
        temp_v1_5 = temp_v0_11 - (((s32) (temp_v0_11 + (temp_v0_11 >> 0x1F)) >> 1) * 2);
        *(((temp_v1_5 != 0) ? 0x1C8 : 0x1DC) + &bUseMotion) = 1;
        *(((temp_v1_5 != 0) ? 0x1CC : 0x1E0) + &bUseMotion) = 1;
        break;
    }
    M2C_FIELD(&bUseMotion, s32 *, 0x1D0) = 1;
    var_s1_13 = 0x39;
    temp_a1_2 = M2C_FIELD(arg0, s32 *, 0xA0);
    var_v1_3 = &bUseMotion + 0x1E4;
    do {
        *var_v1_3 = 1;
        var_s1_13 -= 1;
        var_v1_3 += 4;
    } while (var_s1_13 >= 0);
    var_s1_14 = 0x2C;
    var_v0_9 = &bUseMotion + 0x2CC;
    do {
        *var_v0_9 = 1;
        var_s1_14 -= 1;
        var_v0_9 += 4;
    } while (var_s1_14 >= 0);
    switch (temp_a1_2) {                            /* switch 6 */
    case 24:                                        /* switch 6 */
        M2C_FIELD(&bUseMotion, s32 *, 0x380) = 1;
        break;
    case 6:                                         /* switch 6 */
        M2C_FIELD(&bUseMotion, s32 *, 0x384) = 1;
        break;
    case 27:                                        /* switch 6 */
        M2C_FIELD(&bUseMotion, s32 *, 0x388) = 1;
        break;
    case 18:                                        /* switch 6 */
        M2C_FIELD(&bUseMotion, s32 *, 0x38C) = 1;
        break;
    case 22:                                        /* switch 6 */
        M2C_FIELD(&bUseMotion, s32 *, 0x390) = 1;
        break;
    case 23:                                        /* switch 6 */
        M2C_FIELD(&bUseMotion, s32 *, 0x394) = 1;
        break;
    case 2:                                         /* switch 6 */
        M2C_FIELD(&bUseMotion, s32 *, 0x398) = 1;
        break;
    }
    var_s1_15 = 1;
    var_v0_10 = 1 * 4;
    do {
        temp_v1_6 = *(temp_s8 + var_v0_10);
        switch (temp_v1_6) {                        /* switch 7 */
        case 1:                                     /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x3B0) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3AC) = 1;
            break;
        case 4:                                     /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x410) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3B4) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x414) = 1;
            break;
        case 5:                                     /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x3BC) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3B8) = 1;
            break;
        case 8:                                     /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x3C4) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3C0) = 1;
            break;
        case 10:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x3CC) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3C8) = 1;
            break;
        case 12:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x39C) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3D0) = 1;
            break;
        case 13:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x3D8) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3D4) = 1;
            break;
        case 15:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x410) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3DC) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x414) = 1;
            break;
        case 16:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x3E4) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3E0) = 1;
            break;
        case 20:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x410) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3E8) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x414) = 1;
            break;
        case 21:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x39C) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3EC) = 1;
            break;
        case 25:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x410) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3F0) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x414) = 1;
            break;
        case 26:                                    /* switch 7 */
            M2C_FIELD(&bUseMotion, s32 *, 0x39C) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x3F4) = 1;
            break;
        default:                                    /* switch 7 */
            temp_v0_12 = GetWeaponID__Fii(*(temp_s8 + (var_s1_15 * 4)), 9);
            switch (temp_v0_12) {                   /* switch 8; irregular */
            case 0x34:                              /* switch 8 */
                M2C_FIELD(&bUseMotion, s32 *, 0x40C) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x3F8) = 1;
                break;
            case 0x2C:                              /* switch 8 */
                M2C_FIELD(&bUseMotion, s32 *, 0x408) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x3FC) = 1;
                break;
            case 0x2E:                              /* switch 8 */
                M2C_FIELD(&bUseMotion, s32 *, 0x39C) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x400) = 1;
                break;
            default:                                /* switch 8 */
                M2C_FIELD(&bUseMotion, s32 *, 0x39C) = 1;
                M2C_FIELD(&bUseMotion, s32 *, 0x404) = 1;
                break;
            }
            break;
        }
        var_s1_15 += 1;
        var_v0_10 = var_s1_15 * 4;
    } while (var_s1_15 < 3);
    temp_a0_4 = M2C_FIELD(arg0, s32 *, 0xB8);
    M2C_FIELD(&bUseMotion, s32 *, 0x39C) = 1;
    M2C_FIELD(&bUseMotion, s32 *, 0x3A0) = 1;
    M2C_FIELD(&bUseMotion, s32 *, 0x3A4) = 1;
    M2C_FIELD(&bUseMotion, s32 *, 0x3A8) = 1;
    if (temp_a0_4 == 0xD) {
        M2C_FIELD(&bUseMotion, s32 *, 0x4F4) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x4E4) = 1;
    } else {
        temp_v0_13 = GetWeaponType__Fii(temp_a0_4, 0xA);
        switch (temp_v0_13) {                       /* switch 9; irregular */
        case 3:                                     /* switch 9 */
            temp_v1_7 = M2C_FIELD(arg0, s32 *, 0xB8);
            if (temp_v1_7 != 4) {
                if (temp_v1_7 != 0x14) {
                    M2C_FIELD(&bUseMotion, s32 *, 0x4DC) = 1;
                } else {
                    goto block_174;
                }
            } else {
block_174:
                M2C_FIELD(&bUseMotion, s32 *, 0x4E0) = 1;
            }
            M2C_FIELD(&bUseMotion, s32 *, 0x4EC) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x4F0) = 1;
            break;
        default:                                    /* switch 9 */
            M2C_FIELD(&bUseMotion, s32 *, 0x41C) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x418) = 1;
            break;
        case 2:                                     /* switch 9 */
            M2C_FIELD(&bUseMotion, s32 *, 0x4E8) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x4D4) = 1;
            break;
        }
    }
    temp_a0_5 = M2C_FIELD(arg0, s32 *, 0xBC);
    if (temp_a0_5 == 0xD) {
        M2C_FIELD(&bUseMotion, s32 *, 0x4F4) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x4E4) = 1;
    } else {
        temp_v0_14 = GetWeaponType__Fii(temp_a0_5, 0xA);
        switch (temp_v0_14) {                       /* switch 10; irregular */
        case 3:                                     /* switch 10 */
            temp_v1_8 = M2C_FIELD(arg0, s32 *, 0xBC);
            if ((temp_v1_8 == 4) || (temp_v1_8 == 0x14)) {
                M2C_FIELD(&bUseMotion, s32 *, 0x4E0) = 1;
            } else {
                M2C_FIELD(&bUseMotion, s32 *, 0x4DC) = 1;
            }
            M2C_FIELD(&bUseMotion, s32 *, 0x4EC) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x4F0) = 1;
            break;
        default:                                    /* switch 10 */
            M2C_FIELD(&bUseMotion, s32 *, 0x428) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x424) = 1;
            break;
        case 2:                                     /* switch 10 */
            M2C_FIELD(&bUseMotion, s32 *, 0x4E8) = 1;
            M2C_FIELD(&bUseMotion, s32 *, 0x4D8) = 1;
            break;
        }
    }
    temp_v1_9 = M2C_FIELD(arg0, u32 *, 0xC0);
    switch (temp_v1_9) {                            /* switch 11 */
    case 5:                                         /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x478) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x430) = 1;
        break;
    case 10:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x47C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x434) = 1;
        break;
    case 1:                                         /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4B8) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x460) = 1;
        break;
    case 8:                                         /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4BC) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x464) = 1;
        break;
    case 26:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x480) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x438) = 1;
        break;
    case 13:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x484) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x43C) = 1;
        break;
    case 21:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x488) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x440) = 1;
        break;
    case 15:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x48C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x444) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x490) = 1;
        break;
    case 25:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x494) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x448) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x498) = 1;
        break;
    case 4:                                         /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x49C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x44C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x4A0) = 1;
        break;
    case 12:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4A4) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x450) = 1;
        break;
    case 24:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4A8) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x454) = 1;
        break;
    case 16:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4AC) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x458) = 1;
        break;
    case 20:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4B0) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x45C) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x4B4) = 1;
        break;
    case 7:                                         /* switch 11 */
    case 9:                                         /* switch 11 */
    case 11:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4C0) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x468) = 1;
        break;
    case 2:                                         /* switch 11 */
    case 6:                                         /* switch 11 */
    case 18:                                        /* switch 11 */
    case 19:                                        /* switch 11 */
    case 22:                                        /* switch 11 */
    case 23:                                        /* switch 11 */
    case 27:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4C4) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x46C) = 1;
        break;
    case 0:                                         /* switch 11 */
    case 14:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4C8) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x470) = 1;
        break;
    case 3:                                         /* switch 11 */
    case 17:                                        /* switch 11 */
        M2C_FIELD(&bUseMotion, s32 *, 0x4CC) = 1;
        M2C_FIELD(&bUseMotion, s32 *, 0x474) = 1;
        break;
    }
    M2C_FIELD(&bUseMotion, s32 *, 0x4D0) = 1;
    M2C_FIELD(&bUseMotion, s32 *, 0x420) = 1;
    M2C_FIELD(&bUseMotion, s32 *, 0x42C) = 1;
    var_a0_2 = &bUseUserData + 0x54;
    var_s1_16 = 0x15;
    do {
        *var_a0_2 = 1;
        var_s1_16 -= 1;
        var_a0_2 -= 4;
    } while (var_s1_16 >= 0);
}
