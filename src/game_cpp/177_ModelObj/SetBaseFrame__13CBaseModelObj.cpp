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
s32 __opRA3_A3_f__7CMatrix(...);                 /* extern */
M2C_UNK memset(...);           /* extern */
M2C_UNK sceVu0CopyMatrix(...);                 /* extern */
M2C_UNK sceVu0MulMatrix(...);             /* extern */
extern s32 _10CModelData$ROOT_OBJ_ID;

void SetBaseFrame__13CBaseModelObj(void *arg0) {
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    s32 temp_s4;
    s32 var_s0;
    s32 var_s1;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s4;
    u16 temp_v1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s0;
    void *temp_s1;
    void *temp_v0;

    var_s3 = 0;
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), void **, 0), s32 *, 0x10) > 0) {
        var_s4 = 0;
        do {
            var_s3 += 1;
            temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), s32 *, 8) + var_s4;
            temp_s1 = M2C_FIELD(temp_s0, void **, 0x80);
            temp_a0 = temp_s0;
            var_s4 += 0x90;
            temp_f20 = M2C_FIELD(temp_s1, f32 *, 0x10);
            temp_f21 = M2C_FIELD(temp_s1, f32 *, 0x14);
            temp_f22 = M2C_FIELD(temp_s1, f32 *, 0x18);
            memset(temp_a0, 0, 0x40);
            M2C_FIELD(temp_s0, f32 *, 0) = temp_f20;
            M2C_FIELD(temp_s0, f32 *, 0x14) = temp_f21;
            M2C_FIELD(temp_s0, f32 *, 0x28) = temp_f22;
            M2C_FIELD(temp_s0, f32 *, 0x3C) = 1.0f;
            RotateX__7CMatrixf(temp_s0, M2C_FIELD(temp_s1, f32 *, 0x20));
            RotateY__7CMatrixf(temp_s0, M2C_FIELD(temp_s1, f32 *, 0x24));
            RotateZ__7CMatrixf(temp_s0, M2C_FIELD(temp_s1, f32 *, 0x28));
            M2C_FIELD(temp_s0, f32 *, 0x30) = (f32) M2C_FIELD(temp_s1, f32 *, 0x30);
            M2C_FIELD(temp_s0, f32 *, 0x34) = (f32) M2C_FIELD(temp_s1, f32 *, 0x34);
            M2C_FIELD(temp_s0, f32 *, 0x38) = (f32) M2C_FIELD(temp_s1, f32 *, 0x38);
        } while (var_s3 < M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), void **, 0), s32 *, 0x10));
    }
    temp_a0_2 = M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), void **, 0);
    if (M2C_FIELD(temp_a0_2, u8 *, 0xC) == 0) {
        var_s1 = 0;
        temp_s4 = M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x118) * 4)), s32 *, 0x108);
        if (M2C_FIELD(temp_a0_2, s32 *, 0x10) > 0) {
            var_s0 = temp_s4;
            var_s3_2 = 0;
            do {
                temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), s32 *, 8) + var_s3_2;
                temp_v1 = M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x80), u16 *, 4);
                if (temp_v1 != _10CModelData$ROOT_OBJ_ID) {
                    sceVu0MulMatrix(var_s0, (temp_v1 * 0xC0) + temp_s4, var_s0);
                } else {
                    sceVu0CopyMatrix(var_s0, __opRA3_A3_f__7CMatrix(temp_v0));
                }
                var_s1 += 1;
                var_s0 += 0xC0;
                var_s3_2 += 0x90;
            } while (var_s1 < M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void ***, 0x114), void **, 0), s32 *, 0x10));
        }
    }
}
}
