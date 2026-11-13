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
M2C_UNK CalcL2GMatrix__10CModelData(...);        /* extern */
s32 InitEnvelope__10CModelData(...);             /* extern */
M2C_UNK Trace__FPCce(...);  /* extern */
M2C_UNK Unit__7CMatrix(...);                     /* extern */
void *__builtin_vec_new(...);                       /* extern */
extern M2C_UNK D_003bca60;
static M2C_UNK D_003b6e80;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6ea0;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6eb8;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6ed0;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6ee8;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6f00;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6f30;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6f48;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6f60;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b6f78;                          /* unable to generate initializer: unknown type; const */

s32 Create__10CModelDatai(void *arg0, s32 arg1) {
    s32 sp0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v0_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v0;
    u32 var_a2;
    void **temp_a1_2;
    void **temp_v0_5;
    void **var_a1_2;
    void *temp_a3;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v0_4;
    void *var_a1;
    void *var_s0;
    void *var_s0_2;

    sp0 = arg1;
    temp_v0 = __builtin_vec_new(M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x10) * 0x90);
    var_s0 = temp_v0;
    temp_v0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x10);
    var_s2 = temp_v0_2 - 1;
    if (temp_v0_2 != 0) {
        do {
            var_s2 -= 1;
            Unit__7CMatrix(var_s0);
            Unit__7CMatrix(var_s0 + 0x40);
            M2C_FIELD(var_s0, s32 *, 0x80) = 0;
            M2C_FIELD(var_s0, s32 *, 0x84) = 0;
            M2C_FIELD(var_s0, s32 *, 0x88) = 0;
            M2C_FIELD(var_s0, s32 *, 0x8C) = 0;
            var_s0 += 0x90;
        } while (var_s2 != -1);
    }
    M2C_FIELD(arg0, void **, 8) = temp_v0;
    var_v0 = 0;
    if (temp_v0 != NULL) {
        temp_v0_3 = M2C_FIELD(arg0, void **, 0);
        var_s2_2 = 0;
        M2C_FIELD(arg0, s32 *, 0x20) = 0;
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
        var_s0_2 = temp_v0_3 + (M2C_FIELD(temp_v0_3, s32 *, 0x14) * 0x10);
        if (M2C_FIELD(temp_v0_3, s32 *, 0x10) > 0) {
            do {
                temp_a2 = M2C_FIELD(var_s0_2, s32 *, 0xC);
                var_a1 = var_s0_2 + 0x40;
                temp_a3 = M2C_FIELD(arg0, void **, 8) + (var_s2_2 * 0x90);
                M2C_FIELD(temp_a3, void **, 0x80) = var_s0_2;
                if ((temp_a2 * M2C_FIELD(var_s0_2, u16 *, 0xA)) != 0) {
                    var_a1 += temp_a2 << 5;
                    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 1);
                    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + M2C_FIELD(var_s0_2, s32 *, 0xC));
                }
                if (M2C_FIELD(var_s0_2, u16 *, 8) != 0) {
                    M2C_FIELD(temp_a3, void **, 0x84) = var_a1;
                    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 1);
                }
                Trace__FPCce(&D_003bca60, (s32) var_a1, temp_a2, temp_a3);
                temp_a1 = var_s2_2;
                var_s2_2 += 1;
                Trace__FPCce(&D_003b6e80, temp_a1);
                Trace__FPCce(&D_003b6ea0, (s32) M2C_FIELD(var_s0_2, u16 *, 4));
                Trace__FPCce(&D_003b6eb8, (s32) M2C_FIELD(var_s0_2, u16 *, 6));
                Trace__FPCce(&D_003b6ed0, (s32) M2C_FIELD(var_s0_2, u16 *, 8));
                Trace__FPCce(&D_003b6ee8, (s32) M2C_FIELD(var_s0_2, u16 *, 0xA));
                Trace__FPCce(&D_003b6f00, M2C_FIELD(var_s0_2, s32 *, 0xC));
                var_s0_2 += M2C_FIELD(var_s0_2, s32 *, 0) * 0x10;
            } while (var_s2_2 < M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x10));
        }
        CalcL2GMatrix__10CModelData(arg0);
        temp_v0_4 = M2C_FIELD(arg0, void **, 0);
        var_a2 = 0;
        temp_v0_5 = temp_v0_4 + (M2C_FIELD(temp_v0_4, s32 *, 0x2C) * 0x10);
        var_a1_2 = temp_v0_5;
        M2C_FIELD(arg0, void ***, 4) = temp_v0_5;
        if (M2C_FIELD(temp_v0_4, u32 *, 0x28) != 0) {
            do {
                var_a2 += 1;
                M2C_FIELD(var_a1_2, u16 *, 0xE) = (u16) (M2C_FIELD(var_a1_2, u16 *, 0xE) + sp0);
                M2C_FIELD(var_a1_2, s32 *, 0) = (s32) (M2C_FIELD(arg0, void **, 0) + (M2C_FIELD(var_a1_2, s32 *, 0) * 0x10));
                var_a1_2 += 0x10;
            } while (var_a2 < (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 *, 0x28));
        }
        temp_a1_2 = M2C_FIELD(arg0, void ***, 4);
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (((u32) M2C_FIELD(*temp_a1_2, u32 *, 8) >> 0x14) & 1);
        Trace__FPCce(&D_003bca60, (s32) temp_a1_2, (s32) var_a2);
        Trace__FPCce((M2C_UNK *)0x3B6F18);
        Trace__FPCce(&D_003b6f30, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x30));
        Trace__FPCce(&D_003b6f48, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x38));
        Trace__FPCce(&D_003b6f60, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x40));
        Trace__FPCce(&D_003b6f78, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x48));
        Trace__FPCce((M2C_UNK *)0x3B6F90, M2C_FIELD(arg0, s32 *, 0x18));
        var_v0 = InitEnvelope__10CModelData(arg0);
    }
    return var_v0;
}
}
