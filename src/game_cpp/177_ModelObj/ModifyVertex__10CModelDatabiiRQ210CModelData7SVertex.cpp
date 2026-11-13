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
s32 ModifyVertex__10CModelDatabiiRQ210CModelData7SVertex(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 temp_a5;
    s32 var_v0;
    s32 var_v1_2;
    u16 temp_a7;
    void *temp_t4;
    void *temp_v0;
    void *var_a2;
    void *var_a2_2;
    void *var_a6;
    void *var_t5;
    void *var_v1;

    var_t5 = NULL;
    temp_t4 = M2C_FIELD(arg0, s32 *, 4) + (arg2 * 0x10);
    temp_v0 = M2C_FIELD(temp_t4, void **, 0);
    temp_a7 = M2C_FIELD(temp_t4, u16 *, 8);
    temp_a5 = M2C_FIELD(temp_v0, s32 *, 4) & 0x7FFF;
    var_a2 = temp_v0 + 0x18 + ((temp_a5 * 8) + 4);
    if (!((temp_a7 >> 4) & 1)) {
        var_t5 = var_a2 + (arg3 * 4);
        var_a2 += (temp_a5 * 4) + 4;
    }
    var_a6 = NULL;
    var_v0 = (temp_a7 >> 3) & 1;
    var_v1 = NULL;
    if (var_v0 == 0) {
        if ((temp_a7 >> 1) & 1) {
            var_v1_2 = arg3 * 0xC;
            var_a6 = var_a2 + (arg3 * 0x10);
            var_v0 = temp_a5 * 0x10;
            var_a2_2 = var_a2 + var_v0 + 4;
        } else {
            var_v0 = 0xC;
            var_v1_2 = arg3 * 0xC;
            var_a6 = var_a2 + var_v1_2;
            var_a2_2 = (temp_a5 * 0xC) + var_a2;
        }
        var_v1 = var_a2_2 + var_v1_2;
    }
    if (arg1 != 0) {
        M2C_ERROR(/* unknown instruction: ldl $v0, 0x7($a1) */);
        M2C_ERROR(/* unknown instruction: ldr $v0, ($a1) */);
        M2C_ERROR(/* unknown instruction: sdl $v0, 0x27($a4) */);
        var_v0 = M2C_ERROR(/* unknown instruction: sdr $v0, 0x20($a4) */);
        if (var_t5 != NULL) {
            var_v0 = M2C_UNALIGNED32(M2C_FIELD(var_t5, M2C_UNK *, 0));
            M2C_FIELD(arg4, M2C_UNK *, 0x28) = var_v0;
        }
        if (var_a6 != NULL) {
            var_v0 = ((u16) M2C_FIELD(temp_t4, u16 *, 8) >> 1) & 1;
            if (var_v0 != 0) {
                M2C_ERROR(/* unknown instruction: ldl $a3, 0x7($a6) */);
                M2C_ERROR(/* unknown instruction: ldr $a3, ($a6) */);
                M2C_ERROR(/* unknown instruction: ldl $v0, 0xf($a6) */);
                M2C_ERROR(/* unknown instruction: ldr $v0, 0x8($a6) */);
                M2C_ERROR(/* unknown instruction: sdl $a3, 0x7($a4) */);
                M2C_ERROR(/* unknown instruction: sdr $a3, ($a4) */);
                M2C_ERROR(/* unknown instruction: sdl $v0, 0xf($a4) */);
                var_v0 = M2C_ERROR(/* unknown instruction: sdr $v0, 0x8($a4) */);
            } else {
                M2C_ERROR(/* unknown instruction: ldl $a2, 0x7($a6) */);
                M2C_ERROR(/* unknown instruction: ldr $a2, ($a6) */);
                M2C_ERROR(/* unknown instruction: sdl $a2, 0x7($a4) */);
                M2C_ERROR(/* unknown instruction: sdr $a2, ($a4) */);
                M2C_FIELD(arg4, s32 *, 8) = (s32) M2C_FIELD(var_a6, s32 *, 8);
            }
        }
        if (var_v1 != NULL) {
            M2C_ERROR(/* unknown instruction: ldl $a1, 0x7($v1) */);
            M2C_ERROR(/* unknown instruction: ldr $a1, ($v1) */);
            M2C_ERROR(/* unknown instruction: sdl $a1, 0x17($a4) */);
            M2C_ERROR(/* unknown instruction: sdr $a1, 0x10($a4) */);
            M2C_FIELD(arg4, s32 *, 0x18) = (s32) M2C_FIELD(var_v1, s32 *, 8);
            return var_v0;
        }
        /* Duplicate return node #24. Try simplifying control flow for better match */
        return var_v0;
    }
    M2C_ERROR(/* unknown instruction: ldl $a0, 0x27($a4) */);
    M2C_ERROR(/* unknown instruction: ldr $a0, 0x20($a4) */);
    M2C_ERROR(/* unknown instruction: sdl $a0, 0x7($a1) */);
    M2C_ERROR(/* unknown instruction: sdr $a0, ($a1) */);
    if (var_t5 != NULL) {
        M2C_FIELD(var_t5, M2C_UNK *, 0) = M2C_UNALIGNED32(M2C_FIELD(arg4, M2C_UNK *, 0x28));
    }
    if (var_a6 != NULL) {
        if (((u16) M2C_FIELD(temp_t4, u16 *, 8) >> 1) & 1) {
            M2C_ERROR(/* unknown instruction: ldl $v0, 0x7($a4) */);
            M2C_ERROR(/* unknown instruction: ldr $v0, ($a4) */);
            M2C_ERROR(/* unknown instruction: ldl $a0, 0xf($a4) */);
            M2C_ERROR(/* unknown instruction: ldr $a0, 0x8($a4) */);
            M2C_ERROR(/* unknown instruction: sdl $v0, 0x7($a6) */);
            var_v0 = M2C_ERROR(/* unknown instruction: sdr $v0, ($a6) */);
            M2C_ERROR(/* unknown instruction: sdl $a0, 0xf($a6) */);
            M2C_ERROR(/* unknown instruction: sdr $a0, 0x8($a6) */);
        } else {
            M2C_ERROR(/* unknown instruction: ldl $a3, 0x7($a4) */);
            M2C_ERROR(/* unknown instruction: ldr $a3, ($a4) */);
            var_v0 = M2C_FIELD(arg4, s32 *, 8);
            M2C_ERROR(/* unknown instruction: sdl $a3, 0x7($a6) */);
            M2C_ERROR(/* unknown instruction: sdr $a3, ($a6) */);
            M2C_FIELD(var_a6, s32 *, 8) = var_v0;
        }
    }
    if (var_v1 != NULL) {
        M2C_ERROR(/* unknown instruction: ldl $a2, 0x17($a4) */);
        M2C_ERROR(/* unknown instruction: ldr $a2, 0x10($a4) */);
        M2C_ERROR(/* unknown instruction: sdl $a2, 0x7($v1) */);
        M2C_ERROR(/* unknown instruction: sdr $a2, ($v1) */);
        M2C_FIELD(var_v1, s32 *, 8) = (s32) M2C_FIELD(arg4, s32 *, 0x18);
    }
    return var_v0;
}
}
