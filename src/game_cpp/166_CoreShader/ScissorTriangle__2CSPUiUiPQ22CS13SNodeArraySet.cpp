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
static s32 sp8;
extern "C" {
s32 ClipCheck__2CSPQ22CS5SNodeT1(...); /* extern */
M2C_UNK InterpolateNode__2CSPQ22CS5SNodeT1T1fi(...); /* extern */
M2C_UNK sceVu0ApplyMatrix(...);  /* extern */
M2C_UNK sceVu0FTOI0Vector(...);          /* extern */
M2C_UNK sceVu0FTOI4Vector(...);          /* extern */
M2C_UNK sceVu0ScaleVector(...);     /* extern */
extern void *_13CSceneManager$m_pCamera;
extern M2C_UNK _2CS$g_scissorPlane;
extern f32 g_fEpsilon;

void *ScissorTriangle__2CSPUiUiPQ22CS13SNodeArraySet(void *arg0, s32 arg1, void *arg2) {
    f32 spC;
    s32 sp40;
    s32 sp50;
    void *sp54;
    M2C_UNK var_f20;
    f32 temp_f0;
    f32 temp_f21;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    s32 temp_a0_2;
    s32 temp_a3;
    s32 temp_s6;
    s32 temp_s8;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_s3;
    s32 var_v0;
    void *temp_a0;
    void *temp_a0_3;
    void *temp_s0;
    void *temp_s2;
    void *temp_s4;
    void *temp_s4_2;
    void *temp_s4_3;
    void *temp_v0;
    void *temp_v1_3;
    void *var_s0;
    void *var_s1;
    void *var_s1_2;
    void *var_s2;
    void *var_s4;
    void *var_s5;

    var_s4 = arg0;
    var_s5 = M2C_FIELD(arg2, void **, 0x2120);
    M2C_FIELD(var_s5, s32 *, 0x1080) = 3;
    sp40 = arg1;
    var_a1 = 0;
    var_s1 = M2C_FIELD(arg2, void **, 0x2124);
    if (M2C_FIELD(&_2CS$g_scissorPlane, s32 *, 0x30) > 0) {
        do {
            var_f20 = 0x3F800000;
            temp_v0 = (var_a1 * 8) + &_2CS$g_scissorPlane;
            temp_a3 = M2C_FIELD(temp_v0, s32 *, 0);
            if (temp_a3 & 0x10) {
                var_f20 = 0xBF800000;
            }
            temp_s8 = M2C_FIELD(temp_v0, s32 *, 4);
            temp_s6 = temp_a3 & 0xF;
            sp50 = var_a1 + 1;
            var_a0 = 0;
            sp54 = arg2 + 0x1090;
            if (M2C_FIELD(var_s5, s32 *, 0x1080) > 0) {
                var_v0 = 1;
                do {
                    temp_s2 = var_s5 + (var_a0 << 6);
                    temp_s0 = var_s5 + ((var_v0 % M2C_FIELD(var_s5, s32 *, 0x1080)) << 6);
                    temp_v1 = temp_s8 & ClipCheck__2CSPQ22CS5SNodeT1(temp_s2, temp_s0, M2C_FIELD(var_s5, s32 *, 0x1080));
                    if (temp_v1 == 0) {
                        M2C_FIELD(var_s1, s32 *, 0x1080) = (s32) (M2C_FIELD(var_s1, s32 *, 0x1080) + 1);
                        M2C_ERROR(/* unknown instruction: ldl $v0, 0x7($s2) */);
                        M2C_ERROR(/* unknown instruction: ldr $v0, ($s2) */);
                        M2C_ERROR(/* unknown instruction: ldl $a0, 0xf($s2) */);
                        M2C_ERROR(/* unknown instruction: ldr $a0, 0x8($s2) */);
                        M2C_ERROR(/* unknown instruction: ldl $a1, 0x17($s2) */);
                        M2C_ERROR(/* unknown instruction: ldr $a1, 0x10($s2) */);
                        M2C_ERROR(/* unknown instruction: ldl $a2, 0x1f($s2) */);
                        M2C_ERROR(/* unknown instruction: ldr $a2, 0x18($s2) */);
                        M2C_ERROR(/* unknown instruction: sdl $v0, 0x7($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $v0, ($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a0, 0xf($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a0, 0x8($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a1, 0x17($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a1, 0x10($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a2, 0x1f($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a2, 0x18($v1) */);
                        M2C_ERROR(/* unknown instruction: ldl $v0, 0x27($s2) */);
                        M2C_ERROR(/* unknown instruction: ldr $v0, 0x20($s2) */);
                        M2C_ERROR(/* unknown instruction: ldl $a0, 0x2f($s2) */);
                        M2C_ERROR(/* unknown instruction: ldr $a0, 0x28($s2) */);
                        M2C_ERROR(/* unknown instruction: sdl $v0, 0x27($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $v0, 0x20($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a0, 0x2f($v1) */);
                        goto block_13;
                    }
                    temp_v0_2 = temp_v1 & 0xFC0;
                    if (temp_v1 & 0x3F) {
                        if (temp_v0_2 == 0) {
                            InterpolateNode__2CSPQ22CS5SNodeT1T1fi(sp, temp_s2, temp_s0, temp_s6, var_f20);
                            M2C_FIELD(var_s1, s32 *, 0x1080) = (s32) (M2C_FIELD(var_s1, s32 *, 0x1080) + 1);
                            M2C_ERROR(/* unknown instruction: ldl $v0, 0x7($s2) */);
                            M2C_ERROR(/* unknown instruction: ldr $v0, ($s2) */);
                            M2C_ERROR(/* unknown instruction: ldl $a0, 0xf($s2) */);
                            M2C_ERROR(/* unknown instruction: ldr $a0, 0x8($s2) */);
                            M2C_ERROR(/* unknown instruction: ldl $a1, 0x17($s2) */);
                            M2C_ERROR(/* unknown instruction: ldr $a1, 0x10($s2) */);
                            M2C_ERROR(/* unknown instruction: ldl $a2, 0x1f($s2) */);
                            M2C_ERROR(/* unknown instruction: ldr $a2, 0x18($s2) */);
                            M2C_ERROR(/* unknown instruction: sdl $v0, 0x7($v1) */);
                            M2C_ERROR(/* unknown instruction: sdr $v0, ($v1) */);
                            M2C_ERROR(/* unknown instruction: sdl $a0, 0xf($v1) */);
                            M2C_ERROR(/* unknown instruction: sdr $a0, 0x8($v1) */);
                            M2C_ERROR(/* unknown instruction: sdl $a1, 0x17($v1) */);
                            M2C_ERROR(/* unknown instruction: sdr $a1, 0x10($v1) */);
                            M2C_ERROR(/* unknown instruction: sdl $a2, 0x1f($v1) */);
                            M2C_ERROR(/* unknown instruction: sdr $a2, 0x18($v1) */);
                            M2C_ERROR(/* unknown instruction: ldl $v0, 0x27($s2) */);
                            M2C_ERROR(/* unknown instruction: ldr $v0, 0x20($s2) */);
                            M2C_ERROR(/* unknown instruction: ldl $a0, 0x2f($s2) */);
                            M2C_ERROR(/* unknown instruction: ldr $a0, 0x28($s2) */);
                            M2C_ERROR(/* unknown instruction: sdl $v0, 0x27($v1) */);
                            M2C_ERROR(/* unknown instruction: sdr $v0, 0x20($v1) */);
                            M2C_ERROR(/* unknown instruction: sdl $a0, 0x2f($v1) */);
                            M2C_ERROR(/* unknown instruction: sdr $a0, 0x28($v1) */);
                            goto block_12;
                        }
                    } else if (temp_v0_2 != 0) {
                        InterpolateNode__2CSPQ22CS5SNodeT1T1fi(sp, temp_s2, temp_s0, temp_s6, var_f20);
block_12:
                        M2C_FIELD(var_s1, s32 *, 0x1080) = (s32) (M2C_FIELD(var_s1, s32 *, 0x1080) + 1);
                        M2C_ERROR(/* unknown instruction: ldl $v0, 0x7($sp) */);
                        M2C_ERROR(/* unknown instruction: ldr $v0, ($sp) */);
                        M2C_ERROR(/* unknown instruction: ldl $a0, 0xf($sp) */);
                        M2C_ERROR(/* unknown instruction: ldr $a0, 0x8($sp) */);
                        M2C_ERROR(/* unknown instruction: ldl $a1, 0x17($sp) */);
                        M2C_ERROR(/* unknown instruction: ldr $a1, 0x10($sp) */);
                        M2C_ERROR(/* unknown instruction: ldl $a2, 0x1f($sp) */);
                        M2C_ERROR(/* unknown instruction: ldr $a2, 0x18($sp) */);
                        M2C_ERROR(/* unknown instruction: sdl $v0, 0x7($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $v0, ($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a0, 0xf($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a0, 0x8($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a1, 0x17($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a1, 0x10($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a2, 0x1f($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $a2, 0x18($v1) */);
                        M2C_ERROR(/* unknown instruction: ldl $v0, 0x27($sp) */);
                        M2C_ERROR(/* unknown instruction: ldr $v0, 0x20($sp) */);
                        M2C_ERROR(/* unknown instruction: ldl $a0, 0x2f($sp) */);
                        M2C_ERROR(/* unknown instruction: ldr $a0, 0x28($sp) */);
                        M2C_ERROR(/* unknown instruction: sdl $v0, 0x27($v1) */);
                        M2C_ERROR(/* unknown instruction: sdr $v0, 0x20($v1) */);
                        M2C_ERROR(/* unknown instruction: sdl $a0, 0x2f($v1) */);
block_13:
                        M2C_ERROR(/* unknown instruction: sdr $a0, 0x28($v1) */);
                    }
                    var_a0 = var_v0;
                    var_v0 = var_a0 + 1;
                } while (var_a0 < M2C_FIELD(var_s5, s32 *, 0x1080));
            }
            var_a1 = sp50;
            temp_v1_2 = M2C_FIELD(arg2, s32 *, 0x212C) == 0;
            temp_a0 = (temp_v1_2 != 0) ? arg2 : sp54;
            M2C_FIELD(arg2, s32 *, 0x212C) = temp_v1_2;
            M2C_FIELD(temp_a0, s32 *, 0x1080) = 0;
            var_s1 = temp_a0;
            M2C_FIELD(arg2, void **, 0x2124) = temp_a0;
            temp_v1_3 = (temp_v1_2 * 0x1090) + arg2;
            var_s5 = temp_v1_3;
            M2C_FIELD(arg2, void **, 0x2120) = temp_v1_3;
        } while (var_a1 < M2C_FIELD(&_2CS$g_scissorPlane, s32 *, 0x30));
    }
    temp_a0_2 = M2C_FIELD(var_s5, s32 *, 0x1080);
    if (temp_a0_2 != 0) {
        M2C_FIELD(var_s4, s32 *, 4) = 0;
        temp_v0_3 = (temp_a0_2 * 3) + 1;
        M2C_FIELD(var_s4, s32 *, 0) = (s32) (temp_v0_3 | 0x10000000);
        temp_s4 = var_s4 + 8;
        var_s3 = 0;
        M2C_FIELD(var_s4, s32 *, 8) = 0x13000000;
        temp_s4_2 = temp_s4 + 4;
        M2C_FIELD(temp_s4, s32 *, 4) = (s32) (temp_v0_3 | 0x50000000);
        temp_s4_3 = temp_s4_2 + 4;
        M2C_FIELD(temp_s4_3, s64 *, 8) = 0x412;
        M2C_FIELD(temp_s4_2, s64 *, 4) = (s64) (M2C_FIELD(var_s5, s32 *, 0x1080) | 0x8000 | (0xC000 << 0x2E) | (((s64) sp40 << 0x2F) | (0x8000 << 0x1F)));
        var_s4 = temp_s4_3 + 0x10;
        temp_f25 = M2C_FIELD(_13CSceneManager$m_pCamera, f32 *, 0x1BC);
        temp_f24 = M2C_FIELD(_13CSceneManager$m_pCamera, f32 *, 0x1CC);
        if (M2C_FIELD(var_s5, s32 *, 0x1080) > 0) {
            var_s1_2 = var_s5 + 0x20;
            var_s0 = var_s5;
            temp_f23 = g_fEpsilon;
            var_s2 = var_s4 + 0x10;
            do {
                temp_f21 = 1.0f / M2C_FIELD(var_s0, f32 *, 0x2C);
                sceVu0ScaleVector(sp, var_s1_2, temp_f21);
                sceVu0ApplyMatrix(sp, _13CSceneManager$m_pCamera + 0x160, sp);
                temp_f0 = 255.0f - (temp_f24 * (sp8 - temp_f25));
                spC = temp_f0;
                if (temp_f0 < temp_f23) {
                    spC = 0.0f;
                } else if (temp_f0 > 255.0f) {
                    spC = 255.0f;
                }
                temp_a0_3 = var_s4;
                var_s4 += 0x30;
                sceVu0ScaleVector(temp_a0_3, var_s1_2 - 0x10, temp_f21);
                var_s3 += 1;
                sceVu0FTOI0Vector(var_s2, var_s0);
                var_s1_2 += 0x40;
                sceVu0FTOI4Vector(var_s2 + 0x10, sp);
                var_s2 = var_s4 + 0x10;
                var_s0 += 0x40;
            } while (var_s3 < M2C_FIELD(var_s5, s32 *, 0x1080));
        }
    }
    return var_s4;
}
}
