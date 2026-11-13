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
s32 memalign(); /* extern */
extern s32 g_nLoadRangeNum;
extern s32 g_pArena;
extern s32 g_pCurrentArena;
extern M2C_UNK g_sdfRange;

s32 CreateLoadingRange__Fv(s32 arg5, void *arg6, M2C_UNK *arg7) {
    M2C_UNK sp4;
    M2C_UNK sp8;
    M2C_UNK *var_a7;
    s32 *temp_v0;
    s32 *var_a0;
    s32 temp_a4;
    s32 temp_t5;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_a5;
    s32 var_t6;
    s32 var_t7;
    s32 var_v1;
    s8 *temp_a2;
    s8 *var_a6;

    var_a5 = arg5;
    var_a6 = arg6;
    var_a7 = arg7;
    var_t6 = 0;
    var_t7 = 0;
    M2C_ERROR(/* unknown instruction: ldl $v1, 0x7($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $v1, ($a2) */);
    M2C_ERROR(/* unknown instruction: ldl $a0, 0xf($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $a0, 0x8($a2) */);
    M2C_ERROR(/* unknown instruction: ldl $a1, 0x17($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $a1, 0x10($a2) */);
    M2C_ERROR(/* unknown instruction: sdl $v1, 0x7($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $v1, ($sp) */);
    M2C_ERROR(/* unknown instruction: sdl $a0, 0xf($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $a0, 0x8($sp) */);
    M2C_ERROR(/* unknown instruction: sdl $a1, 0x17($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $a1, 0x10($sp) */);
    M2C_ERROR(/* unknown instruction: ldl $v1, 0x1f($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $v1, 0x18($a2) */);
    M2C_ERROR(/* unknown instruction: ldl $a0, 0x27($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $a0, 0x20($a2) */);
    M2C_ERROR(/* unknown instruction: ldl $a1, 0x2f($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $a1, 0x28($a2) */);
    M2C_ERROR(/* unknown instruction: sdl $v1, 0x1f($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $v1, 0x18($sp) */);
    M2C_ERROR(/* unknown instruction: sdl $a0, 0x27($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $a0, 0x20($sp) */);
    M2C_ERROR(/* unknown instruction: sdl $a1, 0x2f($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $a1, 0x28($sp) */);
    M2C_ERROR(/* unknown instruction: ldl $v1, 0x37($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $v1, 0x30($a2) */);
    M2C_ERROR(/* unknown instruction: ldl $a0, 0x3f($a2) */);
    M2C_ERROR(/* unknown instruction: ldr $a0, 0x38($a2) */);
    M2C_ERROR(/* unknown instruction: sdl $v1, 0x37($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $v1, 0x30($sp) */);
    M2C_ERROR(/* unknown instruction: sdl $a0, 0x3f($sp) */);
    M2C_ERROR(/* unknown instruction: sdr $a0, 0x38($sp) */);
    g_nLoadRangeNum = 0;
    var_a2 = 1;
    var_v1 = 0;
    var_a1 = 0 * 0x10;
    do {
        temp_t5 = var_a1;
        var_a3 = 0;
        temp_a4 = g_nLoadRangeNum;
        if (*(&sp4 + var_a1) > 0) {
            var_a6 = &g_sdfRange + 4;
            var_a7 = &sp4;
            var_a0 = sp + var_a1;
            do {
                if (*(s32 *)((var_a3 * 4) + *var_a0) == 0) {
                    var_a2 += 1;
                    if (var_a2 == 0) {
                        g_nLoadRangeNum += 1;
                    }
                    var_t7 = 0;
                } else {
                    temp_a2 = *(&sp8 + var_a1) + (var_a3 * 8);
                    var_a5 = temp_a2 + 4;
                    if (var_t7 == 0) {
                        temp_v1 = temp_a4 * 8;
                        *(temp_v1 + &g_sdfRange) = M2C_FIELD(temp_a2, s32 *, 0);
                        *(temp_v1 + var_a6) = M2C_FIELD(temp_a2, s32 *, 4);
                    } else {
                        temp_v0 = (temp_a4 * 8) + var_a6;
                        *temp_v0 += M2C_FIELD(temp_a2, s32 *, 4);
                    }
                    var_a2 = 0;
                    var_t7 += 1;
                    var_t6 += M2C_FIELD(temp_a2, s32 *, 4) << 0xB;
                }
                var_a1 = temp_t5;
                var_a3 += 1;
                var_a0 = sp + var_a1;
            } while (var_a3 < *(var_a7 + var_a1));
        }
        var_v1 += 1;
        var_a1 = var_v1 * 0x10;
    } while (var_v1 < 4);
    g_nLoadRangeNum = temp_a4 + 1;
    temp_v0_2 = memalign(0x10, var_t6, var_a2, var_a3, temp_a4, var_a5, var_a6, var_a7);
    g_pArena = temp_v0_2;
    if (temp_v0_2 == 0) {
        return 0;
    }
    g_pCurrentArena = temp_v0_2;
    return 1;
}
