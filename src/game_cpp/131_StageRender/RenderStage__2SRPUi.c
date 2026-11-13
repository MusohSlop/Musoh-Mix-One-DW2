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
void *AddChunkNormalPacket__2CSPUiP12CFixModelObj(); /* extern */
void *DisableAlphaBlend__2PUPUi();    /* extern */
s32 EnableAlphaBlend__2PUPUi();                  /* extern */
void *SetupFogColor__2PUPUiUcUcUc(); /* extern */
extern s8 _10CBaseScene$m_stageArray[];
extern void *_13CSceneManager$m_pCamera;
extern s32 _13CSceneManager$m_pTexManager;
extern s32 g_bVisible;
extern s8 g_fogColor[];
extern s32 g_nStageID;
static M2C_UNK NoLightEngine;                       /* unable to generate initializer: unknown type; const */
static M2C_UNK FixEngine;                           /* unable to generate initializer: unknown type; const */

void *RenderStage__2SRPUi(void *arg0) {
    s32 var_s0;
    void **var_s1;
    void *temp_a3;
    void *temp_a4;
    void *temp_a4_10;
    void *temp_a4_11;
    void *temp_a4_12;
    void *temp_a4_13;
    void *temp_a4_14;
    void *temp_a4_15;
    void *temp_a4_16;
    void *temp_a4_17;
    void *temp_a4_18;
    void *temp_a4_19;
    void *temp_a4_20;
    void *temp_a4_21;
    void *temp_a4_22;
    void *temp_a4_2;
    void *temp_a4_3;
    void *temp_a4_4;
    void *temp_a4_5;
    void *temp_a4_6;
    void *temp_a4_7;
    void *temp_a4_8;
    void *temp_a4_9;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *var_a4;
    void *var_v0;
    void *var_v0_2;

    var_a4 = arg0;
    if ((g_nStageID != -1) && (g_bVisible != 0)) {
        if (M2C_FIELD(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 8), s32 *, 0x44) != 0) {
            M2C_FIELD(var_a4, s32 *, 0) = 0x50000000;
            M2C_FIELD(var_a4, M2C_UNK **, 4) = &NoLightEngine;
            temp_a4 = var_a4 + 8;
            M2C_FIELD(var_a4, s32 *, 8) = 0x10000000;
            temp_a4_2 = temp_a4 + 4;
            M2C_FIELD(temp_a4, s32 *, 4) = 0;
            var_a4 = DisableAlphaBlend__2PUPUi(temp_a4_2 + 4, temp_a4_2);
            var_s1 = _10CBaseScene$m_stageArray + 8;
            var_s0 = 3;
            do {
                temp_v1 = *var_s1;
                var_s0 -= 1;
                M2C_FIELD(var_a4, s32 *, 0) = 0x40000004;
                var_s1 += 4;
                M2C_FIELD(var_a4, void **, 4) = temp_v1;
                temp_a4_3 = var_a4 + 8;
                temp_a3 = M2C_FIELD(temp_v1, void **, 0x4C);
                M2C_FIELD(var_a4, s32 *, 8) = 0x11000000;
                temp_a4_4 = temp_a4_3 + 4;
                M2C_FIELD(temp_a4_3, s32 *, 4) = 0x6C04000F;
                temp_a4_5 = temp_a4_4 + 4;
                M2C_FIELD(temp_a4_4, s32 *, 4) = 0x10000000;
                M2C_FIELD(temp_a4_5, s32 *, 4) = 0;
                temp_a4_6 = temp_a4_5 + 8;
                M2C_FIELD(temp_a4_5, s32 *, 8) = 0x14000000;
                temp_a4_7 = temp_a4_6 + 4;
                M2C_FIELD(temp_a4_6, s32 *, 4) = 0;
                var_a4 = M2C_FIELD(temp_a3, void *(**)(void *, void *, s32, void *, void *), 0x14)(temp_v1 + M2C_FIELD(temp_a3, s16 *, 0x10), temp_a4_7 + 4, _13CSceneManager$m_pTexManager, temp_a3, temp_a4_7);
            } while (var_s0 >= 0);
        }
        temp_v0 = SetupFogColor__2PUPUiUcUcUc(var_a4, M2C_FIELD(g_fogColor, u8 *, 0), M2C_FIELD(g_fogColor, u8 *, 1), M2C_FIELD(g_fogColor, u8 *, 2), var_a4);
        M2C_FIELD(temp_v0, s32 *, 0) = 0x50000001;
        M2C_FIELD(temp_v0, M2C_UNK **, 4) = &FixEngine;
        temp_a4_8 = temp_v0 + 8;
        M2C_FIELD(temp_v0, s32 *, 8) = 0x10000000;
        temp_a4_9 = temp_a4_8 + 4;
        M2C_FIELD(temp_a4_8, s32 *, 4) = 0x6C010013;
        temp_a4_10 = temp_a4_9 + 4;
        M2C_FIELD(temp_a4_9, s32 *, 4) = 0;
        temp_a4_11 = temp_a4_10 + 4;
        M2C_FIELD(temp_a4_10, s32 *, 4) = 0;
        temp_a4_12 = temp_a4_11 + 4;
        M2C_FIELD(temp_a4_11, M2C_UNK32 *, 4) = (M2C_UNK32) M2C_FIELD(_13CSceneManager$m_pCamera, M2C_UNK32 *, 0x1BC);
        temp_a4_13 = temp_a4_12 + 4;
        M2C_FIELD(temp_a4_12, M2C_UNK32 *, 4) = (M2C_UNK32) M2C_FIELD(_13CSceneManager$m_pCamera, M2C_UNK32 *, 0x1CC);
        temp_s0 = M2C_FIELD(_10CBaseScene$m_stageArray, void **, 0);
        temp_a4_14 = temp_a4_13 + 4;
        M2C_FIELD(temp_a4_13, s32 *, 4) = 0x40000004;
        M2C_FIELD(temp_a4_14, void **, 4) = temp_s0;
        temp_a4_15 = temp_a4_14 + 8;
        M2C_FIELD(temp_a4_14, s32 *, 8) = 0;
        temp_a4_16 = temp_a4_15 + 4;
        M2C_FIELD(temp_a4_15, s32 *, 4) = 0x6C04000F;
        temp_a4_17 = temp_a4_16 + 4;
        M2C_FIELD(temp_a4_16, s32 *, 4) = 0x10000000;
        M2C_FIELD(temp_a4_17, s32 *, 4) = 0;
        temp_a4_18 = temp_a4_17 + 8;
        M2C_FIELD(temp_a4_17, s32 *, 8) = 0x14000000;
        M2C_FIELD(temp_a4_18, s32 *, 4) = 0;
        temp_v1_2 = M2C_FIELD(temp_s0, void **, 0x4C);
        temp_v1_3 = M2C_FIELD(temp_s0, void **, 0x4C);
        temp_v0_2 = M2C_FIELD(temp_v1_3, void *(**)(void *, s32, s32), 0x1C)(temp_s0 + M2C_FIELD(temp_v1_3, s16 *, 0x18), EnableAlphaBlend__2PUPUi(M2C_FIELD(temp_v1_2, s32 (**)(void *, void *, s32), 0x14)(temp_s0 + M2C_FIELD(temp_v1_2, s16 *, 0x10), DisableAlphaBlend__2PUPUi(temp_a4_18 + 4 + 4), _13CSceneManager$m_pTexManager)), _13CSceneManager$m_pTexManager);
        temp_s0_2 = M2C_FIELD(_10CBaseScene$m_stageArray, void **, 4);
        var_v0 = temp_v0_2;
        if (M2C_FIELD(temp_s0_2, s32 *, 0x44) != 0) {
            if (M2C_FIELD(temp_s0_2, s32 *, 0x48) == 0) {
                M2C_FIELD(temp_v0_2, s32 *, 0) = 0x40000004;
                M2C_FIELD(temp_v0_2, void **, 4) = temp_s0_2;
                temp_a4_19 = temp_v0_2 + 8;
                M2C_FIELD(temp_v0_2, s32 *, 8) = 0;
                temp_a4_20 = temp_a4_19 + 4;
                M2C_FIELD(temp_a4_19, s32 *, 4) = 0x6C04000F;
                temp_a4_21 = temp_a4_20 + 4;
                M2C_FIELD(temp_a4_20, s32 *, 4) = 0x10000000;
                M2C_FIELD(temp_a4_21, s32 *, 4) = 0;
                temp_a4_22 = temp_a4_21 + 8;
                M2C_FIELD(temp_a4_21, s32 *, 8) = 0x14000000;
                M2C_FIELD(temp_a4_22, s32 *, 4) = 0;
                temp_v1_4 = M2C_FIELD(temp_s0_2, void **, 0x4C);
                temp_v1_5 = M2C_FIELD(temp_s0_2, void **, 0x4C);
                var_v0_2 = M2C_FIELD(temp_v1_5, void *(**)(void *, s32, s32), 0x1C)(temp_s0_2 + M2C_FIELD(temp_v1_5, s16 *, 0x18), EnableAlphaBlend__2PUPUi(M2C_FIELD(temp_v1_4, s32 (**)(void *, void *, s32), 0x14)(temp_s0_2 + M2C_FIELD(temp_v1_4, s16 *, 0x10), DisableAlphaBlend__2PUPUi(temp_a4_22 + 4 + 4), _13CSceneManager$m_pTexManager)), _13CSceneManager$m_pTexManager);
            } else {
                var_v0_2 = AddChunkNormalPacket__2CSPUiP12CFixModelObj(temp_v0_2, temp_s0_2);
            }
            var_a4 = var_v0_2;
            goto block_12;
        }
    } else {
block_12:
        var_v0 = var_a4;
    }
    return var_v0;
}
