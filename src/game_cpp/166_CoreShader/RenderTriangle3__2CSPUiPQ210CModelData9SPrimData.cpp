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
static s32 sp1C;
extern "C" {
M2C_UNK Normalize__7CVector(...);                 /* extern */
M2C_UNK OuterProduct__FRA3_fRA3_CfT1(...); /* extern */
M2C_UNK Unit__7CMatrix(...);                      /* extern */
M2C_UNK Unit__7CVector(...);                      /* extern */
M2C_UNK __aml__7CVectorRC7CMatrix(...); /* extern */
M2C_UNK __aml__7CVectorf(...);               /* extern */
M2C_UNK __apl__7CVectorRC7CVector(...);    /* extern */
M2C_UNK *__opRA3_f__7CVector(...);    /* extern */
f32 acosf(...);                              /* extern */
f32 asinf(...);                                     /* extern */
f32 powf(...);                             /* extern */
M2C_UNK sceVu0CopyVector(...);         /* extern */
M2C_UNK sceVu0FTOI0Vector(...); /* extern */
M2C_UNK sceVu0FTOI4Vector(...);           /* extern */
f32 sceVu0InnerProduct(...);               /* extern */
M2C_UNK sceVu0ScaleVector(...);      /* extern */
M2C_UNK sceVu0ScaleVectorXYZ(...); /* extern */
M2C_UNK sceVu0SubVector(...);       /* extern */
f32 sinf(...);                                      /* extern */
extern void *_13CSceneManager$m_pCamera;
extern f32 _2CS$g_matL2C;
extern f32 _2CS$g_matL2W;
extern M2C_UNK _2CS$g_vecLightColor;
extern f32 _2CS$g_vecLightDir;
extern f32 g_fEpsilon;
extern f32 g_fPI;
static M2C_UNK D_003b6d70;                          /* unable to generate initializer: unknown type; const */

void *RenderTriangle3__2CSPUiPQ210CModelData9SPrimData(void *arg0, void **arg1) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    s32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    s32 sp3C;
    M2C_UNK sp40;
    f32 sp50;
    f32 sp60;
    s32 sp68;
    f32 sp70;
    f32 spB0;
    s32 spB4;
    s32 spB8;
    f32 spC0;
    f32 spD0;
    f32 spE0;
    f32 spE4;
    f32 spE8;
    s32 spEC;
    f32 spF0;
    f32 sp100;
    f32 sp110;
    f32 sp130;
    f32 sp140;
    f32 sp144;
    f32 sp148;
    f32 sp150;
    s32 sp160;
    u8 *sp164;
    s32 sp168;
    f32 *sp16C;
    f32 *sp170;
    f32 *sp174;
    M2C_UNK *sp178;
    f32 *sp17C;
    f32 *sp180;
    f32 *sp184;
    f32 *sp188;
    f32 *sp18C;
    f32 *sp190;
    f32 *sp194;
    f32 *sp198;
    f32 *sp19C;
    u8 *sp1A0;
    void *sp1A4;
    void *sp1A8;
    f32 *sp1AC;
    void *sp1B0;
    s32 sp1B4;
    s32 sp1B8;
    f32 *sp1BC;
    M2C_UNK *var_s6;
    f32 *var_a0;
    f32 *var_a0_4;
    f32 *var_a0_5;
    f32 *var_a0_6;
    f32 *var_a1;
    f32 *var_a1_3;
    f32 *var_a2_2;
    f32 *var_a2_3;
    f32 *var_a3;
    f32 *var_s5;
    f32 *var_v0_3;
    f32 *var_v0_4;
    f32 *var_v0_6;
    f32 *var_v1_2;
    f32 *var_v1_3;
    f32 *var_v1_4;
    f32 *var_v1_5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f0;
    f32 var_f12;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1_2;
    s32 var_a1_4;
    s32 var_a4;
    s32 var_s1;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_5;
    s32 var_v1;
    u8 *temp_a2_2;
    u8 *var_a2;
    u8 temp_v0_3;
    void *temp_a2;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *var_s0;
    void *var_s3;
    void *var_s4;

    var_s1 = 0;
    temp_a2 = *arg1;
    sp168 = 0;
    temp_v0 = M2C_FIELD(temp_a2, s32 *, 4) & 0x7FFF;
    temp_a1 = temp_v0 * 0xC;
    sp160 = temp_v0;
    temp_a2_2 = temp_a2 + (temp_v0 * 8) + 0x1C;
    sp164 = temp_a2_2;
    var_s4 = temp_a2_2 + (temp_v0 * 4) + 4;
    var_s3 = var_s4 + temp_a1;
    sceVu0CopyVector(sp, __opRA3_f__7CVector(_13CSceneManager$m_pCamera, temp_a1, temp_a2_2));
    __aml__7CVectorRC7CMatrix(sp, (f32 *)0x3A0810);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    temp_v0_2 = (sp160 * 3) + 1;
    M2C_FIELD(arg0, s32 *, 0) = (s32) (temp_v0_2 | 0x10000000);
    temp_s0 = arg0 + 8;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    temp_s0_2 = temp_s0 + 4;
    M2C_FIELD(temp_s0, s32 *, 4) = (s32) (temp_v0_2 | 0x50000000);
    temp_s0_3 = temp_s0_2 + 4;
    M2C_FIELD(temp_s0_2, s64 *, 4) = (s64) (sp160 | 0x8000 | (0xC039 << 0x2E));
    M2C_FIELD(temp_s0_3, s64 *, 8) = 0x412;
    var_s0 = temp_s0_3 + 0x10;
    if (sp160 != 0) {
        sp16C = &sp10;
        sp170 = &sp20;
        do {
            sp10 = M2C_FIELD(var_s4, f32 *, 0);
            sp168 <<= 6;
            sp14 = M2C_FIELD(var_s4, f32 *, 4);
            sp18 = M2C_FIELD(var_s4, f32 *, 8);
            M2C_FIELD(sp16C, f32 *, 0xC) = 1.0f;
            __aml__7CVectorRC7CMatrix(sp16C, &_2CS$g_matL2C);
            var_v0 = 1;
            if (!(sp1C < sp10)) {
                var_v0 = 0;
            }
            temp_f2 = -sp1C;
            if (sp10 < temp_f2) {
                var_v0 |= 2;
            }
            if (sp1C < sp14) {
                var_v0 |= 4;
            }
            if (sp14 < temp_f2) {
                var_v0 |= 8;
            }
            var_v1 = var_v0;
            if (sp1C < sp18) {
                var_v1 |= 0x10;
            }
            if (sp18 < temp_f2) {
                var_v0_2 = sp168 | 0x20 | var_v1;
            } else {
                var_v0_2 = sp168 | var_v1;
            }
            temp_f21 = 1.0f / sp1C;
            sp168 = var_v0_2;
            var_s6 = &_2CS$g_vecLightColor;
            sp1B4 = var_s1 + 1;
            var_s5 = &_2CS$g_vecLightDir;
            sp1A0 = sp164 + 4;
            var_s2 = 2;
            sp1A8 = var_s4 + 0xC;
            sp1B0 = var_s3 + 0xC;
            __aml__7CVectorf(sp16C, temp_f21);
            sp20 = M2C_FIELD(var_s3, f32 *, 0);
            sp24 = M2C_FIELD(var_s3, f32 *, 4);
            sp28 = M2C_FIELD(var_s3, f32 *, 8);
            sp2C = 0;
            __aml__7CVectorRC7CMatrix(sp170, &_2CS$g_matL2W);
            temp_f0 = acosf(sp170, M2C_FIELD(sp170, f32 *, 4));
            temp_f0_2 = asinf(sp20 / sinf(temp_f0));
            sp38 = 1.0f;
            temp_s0_4 = var_s0 + 0x10;
            sp30 = temp_f0_2 / g_fPI;
            sp34 = 1.0f - ((temp_f0 / g_fPI) - 0.25f);
            sceVu0ScaleVector(var_s0, &sp30, temp_f21);
            sp194 = &sp50;
            sp19C = &sp60;
            sp1BC = &spB0;
            sp17C = &spC0;
            sp20 = 0.0f;
            sp180 = &spD0;
            sp1AC = &sp70;
            sp184 = &spF0;
            sp188 = &sp100;
            sp18C = &sp110;
            sp198 = &sp140;
            sp190 = &sp130;
            sp24 = 0.0f;
            sp28 = 0.0f;
            sp2C = 0;
            sp30 = M2C_FIELD(var_s3, f32 *, 0);
            sp34 = M2C_FIELD(var_s3, f32 *, 4);
            sp38 = M2C_FIELD(var_s3, f32 *, 8);
            sp3C = 0;
            var_a0 = &_2CS$g_vecLightDir;
loop_16:
            var_f12 = -sceVu0InnerProduct(var_a0, &sp30);
            if (var_f12 < sp20) {
                var_f12 = 0.0f;
            }
            sceVu0ScaleVectorXYZ(&sp40, var_s6, var_f12);
            var_s6 += 0x10;
            sceVu0CopyVector(&sp50, &sp40);
            var_s5 += 0x10;
            var_s2 -= 1;
            __apl__7CVectorRC7CVector(&sp20, sp194);
            var_a0 = var_s5;
            if (var_s2 >= 0) {
                goto loop_16;
            }
            __apl__7CVectorRC7CVector(&sp20, (f32 *)0x3A0740);
            sp1A4 = temp_s0_4 + 0x10;
            var_a1 = &sp20;
            var_a2 = sp164;
            var_a0_2 = 3;
            var_v1_2 = sp194;
loop_20:
            temp_f1 = *var_a1;
            temp_v0_3 = *var_a2;
            if (temp_f1 > 1.0f) {
                var_f0 = (f32) temp_v0_3;
            } else {
                var_f0 = (f32) temp_v0_3 * temp_f1;
            }
            *var_v1_2 = var_f0;
            var_v1_2 += 4;
            var_a2 += 1;
            var_a0_2 -= 1;
            var_a1 += 4;
            if (var_a0_2 >= 0) {
                goto loop_20;
            }
            var_s2_2 = 0;
            sp178 = &sp40;
            sp28 = 0.0f;
            sp174 = sp198;
            sp24 = 0.0f;
            sp20 = 0.0f;
            temp_f20 = g_fEpsilon;
            var_a0_3 = 0 * 0x10;
loop_25:
            sp1B8 = var_a0_3;
            sceVu0CopyVector(&sp60, __opRA3_f__7CVector(var_a0_3 + &_2CS$g_vecLightDir));
            sp60 = -sp60;
            M2C_FIELD(sp19C, f32 *, 4) = (f32) -M2C_FIELD(sp19C, f32 *, 4);
            M2C_FIELD(sp19C, f32 *, 8) = (f32) -M2C_FIELD(sp19C, f32 *, 8);
            Unit__7CMatrix(&sp70);
            spB0 = 0.0f;
            M2C_FIELD(sp1BC, f32 *, 4) = 1.0f;
            spB8 = 0;
            M2C_FIELD(sp1BC, f32 *, 0xC) = 1.0f;
            Unit__7CVector(&spC0);
            Unit__7CVector(&spD0);
            temp_f1_2 = M2C_FIELD(var_s3, f32 *, 0);
            temp_f2_2 = M2C_FIELD(var_s3, f32 *, 8);
            spE0 = temp_f1_2;
            spE4 = M2C_FIELD(var_s3, f32 *, 4);
            spE8 = temp_f2_2;
            spEC = 0;
            if (temp_f1_2 < temp_f20) {
                temp_f0_3 = -temp_f20;
                if (temp_f0_3 < temp_f1_2) {
                    if ((temp_f2_2 < temp_f20) && (temp_f0_3 < temp_f2_2)) {
                        spB4 = 0;
                        spB0 = -M2C_FIELD(&spE0, f32 *, 4);
                    }
                }
            }
            var_s2_2 += 1;
            OuterProduct__FRA3_fRA3_CfT1(sp17C, sp1BC, &spE0);
            OuterProduct__FRA3_fRA3_CfT1(sp180, &spE0, sp17C);
            var_a2_2 = sp180;
            var_a0_4 = &spE0;
            var_v1_3 = sp17C;
            var_a1_2 = 2;
            var_v0_3 = sp1AC;
loop_33:
            temp_f0_4 = *var_v1_3;
            var_a1_2 -= 1;
            var_v1_3 += 4;
            M2C_FIELD(var_v0_3, f32 *, 0) = temp_f0_4;
            temp_f1_3 = *var_a2_2;
            var_a2_2 += 4;
            M2C_FIELD(var_v0_3, f32 *, 4) = temp_f1_3;
            temp_f0_5 = *var_a0_4;
            var_a0_4 += 4;
            M2C_FIELD(var_v0_3, f32 *, 8) = temp_f0_5;
            var_v0_3 += 0x10;
            if (var_a1_2 >= 0) {
                goto loop_33;
            }
            __aml__7CVectorRC7CMatrix(sp19C, sp1AC, var_a2_2);
            sp60 = -sp60;
            M2C_FIELD(sp19C, f32 *, 4) = (f32) -M2C_FIELD(sp19C, f32 *, 4);
            Unit__7CMatrix(&spF0);
            var_a3 = sp18C;
            var_a2_3 = &spE0;
            var_a1_3 = sp188;
            var_a4 = 2;
            var_a0_5 = sp180;
            var_v1_4 = sp184;
            var_v0_4 = sp17C;
loop_35:
            temp_f0_6 = *var_v0_4;
            var_a4 -= 1;
            var_v0_4 += 4;
            *var_v1_4 = temp_f0_6;
            var_v1_4 += 4;
            temp_f0_7 = *var_a0_5;
            var_a0_5 += 4;
            *var_a1_3 = temp_f0_7;
            var_a1_3 += 4;
            temp_f0_8 = *var_a2_3;
            var_a2_3 += 4;
            *var_a3 = temp_f0_8;
            var_a3 += 4;
            if (var_a4 >= 0) {
                goto loop_35;
            }
            __aml__7CVectorRC7CMatrix(sp19C, sp184, var_a2_3, var_a3, var_a4);
            Unit__7CVector(&sp130);
            sp140 = M2C_FIELD(var_s4, f32 *, 0);
            sp144 = M2C_FIELD(var_s4, f32 *, 4);
            sp148 = M2C_FIELD(var_s4, f32 *, 8);
            M2C_FIELD(sp174, f32 *, 0xC) = 1.0f;
            sceVu0SubVector(&sp130, sp, sp174);
            Normalize__7CVector(&sp130);
            temp_f0_9 = sceVu0InnerProduct(sp19C, &sp130);
            var_v0_5 = var_s2_2 < 3;
            if (temp_f0_9 > 0.0f) {
                sceVu0ScaleVectorXYZ(sp178, sp1B8 + &_2CS$g_vecLightColor, powf(temp_f0_9, 0x40A00000));
                sceVu0CopyVector(&sp150, sp178);
                __apl__7CVectorRC7CVector(&sp20, &sp150);
                var_v0_5 = var_s2_2 < 3;
            }
            var_a0_3 = var_s2_2 * 0x10;
            if (var_v0_5 != 0) {
                goto loop_25;
            }
            var_a0_6 = &sp20;
            var_v1_5 = sp19C;
            var_v0_6 = sp194;
            var_a1_4 = 2;
loop_40:
            M2C_ERROR(/* unknown instruction: ldl $a3, 0x7($a6) */);
            M2C_ERROR(/* unknown instruction: ldr $a3, ($a6) */);
            M2C_ERROR(/* unknown instruction: sdl $a3, 0x67($sp) */);
            sp68 = M2C_FIELD(&D_003b6d70, s32 *, 8);
            temp_f1_4 = *var_v0_6 + (*var_v1_5 * *var_a0_6);
            *var_v0_6 = temp_f1_4;
            if (temp_f1_4 > 255.0f) {
                *var_v0_6 = 255.0f;
            }
            var_a0_6 += 4;
            var_v1_5 += 4;
            var_a1_4 -= 1;
            var_v0_6 += 4;
            if (var_a1_4 >= 0) {
                goto loop_40;
            }
            sceVu0FTOI0Vector(temp_s0_4, sp194, &D_003b6d70, M2C_ERROR(/* unknown instruction: sdr $a3, 0x60($sp) */), M2C_FIELD(&D_003b6d70, s32 *, 8));
            var_s1 = sp1B4;
            sp164 = sp1A0;
            var_s4 = sp1A8;
            __aml__7CVectorRC7CMatrix(sp16C, _13CSceneManager$m_pCamera + 0xA0);
            var_s3 = sp1B0;
            sceVu0FTOI4Vector(sp1A4, sp16C);
            var_s0 = sp1A4 + 0xC + 4;
            M2C_FIELD(sp1A4, s32 *, 0xC) = (s32) (!(sp168 & 0x3FFFF) ? 0 : 0x8000);
        } while (var_s1 < sp160);
    }
    return var_s0;
}
}
