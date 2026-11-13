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
void *AddChunk__15CTextureManagerPUiii(); /* extern */
M2C_UNK AddChunk__7CCameraPUi();         /* extern */
M2C_UNK GetClipScreenMatrix__FR7CMatrixfffff(); /* extern */
void *RenderTriangleScissor__2CSPUiPQ210CModelData9SPrimData(); /* extern */
M2C_UNK Unit__7CMatrix();                     /* extern */
M2C_UNK __aml__7CVectorRC7CMatrix(); /* extern */
s32 __opRA3_A3_f__7CMatrix();                 /* extern */
M2C_UNK sceVu0CopyMatrix();           /* extern */
M2C_UNK sceVu0InversMatrix(); /* extern */
M2C_UNK sceVu0MulMatrix(); /* extern */
extern s32 _13CSceneManager$m_pCamera;
extern s32 _13CSceneManager$m_pLightManager;
extern s32 _13CSceneManager$m_pTexManager;
extern M2C_UNK _2CS$g_matL2C;
extern M2C_UNK _2CS$g_matL2W;
extern M2C_UNK _2CS$g_matW2L;
extern M2C_UNK _2CS$g_microMatrix;
extern M2C_UNK _2CS$g_vecAmbient;
extern M2C_UNK _2CS$g_vecLightColor;
extern M2C_UNK _2CS$g_vecLightDir;
extern void *g_pDisplayInfo;

