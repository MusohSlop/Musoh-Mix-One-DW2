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
M2C_UNK RotateX__7CMatrixf(...);            /* extern */
M2C_UNK RotateY__7CMatrixf(...);            /* extern */
M2C_UNK RotateZ__7CMatrixf(...);            /* extern */
M2C_UNK Trace__FPCce(...);          /* extern */
void *__opRA3_A3_f__7CMatrix(...);               /* extern */
M2C_UNK memset(...);           /* extern */
M2C_UNK sceVu0CopyMatrix(...);      /* extern */
static M2C_UNK D_003b6fc0;                          /* unable to generate initializer: unknown type; const */

void SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    s16 temp_a0;
    s16 temp_a0_2;
    s32 temp_s6;
    s32 var_a1;
    u16 temp_a2;
    u32 var_s3;
    void *temp_s0;
    void *temp_s2;
    void *var_s1;

    var_s3 = 0;
    var_s1 = arg1 + 0x10;
    temp_s6 = M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)), s32 *, 0x108);
    if (M2C_FIELD(arg1, u32 *, 4) != 0) {
        do {
            temp_a0 = M2C_FIELD(var_s1, s16 *, 0xC);
            temp_a0_2 = M2C_FIELD(var_s1, s16 *, 0xE);
            temp_s0 = (temp_a0 * 0xC0) + temp_s6;
            temp_s2 = M2C_FIELD(arg0, s32 *, 0x110) + (temp_a0 * 0x50);
            temp_a2 = (u16) M2C_FIELD(var_s1, s16 *, 0xE);
            if (temp_a0_2 != 1) {
                if (temp_a0_2 < 2) {
                    var_a1 = temp_a2 << 0x10;
                    if (temp_a0_2 != 0) {
                        goto block_15;
                    }
                    temp_f21 = M2C_FIELD(var_s1, f32 *, 0);
                    temp_f22 = M2C_FIELD(var_s1, f32 *, 4);
                    temp_f20 = M2C_FIELD(var_s1, f32 *, 8);
                    memset(temp_s0, 0, 0x40);
                    M2C_FIELD(temp_s0, f32 *, 0) = temp_f21;
                    M2C_FIELD(temp_s0, f32 *, 0x14) = temp_f22;
                    M2C_FIELD(temp_s0, f32 *, 0x28) = temp_f20;
                    M2C_FIELD(temp_s0, f32 *, 0x3C) = 1.0f;
                    RotateX__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 0x10));
                    RotateY__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 0x14));
                    RotateZ__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 0x18));
                    M2C_FIELD(temp_s0, f32 *, 0x30) = (f32) M2C_FIELD(var_s1, f32 *, 0x20);
                    M2C_FIELD(temp_s0, f32 *, 0x34) = (f32) M2C_FIELD(var_s1, f32 *, 0x24);
                    M2C_FIELD(temp_s0, f32 *, 0x38) = (f32) M2C_FIELD(var_s1, f32 *, 0x28);
                    goto block_14;
                }
                if (temp_a0_2 != 2) {
                    var_a1 = temp_a2 << 0x10;
                    if (temp_a0_2 != 8) {
block_15:
                        Trace__FPCce(&D_003b6fc0, var_a1 >> 0x10, temp_a2);
                    } else {
                        temp_f21_2 = M2C_FIELD(var_s1, f32 *, 0);
                        temp_f22_2 = M2C_FIELD(var_s1, f32 *, 4);
                        temp_f20_2 = M2C_FIELD(var_s1, f32 *, 8);
                        memset(temp_s0, 0, 0x40);
                        M2C_FIELD(temp_s0, f32 *, 0) = temp_f21_2;
                        M2C_FIELD(temp_s0, f32 *, 0x14) = temp_f22_2;
                        M2C_FIELD(temp_s0, f32 *, 0x28) = temp_f20_2;
                        M2C_FIELD(temp_s0, f32 *, 0x3C) = 1.0f;
                        RotateX__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 0x10));
                        RotateY__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 0x14));
                        RotateZ__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 0x18));
                        M2C_FIELD(temp_s0, f32 *, 0x30) = (f32) M2C_FIELD(var_s1, f32 *, 0x20);
                        M2C_FIELD(temp_s0, f32 *, 0x34) = (f32) (M2C_FIELD(var_s1, f32 *, 0x24) * M2C_FIELD(M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), s32 *, 8) + ((u16) M2C_FIELD(var_s1, s16 *, 0xC) * 0x90)), void **, 0x80), f32 *, 0x34));
                        M2C_FIELD(temp_s0, f32 *, 0x38) = (f32) M2C_FIELD(var_s1, f32 *, 0x28);
block_14:
                        sceVu0CopyMatrix(temp_s2, __opRA3_A3_f__7CMatrix(temp_s0));
                        M2C_FIELD(temp_s2, f32 *, 0x40) = (f32) M2C_FIELD(var_s1, f32 *, 0);
                        M2C_FIELD(temp_s2, f32 *, 0x44) = (f32) M2C_FIELD(var_s1, f32 *, 4);
                        temp_f0 = M2C_FIELD(var_s1, f32 *, 8);
                        var_s1 += 0x30;
                        M2C_FIELD(temp_s2, f32 *, 0x48) = temp_f0;
                    }
                } else {
                    sceVu0CopyMatrix(sp, var_s1 + 0x10, temp_a2);
                    var_s1 += 0x50;
                    sceVu0CopyMatrix(temp_s0, __opRA3_A3_f__7CMatrix(sp));
                    goto block_12;
                }
            } else {
                temp_f20_3 = M2C_FIELD(temp_s2, f32 *, 0x40);
                temp_f22_3 = M2C_FIELD(temp_s2, f32 *, 0x44);
                temp_f21_3 = M2C_FIELD(temp_s2, f32 *, 0x48);
                memset(temp_s0, 0, 0x40);
                M2C_FIELD(temp_s0, f32 *, 0) = temp_f20_3;
                M2C_FIELD(temp_s0, f32 *, 0x14) = temp_f22_3;
                M2C_FIELD(temp_s0, f32 *, 0x28) = temp_f21_3;
                M2C_FIELD(temp_s0, f32 *, 0x3C) = 1.0f;
                RotateX__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 0));
                RotateY__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, 4));
                temp_f12 = M2C_FIELD(var_s1, f32 *, 8);
                var_s1 += 0x10;
                RotateZ__7CMatrixf(temp_s0, temp_f12);
                M2C_ERROR(/* unknown instruction: ldl $v0, 0x37($s2) */);
                M2C_ERROR(/* unknown instruction: ldr $v0, 0x30($s2) */);
                M2C_ERROR(/* unknown instruction: ldl $v1, 0x3f($s2) */);
                M2C_ERROR(/* unknown instruction: ldr $v1, 0x38($s2) */);
                M2C_ERROR(/* unknown instruction: sdl $v0, 0x37($s0) */);
                M2C_ERROR(/* unknown instruction: sdr $v0, 0x30($s0) */);
                M2C_ERROR(/* unknown instruction: sdl $v1, 0x3f($s0) */);
                M2C_ERROR(/* unknown instruction: sdr $v1, 0x38($s0) */);
block_12:
                sceVu0CopyMatrix(temp_s2, __opRA3_A3_f__7CMatrix(temp_s0));
            }
            var_s3 += 1;
        } while (var_s3 < (u32) M2C_FIELD(arg1, u32 *, 4));
    }
}
}
