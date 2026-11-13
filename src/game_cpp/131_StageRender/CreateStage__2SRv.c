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
M2C_UNK RotateX__7CMatrixf(M2C_UNK *, f32);         /* extern */
M2C_UNK RotateX__8CBaseObjf(M2C_UNK *, f32);        /* extern */
M2C_UNK RotateY__7CMatrixf(M2C_UNK *, f32);         /* extern */
M2C_UNK SetRowColumn__11CPlaneData2iiff(M2C_UNK *, M2C_UNK, M2C_UNK, f32, f32); /* extern */
M2C_UNK Unit__7CMatrix();       /* extern */
M2C_UNK *__builtin_new();         /* extern */
extern s8 _10CBaseScene$m_stageArray[];
extern s8 _13CSceneManager$m_modelArray[];
extern void *_13CSceneManager$m_pTexManager;
extern f32 g_fPI;
extern s8 g_planeData[];
extern s8 g_planeObj[];
static M2C_UNK _vt$13CFixModelObj2;                 /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$12CFixModelObj;                  /* unable to generate initializer: unknown type; const */

void CreateStage__2SRv(void) {
    f32 sp[4] __attribute__((aligned(16)));
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_s0_3;
    M2C_UNK *temp_s0_4;
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    s32 *var_a0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_s1;
    s32 var_s2;
    void *temp_a0;

    var_s2 = 0;
    M2C_ERROR_(/* unknown instruction: ldl $v0, 0x7($a2) */);
    M2C_ERROR_(/* unknown instruction: ldr $v0, ($a2) */);
    M2C_ERROR_(/* unknown instruction: ldl $a0, 0xf($a2) */);
    M2C_ERROR_(/* unknown instruction: ldr $a0, 0x8($a2) */);
    M2C_ERROR_(/* unknown instruction: ldl $a1, 0x17($a2) */);
    M2C_ERROR_(/* unknown instruction: ldr $a1, 0x10($a2) */);
    M2C_ERROR_(/* unknown instruction: sdl $v0, 0x7($sp) */);
    M2C_ERROR_(/* unknown instruction: sdr $v0, ($sp) */);
    M2C_ERROR_(/* unknown instruction: sdl $a0, 0xf($sp) */);
    M2C_ERROR_(/* unknown instruction: sdr $a0, 0x8($sp) */);
    M2C_ERROR_(/* unknown instruction: sdl $a1, 0x17($sp) */);
    M2C_ERROR_(/* unknown instruction: sdr $a1, 0x10($sp) */);
    var_a0 = sp;
    var_a1 = 5;
    do {
        temp_v1 = *var_a0;
        var_a1 -= 1;
        var_a0 += 4;
        var_s2 = (var_s2 < temp_v1) ? temp_v1 : var_s2;
    } while (var_a1 >= 0);
    var_s1 = 0;
    if (var_s2 > 0) {
        do {
            if ((u32) (var_s1 - 2) < 4U) {
                temp_v0 = __builtin_new(0x60, (M2C_UNK *) var_a1);
                M2C_FIELD(temp_v0, M2C_UNK **, 0x4C) = &_vt$12CFixModelObj;
                Unit__7CMatrix(temp_v0);
                M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
                M2C_FIELD(temp_v0, s32 *, 0x44) = 1;
                M2C_FIELD(temp_v0, s32 *, 0x48) = 0;
                RotateX__7CMatrixf(temp_v0, g_fPI);
                var_a1 = (s32) temp_v0;
                M2C_FIELD(temp_v0, M2C_UNK **, 0x4C) = &_vt$13CFixModelObj2;
                M2C_FIELD(temp_v0, s32 *, 0x50) = 0;
            } else {
                temp_v0_2 = __builtin_new(0x50, (M2C_UNK *) var_a1);
                M2C_FIELD(temp_v0_2, M2C_UNK **, 0x4C) = &_vt$12CFixModelObj;
                Unit__7CMatrix(temp_v0_2);
                M2C_FIELD(temp_v0_2, s32 *, 0x40) = 0;
                M2C_FIELD(temp_v0_2, s32 *, 0x44) = 1;
                M2C_FIELD(temp_v0_2, s32 *, 0x48) = 0;
                RotateX__7CMatrixf(temp_v0_2, g_fPI);
                var_a1 = (s32) temp_v0_2;
            }
            var_s1 += 1;
            *(_10CBaseScene$m_stageArray + (M2C_FIELD(_10CBaseScene$m_stageArray, s32 *, 0x4000) * 4)) = var_a1;
            M2C_FIELD(_10CBaseScene$m_stageArray, s32 *, 0x4000) = (s32) (M2C_FIELD(_10CBaseScene$m_stageArray, s32 *, 0x4000) + 1);
        } while (var_s1 < var_s2);
    }
    temp_s0 = M2C_FIELD(_10CBaseScene$m_stageArray, M2C_UNK **, 8);
    M2C_FIELD(temp_s0, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xF8);
    Unit__7CMatrix(temp_s0, (M2C_UNK *) var_a1);
    temp_f20 = g_fPI;
    temp_f22 = temp_f20 / 6.0f;
    RotateY__7CMatrixf(temp_s0, temp_f22);
    RotateX__7CMatrixf(temp_s0, temp_f20);
    temp_s0_2 = M2C_FIELD(_10CBaseScene$m_stageArray, M2C_UNK **, 0xC);
    M2C_FIELD(temp_s0_2, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xF8);
    Unit__7CMatrix(temp_s0_2);
    RotateY__7CMatrixf(temp_s0_2, temp_f20);
    RotateY__7CMatrixf(temp_s0_2, temp_f22);
    RotateX__7CMatrixf(temp_s0_2, temp_f20);
    temp_s0_3 = M2C_FIELD(_10CBaseScene$m_stageArray, M2C_UNK **, 0x10);
    M2C_FIELD(temp_s0_3, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xF8);
    Unit__7CMatrix(temp_s0_3);
    RotateY__7CMatrixf(temp_s0_3, temp_f20 * 0.5f);
    RotateY__7CMatrixf(temp_s0_3, temp_f22);
    RotateX__7CMatrixf(temp_s0_3, temp_f20);
    temp_s0_4 = M2C_FIELD(_10CBaseScene$m_stageArray, M2C_UNK **, 0x14);
    M2C_FIELD(temp_s0_4, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xF8);
    Unit__7CMatrix(temp_s0_4);
    temp_f21 = -temp_f20 * 0.5f;
    RotateY__7CMatrixf(temp_s0_4, temp_f21);
    RotateY__7CMatrixf(temp_s0_4, temp_f22);
    RotateX__7CMatrixf(temp_s0_4, temp_f20);
    SetRowColumn__11CPlaneData2iiff(g_planeData, 0x20, 0x20, 6000.0f, 6000.0f);
    Unit__7CMatrix(g_planeObj);
    RotateX__8CBaseObjf(g_planeObj, temp_f21);
    temp_a0 = g_planeObj + 0x40;
    M2C_FIELD(temp_a0, f32 *, 8) = -600.0f;
    M2C_FIELD(g_planeObj, f32 *, 0x40) = -1600.0f;
    M2C_FIELD(temp_a0, f32 *, 4) = 15.0f;
    M2C_FIELD(g_planeObj, s16 *, 0x54) = (s16) (M2C_FIELD(_13CSceneManager$m_pTexManager, s32 *, 0x8030) + 8);
    M2C_FIELD(g_planeObj, f32 *, 0x70) = 0.05f;
    M2C_FIELD(g_planeObj, s32 *, 0x6C) = 0;
}