void AddChunkFixObj__2CSPUiP12CFixModelObjPQ210CModelData9SPrimDatai(void *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 sp40;
    s32 sp44;
    M2C_UNK *temp_s7;
    M2C_UNK *var_s0;
    M2C_UNK *var_v1;
    f32 temp_f0;
    f32 temp_f1;
    s32 temp_s5;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a2;
    s32 var_s0_2;
    s32 var_s1;
    u16 temp_v0_3;
    u16 var_s6;
    s8 *temp_a0;
    s8 *temp_a2;
    s8 *temp_a3;
    s8 *temp_s2;
    s8 *temp_s2_2;
    s8 *temp_s2_3;
    s8 *temp_s2_4;
    s8 *temp_s8;
    s8 *temp_v0;
    s8 *temp_v1;
    s8 *temp_v1_2;
    s8 *var_s2;
    s8 *var_s3;
    s8 *var_v0;
    s8 *var_v0_2;

    var_s3 = arg2;
    temp_s5 = _13CSceneManager$m_pCamera;
    var_s6 = -1U;
    sp40 = arg3;
    sp44 = _13CSceneManager$m_pTexManager;
    Unit__7CMatrix(sp);
    temp_s7 = (M2C_FIELD(&_2CS$g_microMatrix, s32 *, 0x100) << 7) + &_2CS$g_microMatrix;
    sceVu0MulMatrix(temp_s7, temp_s5 + 0x120, temp_s5 + 0x20);
    GetClipScreenMatrix__FR7CMatrixfffff((M2C_FIELD(&_2CS$g_microMatrix, s32 *, 0x100) << 7) + (&_2CS$g_microMatrix + 0x40), (f32) M2C_FIELD(g_pDisplayInfo, s32 *, 0), (f32) M2C_FIELD(g_pDisplayInfo, s32 *, 4), (f32) M2C_FIELD(g_pDisplayInfo, s32 *, 8), (f32) M2C_FIELD(g_pDisplayInfo, s32 *, 0xC), M2C_FIELD(g_pDisplayInfo, f32 *, 0x14));
    var_a0 = 2;
    var_v0 = _13CSceneManager$m_pLightManager + 0x68;
    var_v1 = &_2CS$g_vecLightColor;
    do {
        var_a0 -= 1;
        M2C_FIELD(var_v1, f32 *, 0) = (f32) M2C_FIELD(var_v0, f32 *, -8);
        M2C_FIELD(var_v1, f32 *, 4) = (f32) M2C_FIELD(var_v0, f32 *, -4);
        temp_f0 = M2C_FIELD(var_v0, f32 *, 0);
        var_v0 += 0x10;
        M2C_FIELD(var_v1, f32 *, 8) = temp_f0;
        var_v1 += 0x10;
    } while (var_a0 >= 0);
    temp_v0 = _13CSceneManager$m_pLightManager + 0x60;
    var_s1 = 0;
    temp_s8 = arg0 + 8;
    M2C_FIELD(&_2CS$g_vecAmbient, f32 *, 0) = (f32) M2C_FIELD(temp_v0, f32 *, 0x30);
    M2C_FIELD(&_2CS$g_vecAmbient, f32 *, 4) = (f32) M2C_FIELD(temp_v0, f32 *, 0x34);
    M2C_FIELD(&_2CS$g_vecAmbient, f32 *, 8) = (f32) M2C_FIELD(temp_v0, f32 *, 0x38);
    sceVu0InversMatrix(sp, arg1, &_2CS$g_vecAmbient);
    var_s0 = &_2CS$g_vecLightDir;
    do {
        temp_v0_2 = var_s1 * 4;
        temp_a3 = _13CSceneManager$m_pLightManager + temp_v0_2;
        temp_f1 = *(f32 *)(temp_v0_2 + _13CSceneManager$m_pLightManager);
        temp_a2 = temp_a3;
        var_s1 += 1;
        M2C_FIELD(var_s0, f32 *, 0) = (f32) -temp_f1;
        M2C_FIELD(var_s0, f32 *, 4) = (f32) -M2C_FIELD(temp_a3, f32 *, 0x10);
        M2C_FIELD(var_s0, f32 *, 8) = (f32) -M2C_FIELD(temp_a2, f32 *, 0x20);
        __aml__7CVectorRC7CMatrix(var_s0, sp, temp_a2, temp_a3);
        var_s0 += 0x10;
    } while (var_s1 < 3);
    sceVu0MulMatrix(&_2CS$g_matL2C, temp_s7, arg1);
    sceVu0CopyMatrix(&_2CS$g_matL2W, __opRA3_A3_f__7CMatrix(arg1));
    sceVu0CopyMatrix(&_2CS$g_matW2L, __opRA3_A3_f__7CMatrix(sp));
    M2C_FIELD(arg0, void **, 4) = arg1;
    M2C_FIELD(arg0, s32 *, 0) = 0x40000004;
    M2C_FIELD(arg0, s32 *, 8) = 0x11000000;
    temp_s2 = temp_s8 + 4;
    M2C_FIELD(temp_s8, s32 *, 4) = 0x6C04000F;
    temp_s2_2 = temp_s2 + 4;
    M2C_FIELD(temp_s2, s32 *, 4) = 0x10000008;
    M2C_FIELD(temp_s2_2, s32 *, 0xC) = 0x6C080000;
    M2C_FIELD(temp_s2_2, s32 *, 4) = 0;
    var_a2 = temp_s2_2 + 0x10;
    M2C_FIELD(temp_s2_2, s32 *, 8) = 0;
    var_v0_2 = (M2C_FIELD(&_2CS$g_microMatrix, s32 *, 0x100) << 7) + &_2CS$g_microMatrix;
    temp_a0 = temp_s2_2 + 0x90;
    if (((s32) var_v0_2 | var_a2) & 7) {
        temp_v1 = var_v0_2 + 0x80;
        do {
            M2C_ERROR(/* unknown instruction: ldl $a3, 0x7($v0) */);
            M2C_ERROR(/* unknown instruction: ldr $a3, ($v0) */);
            M2C_ERROR(/* unknown instruction: ldl $a4, 0xf($v0) */);
            M2C_ERROR(/* unknown instruction: ldr $a4, 0x8($v0) */);
            M2C_ERROR(/* unknown instruction: ldl $a5, 0x17($v0) */);
            M2C_ERROR(/* unknown instruction: ldr $a5, 0x10($v0) */);
            M2C_ERROR(/* unknown instruction: ldl $a1, 0x1f($v0) */);
            M2C_ERROR(/* unknown instruction: ldr $a1, 0x18($v0) */);
            M2C_ERROR(/* unknown instruction: sdl $a3, 0x7($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $a3, ($a2) */);
            M2C_ERROR(/* unknown instruction: sdl $a4, 0xf($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $a4, 0x8($a2) */);
            M2C_ERROR(/* unknown instruction: sdl $a5, 0x17($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $a5, 0x10($a2) */);
            M2C_ERROR(/* unknown instruction: sdl $a1, 0x1f($a2) */);
            M2C_ERROR(/* unknown instruction: sdr $a1, 0x18($a2) */);
            var_v0_2 += 0x20;
        } while (var_v0_2 != temp_v1);
    } else {
        temp_v1_2 = var_v0_2 + 0x80;
        do {
            M2C_FIELD(var_a2, s64 *, 0) = (s64) M2C_FIELD(var_v0_2, s64 *, 0);
            M2C_FIELD(var_a2, s64 *, 8) = (s64) M2C_FIELD(var_v0_2, s64 *, 8);
            M2C_FIELD(var_a2, s64 *, 0x10) = (s64) M2C_FIELD(var_v0_2, s64 *, 0x10);
            M2C_FIELD(var_a2, s64 *, 0x18) = (s64) M2C_FIELD(var_v0_2, s64 *, 0x18);
            var_v0_2 += 0x20;
            var_a2 += 0x20;
        } while (var_v0_2 != temp_v1_2);
    }
    M2C_FIELD(&_2CS$g_microMatrix, s32 *, 0x100) = (s32) (M2C_FIELD(&_2CS$g_microMatrix, s32 *, 0x100) == 0);
    M2C_FIELD(temp_s2_2, s32 *, 0x90) = 0x10000000;
    M2C_FIELD(temp_a0, s32 *, 4) = 0;
    temp_s2_3 = temp_a0 + 8;
    M2C_FIELD(temp_a0, s32 *, 8) = 0x14000000;
    M2C_FIELD(temp_s2_3, s32 *, 4) = 0;
    var_s2 = temp_s2_3 + 4 + 4;
    if (sp40 > 0) {
        var_s0_2 = sp40;
        do {
            temp_v0_3 = M2C_FIELD(var_s3, u16 *, 0xE);
            if (temp_v0_3 != var_s6) {
                var_s6 = temp_v0_3;
                var_s2 = AddChunk__15CTextureManagerPUiii(sp44, var_s2, var_s6, 0);
            }
            var_s0_2 -= 1;
            var_s2 = RenderTriangleScissor__2CSPUiPQ210CModelData9SPrimData(var_s2, var_s3);
            var_s3 += 0x10;
        } while (var_s0_2 != 0);
    }
    M2C_FIELD(var_s2, s32 *, 4) = 0;
    M2C_FIELD(var_s2, s32 *, 0) = 0x10000008;
    temp_s2_4 = var_s2 + 8;
    M2C_FIELD(var_s2, s32 *, 8) = 0;
    M2C_FIELD(temp_s2_4, s32 *, 4) = 0x6C080000;
    AddChunk__7CCameraPUi(temp_s5, temp_s2_4 + 4 + 4);
}
