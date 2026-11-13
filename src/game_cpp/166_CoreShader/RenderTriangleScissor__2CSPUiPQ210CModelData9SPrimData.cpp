/* First draft (m2c --valid-syntax), not yet cleaned up: types are placeholders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_SYNC() (0)
#define M2C_BREAK() (0)
#define M2C_TRAP_IF(cond) (0)
#define NULL 0
#define M2C_UNK s32
typedef long long s128;
static char sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
extern "C" {
M2C_UNK Reset__Q22CS13SNodeArraySet(...);     /* extern */
void *ScissorTriangle__2CSPUiUiPQ22CS13SNodeArraySet(...); /* extern */
M2C_UNK __apl__7CVectorRC7CVector(...);    /* extern */
M2C_UNK sceVu0CopyVector(...);   /* extern */
f32 sceVu0InnerProduct(...);           /* extern */
M2C_UNK sceVu0ScaleVectorXYZ(...); /* extern */
s32 sceVu0ViewVolumeClip__2CSPfPA3_fT1(...); /* extern */
extern M2C_UNK _2CS$g_matL2C;
extern f32 _2CS$g_vecAmbient;
extern M2C_UNK _2CS$g_vecLightColor;
extern M2C_UNK _2CS$g_vecLightDir;

void *RenderTriangleScissor__2CSPUiPQ210CModelData9SPrimData(void *arg0, void *arg1) {
    s32 sp30;
    f32 sp1090;
    f32 sp1094;
    f32 sp1098;
    f32 sp10A0;
    s32 sp10A4;
    s32 sp10A8;
    s32 sp10AC;
    f32 sp10B0;
    f32 sp10B4;
    f32 sp10B8;
    s32 sp10BC;
    f32 sp10C0;
    f32 sp10D0;
    M2C_UNK sp10E0;
    void *sp3210;
    void *sp3214;
    s32 sp3218;
    s32 sp321C;
    s32 sp3220;
    s32 sp3224;
    s32 sp3228;
    f32 *sp322C;
    s32 sp3230;
    s32 sp3234;
    M2C_UNK *sp3238;
    s32 sp323C;
    s32 sp3240;
    f32 *sp3244;
    s32 sp3248;
    void *sp324C;
    M2C_UNK *var_s4;
    M2C_UNK *var_s5;
    f32 *var_a0;
    f32 *var_a1;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f12;
    s32 *temp_a5;
    s32 *var_v1;
    s32 temp_a4;
    s32 temp_s8;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_a4;
    s32 var_s2;
    s32 var_s7;
    s32 var_s8;
    s32 var_v0;
    s32 var_v0_2;
    u8 *var_v1_2;
    u8 temp_v0_3;
    void *temp_a0;
    void *temp_a1;
    void *temp_v0;
    void *temp_v1_2;
    void *temp_v1_3;
    void *var_s0;

    sp3214 = arg1;
    var_s8 = 0;
    temp_v0 = M2C_FIELD(sp3214, void **, 0);
    sp3210 = arg0;
    sp3220 = temp_v0 + 0x18;
    temp_v1 = M2C_FIELD(temp_v0, s32 *, 4) & 0x7FFF;
    sp3218 = temp_v1;
    temp_v0_2 = sp3220 + (temp_v1 * 8) + 4;
    sp3224 = temp_v0_2;
    temp_v1_2 = temp_v0_2 + (temp_v1 * 4) + 4;
    var_s0 = temp_v1_2;
    sp321C = (((u32) M2C_FIELD(temp_v0, u32 *, 8) >> 0xF) & 0x58) | 0x25;
    sp3228 = temp_v1_2 + (temp_v1 * 0xC);
    if (sp3218 != 0) {
        var_v1 = &sp30;
        var_v0 = sp3218;
        do {
            *var_v1 = 0;
            var_v0 -= 1;
            var_v1 += 0x40;
        } while (var_v0 != 0);
    }
    var_s7 = 0;
    if (sp3218 != 0) {
        sp3230 = 0x10000;
        sp3234 = 0x20000;
        sp322C = &sp1090;
        sp3230 = 0x10410;
        sp3234 = 0x20820;
        do {
            sp1090 = M2C_FIELD(var_s0, f32 *, 0);
            sp1094 = M2C_FIELD(var_s0, f32 *, 4);
            sp1098 = M2C_FIELD(var_s0, f32 *, 8);
            temp_a4 = var_s7 + 1;
            sp324C = var_s0 + 0xC;
            M2C_FIELD(sp322C, f32 *, 0xC) = 1.0f;
            sp3248 = temp_a4;
            temp_s8 = var_s8 | (sceVu0ViewVolumeClip__2CSPfPA3_fT1(sp + (var_s7 << 6) + 0x20, &_2CS$g_matL2C, sp322C, sp322C, temp_a4) & 0x3F);
            if ((var_s7 >= 2) && (temp_s8 & 0x3FFFF) && ((temp_s8 & sp3230) != sp3230) && ((temp_s8 & sp3234) != sp3234) && ((temp_s8 & 0x1041) != 0x1041) && ((temp_s8 & 0x2082) != 0x2082) && ((temp_s8 & 0x4104) != 0x4104)) {
                var_a4 = var_s7 - 2;
                if ((temp_s8 & 0x8208) != 0x8208) {
                    sp3238 = &sp10E0;
                    if (var_s7 >= var_a4) {
                        var_v0_2 = var_a4 << 6;
                        do {
                            temp_a5 = &sp30 + var_v0_2;
                            sp323C = var_a4 + 1;
                            if (*temp_a5 == 0) {
                                temp_a1 = sp + var_v0_2;
                                temp_v1_3 = (var_a4 * 8) + sp3220;
                                temp_a0 = sp3228 + (var_a4 * 0xC);
                                M2C_FIELD(temp_a1, f32 *, 0x10) = (f32) M2C_FIELD(temp_v1_3, f32 *, 0);
                                *temp_a5 = 1;
                                sp3240 = var_a4 * 4;
                                M2C_FIELD(temp_a1, f32 *, 0x14) = (f32) M2C_FIELD(temp_v1_3, f32 *, 4);
                                M2C_FIELD(temp_a1, f32 *, 0x18) = 1.0f;
                                sp10A0 = 0.0f;
                                var_s5 = &_2CS$g_vecLightColor;
                                sp3244 = &sp10B0;
                                var_s4 = &_2CS$g_vecLightDir;
                                sp10A4 = 0;
                                sp10A8 = 0;
                                sp10AC = 0;
                                var_s2 = 2;
                                sp10B0 = M2C_FIELD(temp_a0, f32 *, 0);
                                sp10B4 = M2C_FIELD(temp_a0, f32 *, 4);
                                sp10B8 = M2C_FIELD(temp_a0, f32 *, 8);
                                sp10BC = 0;
                                do {
                                    var_f12 = -sceVu0InnerProduct(var_s4, sp3244);
                                    if (var_f12 < sp10A0) {
                                        var_f12 = 0.0f;
                                    }
                                    sceVu0ScaleVectorXYZ(&sp10C0, var_s5, var_f12);
                                    var_s5 += 0x10;
                                    sceVu0CopyVector(&sp10D0, &sp10C0);
                                    var_s4 += 0x10;
                                    var_s2 -= 1;
                                    __apl__7CVectorRC7CVector(&sp10A0, &sp10D0);
                                } while (var_s2 >= 0);
                                __apl__7CVectorRC7CVector(&sp10A0, &_2CS$g_vecAmbient);
                                var_a0 = &sp10A0;
                                var_a1 = &sp10D0;
                                var_v1_2 = sp3240 + sp3224;
                                var_a2 = 3;
                                do {
                                    temp_f1 = *var_a0;
                                    temp_v0_3 = *var_v1_2;
                                    if (temp_f1 > 1.0f) {
                                        var_f0 = (f32) temp_v0_3;
                                    } else {
                                        var_f0 = (f32) temp_v0_3 * temp_f1;
                                    }
                                    *var_a1 = var_f0;
                                    var_a1 += 4;
                                    var_v1_2 += 1;
                                    var_a2 -= 1;
                                    var_a0 += 4;
                                } while (var_a2 >= 0);
                                sceVu0CopyVector(sp + var_v0_2, &sp10D0, var_a2, sp3224);
                            }
                            var_a4 = sp323C;
                            var_v0_2 = var_a4 << 6;
                        } while (var_s7 >= var_a4);
                    }
                    Reset__Q22CS13SNodeArraySet(&sp10E0);
                    var_a0_2 = 0;
                    do {
                        temp_v0_4 = (var_s7 + var_a0_2) << 6;
                        var_a0_2 += 1;
                        M2C_ERROR(/* unknown instruction: ldl $a4, -0x79($v0) */);
                        M2C_ERROR(/* unknown instruction: ldr $a4, -0x80($v0) */);
                        M2C_ERROR(/* unknown instruction: ldl $a5, -0x71($v0) */);
                        M2C_ERROR(/* unknown instruction: ldr $a5, -0x78($v0) */);
                        M2C_ERROR(/* unknown instruction: ldl $a2, -0x69($v0) */);
                        M2C_ERROR(/* unknown instruction: ldr $a2, -0x70($v0) */);
                        M2C_ERROR(/* unknown instruction: ldl $a3, -0x61($v0) */);
                        M2C_ERROR(/* unknown instruction: ldr $a3, -0x68($v0) */);
                        M2C_ERROR(/* unknown instruction: sdl $a4, 0x7($a1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a4, ($a1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a5, 0xf($a1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a5, 0x8($a1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a2, 0x17($a1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a2, 0x10($a1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a3, 0x1f($a1) */);
                        M2C_ERROR(/* unknown instruction: ldl $a4, -0x59($v0) */);
                        M2C_ERROR(/* unknown instruction: ldr $a4, -0x60($v0) */);
                        M2C_ERROR(/* unknown instruction: ldl $a5, -0x51($v0) */);
                        M2C_ERROR(/* unknown instruction: ldr $a5, -0x58($v0) */);
                        M2C_ERROR(/* unknown instruction: sdl $a4, 0x27($a1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a5, 0x2f($a1) */);
                    } while (var_a0_2 < 3);
                    sp3210 = ScissorTriangle__2CSPUiUiPQ22CS13SNodeArraySet(sp3210, sp321C, sp3238, M2C_ERROR(/* unknown instruction: sdr $a3, 0x18($a1) */), M2C_ERROR(/* unknown instruction: sdr $a4, 0x20($a1) */), M2C_ERROR(/* unknown instruction: sdr $a5, 0x28($a1) */));
                }
            }
            var_s7 = sp3248;
            var_s8 = temp_s8 << 6;
            var_s0 = sp324C;
        } while (var_s7 < sp3218);
    }
    M2C_FIELD(sp3210, s32 *, 8) = 0;
    M2C_FIELD(sp3210, s32 *, 0) = (s32) (M2C_FIELD(sp3214, s32 *, 4) | 0x40000000);
    M2C_FIELD(sp3210, void **, 4) = (void *) M2C_FIELD(sp3214, void **, 0);
    M2C_FIELD(sp3210, s32 *, 0xC) = 0;
    return sp3210 + 0x10;
}
}
