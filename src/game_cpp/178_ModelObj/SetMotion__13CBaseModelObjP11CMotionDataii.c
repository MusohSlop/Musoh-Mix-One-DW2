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
M2C_UNK RotateX__7CMatrixf(void *, f32);            /* extern */
M2C_UNK RotateY__7CMatrixf(void *, f32);            /* extern */
M2C_UNK RotateZ__7CMatrixf(void *, f32);            /* extern */
M2C_UNK Translate__7CMatrixRC7CVector(void *, void *, f32, f32, f32, s32); /* extern */
M2C_UNK memset();           /* extern */

void SetMotion__13CBaseModelObjP11CMotionDataii(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 sp[4] __attribute__((aligned(16)));
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    void *temp_s0;
    void *temp_s1;
    void *temp_v0;
    void *temp_v1;

    temp_v1 = arg0 + 0xE8;
    M2C_FIELD(temp_v1, s32 *, 0xC) = arg2;
    M2C_FIELD(temp_v1, s32 *, 8) = arg3;
    M2C_FIELD(temp_v1, s32 *, 4) = arg2;
    M2C_FIELD(arg0, s32 *, 0xE8) = arg1;
    var_s4 = 0;
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), void **, 0), s32 *, 0x10) > 0) {
        var_s5 = 0;
        var_s3 = 0;
        do {
            var_s4 += 1;
            temp_s0 = M2C_FIELD(arg0, s32 *, 0x110) + var_s3;
            temp_s1 = M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), s32 *, 8) + var_s5), void **, 0x80);
            var_s5 += 0x90;
            temp_f20 = M2C_FIELD(temp_s1, f32 *, 0x10);
            temp_f21 = M2C_FIELD(temp_s1, f32 *, 0x14);
            temp_f22 = M2C_FIELD(temp_s1, f32 *, 0x18);
            memset(temp_s0, 0, 0x40);
            M2C_FIELD(temp_s0, f32 *, 0) = temp_f20;
            M2C_FIELD(temp_s0, f32 *, 0x14) = temp_f21;
            M2C_FIELD(temp_s0, f32 *, 0x28) = temp_f22;
            M2C_FIELD(temp_s0, f32 *, 0x3C) = 1.0f;
            RotateX__7CMatrixf(temp_s0, M2C_FIELD(temp_s1, f32 *, 0x20));
            RotateY__7CMatrixf(temp_s0, M2C_FIELD(temp_s1, f32 *, 0x24));
            RotateZ__7CMatrixf(temp_s0, M2C_FIELD(temp_s1, f32 *, 0x28));
            Translate__7CMatrixRC7CVector(temp_s0, sp, M2C_FIELD(temp_s1, f32 *, 0x30), M2C_FIELD(temp_s1, f32 *, 0x34), M2C_FIELD(temp_s1, f32 *, 0x38), 0);
            temp_v0 = M2C_FIELD(arg0, s32 *, 0x110) + var_s3;
            M2C_FIELD(temp_v0, f32 *, 0x40) = (f32) M2C_FIELD(temp_s1, f32 *, 0x10);
            M2C_FIELD(temp_v0, f32 *, 0x44) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
            M2C_FIELD(temp_v0, f32 *, 0x48) = (f32) M2C_FIELD(temp_s1, f32 *, 0x18);
            var_s3 += 0x50;
        } while (var_s4 < M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x114), void **, 0), s32 *, 0x10));
    }
}
