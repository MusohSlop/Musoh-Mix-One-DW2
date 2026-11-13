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
s32 DisableAlphaBlend__2PUPUi();              /* extern */
s32 EnableAlphaBlend__2PUPUi();                  /* extern */
void *SetupFogColor__2PUPUiUcUcUc(); /* extern */
extern s8 _10CBaseScene$m_stageArray[];
extern void *_13CSceneManager$m_pCamera;
extern s32 _13CSceneManager$m_pTexManager;
extern s32 g_bVisible;
extern s8 g_fogColor[];
extern s32 g_nStageID;
static M2C_UNK FixEngine;                           /* unable to generate initializer: unknown type; const */

void *RenderObject__2SRPUi(void *arg0) {
    s32 var_s0;
    s32 var_s1;
    void **var_s2;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a2_5;
    void *temp_a2_6;
    void *temp_a2_7;
    void *temp_a2_8;
    void *temp_a2_9;
    void *temp_s0;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *var_a2;

    var_a2 = arg0;
    if ((g_nStageID != -1) && (g_bVisible != 0)) {
        switch (g_nStageID) {
        case 0x37:
            var_s0 = 0x27;
block_10:
            temp_v0 = SetupFogColor__2PUPUiUcUcUc(var_a2, M2C_FIELD(g_fogColor, u8 *, 0), M2C_FIELD(g_fogColor, u8 *, 1), M2C_FIELD(g_fogColor, u8 *, 2));
            M2C_FIELD(temp_v0, M2C_UNK **, 4) = &FixEngine;
            M2C_FIELD(temp_v0, s32 *, 0) = 0x50000001;
            temp_a2 = temp_v0 + 8;
            M2C_FIELD(temp_v0, s32 *, 8) = 0x6C010013;
            temp_a2_2 = temp_a2 + 4;
            M2C_FIELD(temp_a2, s32 *, 4) = 0;
            temp_a2_3 = temp_a2_2 + 4;
            M2C_FIELD(temp_a2_2, s32 *, 4) = 0;
            temp_a2_4 = temp_a2_3 + 4;
            M2C_FIELD(temp_a2_3, M2C_UNK32 *, 4) = (M2C_UNK32) M2C_FIELD(_13CSceneManager$m_pCamera, M2C_UNK32 *, 0x1BC);
            temp_a2_5 = temp_a2_4 + 4;
            M2C_FIELD(temp_a2_4, M2C_UNK32 *, 4) = (M2C_UNK32) M2C_FIELD(_13CSceneManager$m_pCamera, M2C_UNK32 *, 0x1CC);
            M2C_FIELD(temp_a2_5, s32 *, 4) = 0;
            var_a2 = temp_a2_5 + 4 + 4;
            if (var_s0 > 6) {
                var_s2 = (6 * 4) + _10CBaseScene$m_stageArray;
                var_s1 = var_s0 - 6;
                do {
                    temp_s0 = *var_s2;
                    var_s1 -= 1;
                    M2C_FIELD(var_a2, s32 *, 0) = 0x40000004;
                    var_s2 += 4;
                    M2C_FIELD(var_a2, void **, 4) = temp_s0;
                    temp_a2_6 = var_a2 + 8;
                    M2C_FIELD(var_a2, s32 *, 8) = 0x10000000;
                    temp_a2_7 = temp_a2_6 + 4;
                    M2C_FIELD(temp_a2_6, s32 *, 4) = 0x6C04000F;
                    temp_a2_8 = temp_a2_7 + 4;
                    M2C_FIELD(temp_a2_7, s32 *, 4) = 0x10000000;
                    M2C_FIELD(temp_a2_8, s32 *, 4) = 0;
                    temp_a2_9 = temp_a2_8 + 8;
                    M2C_FIELD(temp_a2_8, s32 *, 8) = 0x14000000;
                    M2C_FIELD(temp_a2_9, s32 *, 4) = 0;
                    temp_v1 = M2C_FIELD(temp_s0, void **, 0x4C);
                    temp_v1_2 = M2C_FIELD(temp_s0, void **, 0x4C);
                    var_a2 = M2C_FIELD(temp_v1_2, void *(**)(void *, s32, s32), 0x1C)(temp_s0 + M2C_FIELD(temp_v1_2, s16 *, 0x18), EnableAlphaBlend__2PUPUi(M2C_FIELD(temp_v1, s32 (**)(void *, s32, s32), 0x14)(temp_s0 + M2C_FIELD(temp_v1, s16 *, 0x10), DisableAlphaBlend__2PUPUi(temp_a2_9 + 4 + 4), _13CSceneManager$m_pTexManager)), _13CSceneManager$m_pTexManager);
                } while (var_s1 != 0);
            }
            break;
        case 0x38:
            var_s0 = 0xC;
            goto block_10;
        case 0x3A:
            var_s0 = 0x19;
            goto block_10;
        case 0x3C:
            var_s0 = 0x11;
            goto block_10;
        case 0x3B:
            var_s0 = 0x13;
            goto block_10;
        case 0x3D:
            var_s0 = 0x10;
            goto block_10;
        }
    }
    return var_a2;
}
