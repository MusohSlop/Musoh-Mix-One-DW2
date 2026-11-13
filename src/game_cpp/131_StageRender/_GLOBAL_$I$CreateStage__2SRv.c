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
M2C_UNK Unit__7CMatrix(); /* extern */
extern s8 g_fogColor[];
extern s8 g_planeData[];
extern s8 g_planeObj[];
static M2C_UNK _vt$11CPlaneData2;                   /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$10CPlaneObj2;                    /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CBaseObj;                       /* unable to generate initializer: unknown type; const */

void _GLOBAL_$I$CreateStage__2SRv(void) {
    void *temp_v1;

    M2C_FIELD(g_fogColor, s8 *, 1) = 0x80;
    M2C_FIELD(g_fogColor, s8 *, 0) = 0x80;
    M2C_FIELD(g_planeData, M2C_UNK **, 0xC) = &_vt$11CPlaneData2;
    M2C_FIELD(g_planeData, s32 *, 0) = 0;
    M2C_FIELD(g_planeObj, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
    M2C_FIELD(g_fogColor, s8 *, 2) = 0x80;
    Unit__7CMatrix(g_planeObj, &_vt$8CBaseObj, g_fogColor, g_planeData);
    M2C_FIELD(g_planeObj, M2C_UNK32 *, 0x40) = 0;
    temp_v1 = g_planeObj + 0x40;
    M2C_FIELD(temp_v1, f32 *, 0xC) = 1.0f;
    M2C_FIELD(g_planeObj, M2C_UNK32 *, 0x64) = (M2C_UNK32) M2C_FIELD(g_planeObj, M2C_UNK32 *, 0x40);
    M2C_FIELD(g_planeObj, f32 *, 0x50) = 1.0f;
    M2C_FIELD(g_planeObj, s8 *, 0x57) = 1;
    M2C_FIELD(g_planeObj, f32 *, 0x70) = 0.0016666667f;
    M2C_FIELD(temp_v1, s32 *, 4) = 0;
    M2C_FIELD(temp_v1, s32 *, 8) = 0;
    M2C_FIELD(g_planeObj, M2C_UNK **, 0x60) = g_planeData;
    M2C_FIELD(g_planeObj, M2C_UNK **, 0x5C) = &_vt$10CPlaneObj2;
    M2C_FIELD(g_planeObj, s16 *, 0x54) = 0;
    M2C_FIELD(g_planeObj, s8 *, 0x56) = 1;
    M2C_FIELD(g_planeObj, s8 *, 0x58) = 0;
    M2C_FIELD(g_planeObj, f32 *, 0x6C) = 0.0016666667f;
    M2C_FIELD(g_planeObj, M2C_UNK32 *, 0x68) = (M2C_UNK32) M2C_FIELD(g_planeObj, M2C_UNK32 *, 0x40);
}
