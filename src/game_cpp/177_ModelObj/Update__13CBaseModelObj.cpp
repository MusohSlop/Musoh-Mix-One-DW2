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
static s8 sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
extern "C" {
M2C_UNK SetPrevMatrix__13CBaseModelObj(...);           /* extern */
M2C_UNK __aml__7CMatrixRC7CMatrix(...); /* extern */
M2C_UNK sceVu0MulMatrix(...);       /* extern */
M2C_UNK sceVu0ScaleVector(...); /* extern */

void Update__13CBaseModelObj(void *arg0) {
    s32 temp_a0_3;
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s8 *temp_a0;
    s8 *temp_a0_2;
    s8 *temp_a1;
    s8 *temp_a2;
    s8 *temp_s3;
    s8 *temp_s5;
    s8 *temp_v0;
    s8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x11C) != 0) {
        M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) ^ 1);
        if (M2C_FIELD(arg0, s32 **, 0xE8) != NULL) {
            SetPrevMatrix__13CBaseModelObj();
            temp_a1 = M2C_FIELD(arg0, void **, 0x5C);
            M2C_FIELD(temp_a1, M2C_UNK (**)(void *, s32), 0x4C)(arg0 + M2C_FIELD(temp_a1, s16 *, 0x48), M2C_FIELD((*M2C_FIELD(arg0, s32 **, 0xE8) + (M2C_FIELD(arg0, s32 *, 0xF4) * 4)), s32 *, 0x20));
        } else {
            temp_v0 = M2C_FIELD(arg0, void **, 0x5C);
            M2C_FIELD(temp_v0, M2C_UNK (**)(void *), 0x44)(arg0 + M2C_FIELD(temp_v0, s16 *, 0x40));
        }
        temp_s5 = arg0 + ((M2C_FIELD(arg0, s32 *, 0x118) << 6) + 0x60);
        M2C_ERROR(/* unknown instruction: ldl $v0, 0x7($s0) */);
        M2C_ERROR(/* unknown instruction: ldr $v0, ($s0) */);
        M2C_ERROR(/* unknown instruction: ldl $v1, 0xf($s0) */);
        M2C_ERROR(/* unknown instruction: ldr $v1, 0x8($s0) */);
        M2C_ERROR(/* unknown instruction: ldl $a0, 0x17($s0) */);
        M2C_ERROR(/* unknown instruction: ldr $a0, 0x10($s0) */);
        M2C_ERROR(/* unknown instruction: ldl $a2, 0x1f($s0) */);
        M2C_ERROR(/* unknown instruction: ldr $a2, 0x18($s0) */);
        M2C_ERROR(/* unknown instruction: sdl $v0, 0x7($s5) */);
        M2C_ERROR(/* unknown instruction: sdr $v0, ($s5) */);
        M2C_ERROR(/* unknown instruction: sdl $v1, 0xf($s5) */);
        M2C_ERROR(/* unknown instruction: sdr $v1, 0x8($s5) */);
        M2C_ERROR(/* unknown instruction: sdl $a0, 0x17($s5) */);
        M2C_ERROR(/* unknown instruction: sdr $a0, 0x10($s5) */);
        M2C_ERROR(/* unknown instruction: sdl $a2, 0x1f($s5) */);
        M2C_ERROR(/* unknown instruction: ldl $v0, 0x27($s0) */);
        M2C_ERROR(/* unknown instruction: ldr $v0, 0x20($s0) */);
        M2C_ERROR(/* unknown instruction: ldl $v1, 0x2f($s0) */);
        M2C_ERROR(/* unknown instruction: ldr $v1, 0x28($s0) */);
        M2C_ERROR(/* unknown instruction: sdl $v0, 0x27($s5) */);
        M2C_ERROR(/* unknown instruction: sdr $v0, 0x20($s5) */);
        M2C_ERROR(/* unknown instruction: sdl $v1, 0x2f($s5) */);
        M2C_ERROR(/* unknown instruction: sdr $v1, 0x28($s5) */);
        sceVu0ScaleVector(temp_s5 + 0x30, arg0 + 0x40, M2C_ERROR(/* unknown instruction: sdr $a2, 0x18($s5) */), 1.0f / M2C_FIELD(arg0, f32 *, 0x50));
        temp_a2 = M2C_FIELD(arg0, void **, 0xE0);
        if (temp_a2 != NULL) {
            __aml__7CMatrixRC7CMatrix(temp_s5, M2C_FIELD((temp_a2 + (M2C_FIELD(temp_a2, s32 *, 0x118) * 4)), s32 *, 0x108) + (M2C_FIELD(arg0, s32 *, 0xE4) * 0xC0) + 0x80, temp_a2);
        }
        var_s2 = 0;
        if (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), void **, 0), s32 *, 0x10) > 0) {
            temp_s3 = arg0 + 0x108;
            var_s4 = 0;
            var_s1 = 0;
            do {
                temp_a0 = var_s1 + *(temp_s3 + (M2C_FIELD(arg0, s32 *, 0x118) * 4));
                sceVu0MulMatrix(temp_a0 + 0x80, temp_s5, temp_a0);
                temp_v1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), s32 *, 8) + var_s4;
                temp_a0_2 = M2C_FIELD(temp_v1, void **, 0x80);
                if (M2C_FIELD(temp_a0_2, u16 *, 6) != 0xFFFF) {
                    temp_a0_3 = *(temp_s3 + (M2C_FIELD(arg0, s32 *, 0x118) * 4));
                    sceVu0MulMatrix(var_s1 + temp_a0_3 + 0x40, (M2C_FIELD(temp_a0_2, u16 *, 6) * 0xC0) + temp_a0_3, temp_v1 + 0x40);
                }
                var_s2 += 1;
                var_s4 += 0x90;
                var_s1 += 0xC0;
            } while (var_s2 < M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), void **, 0), s32 *, 0x10));
        }
        temp_v0_2 = M2C_FIELD(arg0, s32 *, 0xF4) + 1;
        M2C_FIELD(arg0, s32 *, 0xF4) = temp_v0_2;
        if (M2C_FIELD(arg0, s32 *, 0xF0) < temp_v0_2) {
            M2C_FIELD(arg0, s32 *, 0xF4) = (s32) M2C_FIELD(arg0, s32 *, 0xEC);
        }
    }
}
}
