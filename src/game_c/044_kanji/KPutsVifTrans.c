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

M2C_UNK KPutsPlconClear();                       /* extern */
M2C_UNK KPutsSeatControlCaution();          /* extern */
M2C_UNK KPutsSeatControlFade();             /* extern */
M2C_UNK KPutsSpControl();                           /* extern */
M2C_UNK KPutsVifcodeSort();                         /* extern */
M2C_UNK *KspbufSelect();                /* extern */
M2C_UNK *SeatspSelect();                /* extern */
M2C_UNK sceVif1PkRef(); /* extern */
extern s8 D_00416e70[];
extern s8 D_00419bb0[];
extern s8 D_0041e494[];
extern s8 D_0041ee70[];
extern s8 D_00423538[];
extern s8 gDither[];
extern s8 gVif1Packet[];
extern s8 kc[];
extern s8 msk_451[];

void KPutsVifTrans(void) {
    s32 sp0;
    void *sp4;
    void *sp8;
    s32 spC;
    M2C_UNK *temp_s2;
    M2C_UNK *temp_s4;
    M2C_UNK *temp_s5;
    M2C_UNK *temp_s6;
    M2C_UNK *var_a0;
    M2C_UNK *var_a1;
    M2C_UNK *var_s0;
    M2C_UNK *var_s0_3;
    M2C_UNK *var_s1_2;
    s32 *var_s3;
    s32 *var_v1_2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 var_a1_2;
    s32 var_s0_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s2;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s6;
    s32 var_v0;
    s32 var_v1;
    u32 var_a0_2;
    u32 var_s1;
    u64 temp_v0;
    void *temp_s7;

    var_s1 = 0;
    sp0 = *(s32 *)0x70003FFC;
    var_s3 = kc + 0x12E80;
    temp_a1 = sp0 * 0x30;
    temp_s7 = (sp0 << 5) + gVif1Packet;
    temp_s6 = temp_a1 + (kc + 0xB80);
    temp_s2 = temp_a1 + (kc + 0xA0);
    temp_s5 = temp_a1 + (kc + 0xCE0);
    temp_s4 = temp_a1 + (kc + 0xC80);
    var_s0 = D_00423538;
    do {
        if ((*var_s3 != 0) && (M2C_FIELD(var_s0, s32 *, 0) != 0) && (M2C_FIELD(var_s0, s32 *, 4) == 3) && (var_s1 < 0x100U)) {
            if (M2C_FIELD(var_s0, s32 *, 0x24) >= M2C_FIELD(var_s0, s32 *, 0x20)) {
                KPutsPlconClear(var_s1);
                M2C_FIELD(var_s0, s32 *, 0) = 0;
            }
            M2C_FIELD(var_s0, s32 *, 0x24) = (s32) (M2C_FIELD(var_s0, s32 *, 0x24) + 1);
        }
        var_s1 += 1;
        var_s0 += 0x28;
        var_s3 += 0x10;
    } while (var_s1 < 0x100U);
    var_s0_2 = 0;
    KPutsVifcodeSort();
    var_s1_2 = D_0041e494;
    do {
        if (M2C_FIELD(var_s1_2, s32 *, 0) != 0) {
            temp_a1_2 = M2C_FIELD(var_s1_2, s32 *, 4);
            if (temp_a1_2 >= 0) {
                if (temp_a1_2 < 2) {
                    KPutsSeatControlFade(var_s0_2, temp_a1_2);
                } else if (temp_a1_2 < 4) {
                    KPutsSeatControlCaution(var_s0_2, temp_a1_2);
                }
            }
        }
        var_s0_2 += 1;
        var_s1_2 += 0x28;
    } while (var_s0_2 < 4);
    KPutsSpControl();
    if (M2C_FIELD(kc, s32 *, 0x17620) != 0) {
        sceVif1PkRef(temp_s7, kc, 0xA, 0, 0, 0);
        spC = sp0 * 8;
        M2C_FIELD(temp_s2, s128 *, 0x10) = (s128) M2C_ERROR(/* unknown instruction: por $v0, $zero, $zero */);
        var_s3_2 = 0;
        M2C_FIELD(temp_s2, s32 *, 0xC) = 0x50000002;
        M2C_FIELD(temp_s2, s64 *, 0x18) = (s64) ((M2C_FIELD(temp_s2, s64 *, 0x18) & ~0xF) | 0xE);
        M2C_FIELD(temp_s2, s64 *, 0x20) = (s64) ((((0x21211212 << 0x10) | 0x2121) << 0x10) | 0x1212);
        M2C_FIELD(temp_s2, s64 *, 0x28) = 0x44;
        M2C_FIELD(temp_s2, s32 *, 0) = 0x11000000;
        M2C_FIELD(temp_s2, s128 *, 0x10) = (s64) (((((s64) M2C_FIELD(temp_s2, s128 *, 0x10) & ~0x7FFF) | 1 | 0x8000) & (-1U >> 4)) | (0x8000 << 0x2D));
        M2C_FIELD(temp_s2, s32 *, 4) = 0;
        M2C_FIELD(temp_s2, s32 *, 8) = 0;
        sceVif1PkRef(temp_s7, temp_s2, 3, 0, 0, 0);
        var_v0 = 0 * 0x10;
        do {
            if (*(kc + 0x12E40 + var_v0) == 1) {
                var_s1_3 = 2;
                var_s0_3 = SeatspSelect(2, var_s3_2);
                do {
                    sceVif1PkRef(temp_s7, var_s0_3, 7, 0, 0, 0);
                    var_s1_3 -= 1;
                    var_s0_3 += 0x70;
                } while (var_s1_3 >= 0);
            }
            var_s3_2 += 1;
            var_v0 = var_s3_2 * 0x10;
        } while (var_s3_2 < 4);
        M2C_FIELD(temp_s6, s128 *, 0x10) = (s128) M2C_ERROR(/* unknown instruction: por $a1, $zero, $zero */);
        M2C_FIELD(temp_s6, s32 *, 0xC) = 0x50000002;
        M2C_FIELD(temp_s6, s64 *, 0x18) = (s64) ((M2C_FIELD(temp_s6, s64 *, 0x18) & ~0xF) | 0xE);
        M2C_FIELD(temp_s6, s64 *, 0x20) = (s64) *(spC + gDither);
        M2C_FIELD(temp_s6, s64 *, 0x28) = 0x44;
        M2C_FIELD(temp_s6, s32 *, 0) = 0x11000000;
        M2C_FIELD(temp_s6, s128 *, 0x10) = (s64) (((((s64) M2C_FIELD(temp_s6, s128 *, 0x10) & ~0x7FFF) | 1 | 0x8000) & (-1U >> 4)) | (0x8000 << 0x2D));
        M2C_FIELD(temp_s6, s32 *, 4) = 0;
        M2C_FIELD(temp_s6, s32 *, 8) = 0;
        sceVif1PkRef(temp_s7, temp_s6, 3, 0, 0, 0);
    }
    if (M2C_FIELD(kc, s32 *, 0x176C4) != 0) {
        sceVif1PkRef(temp_s7, kc + 0xBE0, 0xA, 0, 0, 0);
        sp4 = D_00416e70 + 0x2E84;
        var_s6 = 0;
        sp8 = D_00416e70 + 0x2E8C;
        var_s3_3 = 0;
        var_v1 = 0 * 0x10;
        do {
            var_s2 = var_s3_3 + 1;
            if (M2C_FIELD((D_00416e70 + var_v1), s32 *, 0x2E80) == 1) {
                if (M2C_FIELD(D_0041ee70, s32 *, 0x6EC8) == 0) {
                    var_a0 = (M2C_UNK *)0x410000;
                } else {
                    if ((var_s6 == 0) && (*(sp4 + var_v1) == 1)) {
                        M2C_FIELD(temp_s4, s128 *, 0x10) = (s128) M2C_ERROR(/* unknown instruction: por $a1, $zero, $zero */);
                        temp_a0 = M2C_FIELD(D_0041ee70, s32 *, 0x6EC8) & 0xF;
                        M2C_FIELD(temp_s4, s32 *, 4) = 0;
                        M2C_FIELD(temp_s4, s32 *, 0) = 0x11000000;
                        M2C_FIELD(temp_s4, s64 *, 0x18) = (s64) ((M2C_FIELD(temp_s4, s64 *, 0x18) & ~0xF) | 0xE);
                        M2C_FIELD(temp_s4, s32 *, 8) = 0;
                        M2C_FIELD(temp_s4, s128 *, 0x10) = (s64) (((((s64) M2C_FIELD(temp_s4, s128 *, 0x10) & ~0x7FFF) | 1 | 0x8000) & (-1U >> 4)) | (0x8000 << 0x2D));
                        M2C_FIELD(temp_s4, s32 *, 0xC) = 0x50000002;
                        if (temp_a0 != 0) {
                            temp_v0 = (u64) ((0x3FF - *((temp_a0 * 4) + msk_451)) << 0x20) >> 0x20;
                            M2C_FIELD(temp_s4, s64 *, 0x20) = (s64) ((temp_v0 * 0x10) | ((temp_v0 << 0x18) | 0xF));
                        } else {
                            M2C_FIELD(temp_s4, s64 *, 0x20) = 5;
                        }
                        M2C_FIELD(temp_s4, s64 *, 0x28) = 9;
                        var_a1 = temp_s4;
                        var_s6 = 1;
                        goto block_39;
                    }
                    var_a0 = (M2C_UNK *)0x410000;
                    if (var_s6 == 1) {
                        var_a0 = (M2C_UNK *)0x410000;
                        if (*(sp4 + var_v1) == 0) {
                            M2C_FIELD(temp_s5, s128 *, 0x10) = (s128) M2C_ERROR(/* unknown instruction: por $a1, $zero, $zero */);
                            M2C_FIELD(temp_s5, s32 *, 0) = 0x11000000;
                            var_a1 = temp_s5;
                            M2C_FIELD(temp_s5, s32 *, 4) = 0;
                            M2C_FIELD(temp_s5, s32 *, 8) = 0;
                            M2C_FIELD(temp_s5, s32 *, 0xC) = 0x50000002;
                            var_s6 = 0;
                            M2C_FIELD(temp_s5, s64 *, 0x18) = (s64) ((M2C_FIELD(temp_s5, s64 *, 0x18) & ~0xF) | 0xE);
                            M2C_FIELD(temp_s5, s128 *, 0x10) = (s64) (((((s64) M2C_FIELD(temp_s5, s128 *, 0x10) & ~0x7FFF) | 1 | 0x8000) & (-1U >> 4)) | (0x8000 << 0x2D));
                            M2C_FIELD(temp_s5, s64 *, 0x28) = 9;
                            M2C_FIELD(temp_s5, s64 *, 0x20) = 5;
block_39:
                            sceVif1PkRef(temp_s7, var_a1, 3, 0, 0, 0);
                            var_a0 = D_00416e70;
                        }
                    }
                }
                var_s1_4 = M2C_FIELD((var_a0 + var_v1), s32 *, 0x2E88);
                var_s2 = var_s3_3 + 1;
                if (*(sp8 + var_v1) >= var_s1_4) {
                    var_a1_2 = var_s1_4;
                    do {
                        var_s1_4 += 1;
                        sceVif1PkRef(temp_s7, KspbufSelect(2, var_a1_2), 9, 0, 0, 0);
                        var_a1_2 = var_s1_4;
                    } while (*(var_v1 + (D_00416e70 + 0x2E8C)) >= var_s1_4);
                }
            }
            var_s3_3 = var_s2;
            var_v1 = var_s3_3 * 0x10;
        } while (var_s3_3 < 0x100);
        sceVif1PkRef(temp_s7, D_00419bb0, 0xA, 0, 0, 0);
    }
    var_a0_2 = M2C_FIELD(kc, u32 *, 0x12E28);
    if (var_a0_2 < (u32) M2C_FIELD(kc, u32 *, 0x12E3C)) {
        var_v1_2 = (var_a0_2 * 4) + 0x15A90 + kc;
        do {
            if (*var_v1_2 == 2) {
                *var_v1_2 = 0;
            }
            var_a0_2 += 1;
            var_v1_2 += 4;
        } while (var_a0_2 < (u32) M2C_FIELD(kc, u32 *, 0x12E3C));
    }
    M2C_FIELD(kc, s32 *, 0x12E34) = (s32) ((M2C_FIELD(kc, s32 *, 0x12E34) + 1) & 0xFFFF);
}
