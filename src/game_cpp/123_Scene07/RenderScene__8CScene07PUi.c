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
s32 AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(); /* extern */
s32 AddNormalSpr__9CEffect2DPUiPUci(); /* extern */
s32 DisableAlphaBlend__2PUPUi();      /* extern */
s32 RenderBack__14CSpriteManagerPUiP15CTextureManager(); /* extern */
s32 RenderFloor__2SRPUi();                  /* extern */
M2C_UNK RenderFront__14CSpriteManagerPUiP15CTextureManager(); /* extern */
void *RenderObject__2SRPUi();                    /* extern */
s32 RenderSceneSetup__13CSceneManagerPUi();         /* extern */
s32 RenderShadow__10CBaseScenePUi();     /* extern */
s32 RenderStage__2SRPUi();                       /* extern */
s32 ResetFrameBuffGSReg__9CEffect2DPUi();   /* extern */
s32 SetFrameBuffGSReg__9CEffect2DPUi(); /* extern */
extern s8 D_003bc910[];
extern void *_10CBaseScene$m_horseArray;
extern void *_10CBaseScene$m_leaderArray;
extern s32 _10CBaseScene$m_pEffect2D;
extern void *_10CBaseScene$m_pEffect3D;
extern void *_10CBaseScene$m_pLocus;
extern void *_10CBaseScene$m_soldierArray;
extern void *_13CSceneManager$m_pLightManager;
extern s32 _13CSceneManager$m_pSpriteManager;
extern s32 _13CSceneManager$m_pTexManager;
static M2C_UNK ParallelEngine;                      /* unable to generate initializer: unknown type; const */

void RenderScene__8CScene07PUi(void *arg0) {
    f32 sp[4] __attribute__((aligned(16)));
    M2C_UNK *var_v0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s1;
    void **var_s0;
    void **var_s1_2;
    void **var_s1_3;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_a1_4;
    void *temp_a1_5;
    void *temp_a1_6;
    void *temp_a3;
    void *temp_a3_2;
    void *temp_a3_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;

    var_a1 = RenderBack__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager, RenderSceneSetup__13CSceneManagerPUi(), _13CSceneManager$m_pTexManager);
    if (M2C_FIELD(arg0, s32 *, 0x70) < 2) {
        var_a1 = RenderFloor__2SRPUi(var_a1, var_a1);
    }
    temp_a1 = RenderObject__2SRPUi(RenderShadow__10CBaseScenePUi(arg0, AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, RenderStage__2SRPUi(AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, var_a1, _13CSceneManager$m_pTexManager, 0)), _13CSceneManager$m_pTexManager, 1)));
    if (M2C_FIELD(_13CSceneManager$m_pLightManager, s32 *, 0xA0) != 0) {
        var_v0 = (M2C_UNK *)0x32CA00;
    } else {
        var_v0 = &ParallelEngine;
    }
    M2C_FIELD(temp_a1, s32 *, 0) = 0x50000000;
    M2C_FIELD(temp_a1, M2C_UNK **, 4) = var_v0;
    temp_a1_2 = temp_a1 + 8;
    M2C_FIELD(temp_a1, s32 *, 8) = 0;
    temp_a1_3 = temp_a1_2 + 4;
    M2C_FIELD(temp_a1_2, s32 *, 4) = 0;
    var_s1 = 0;
    temp_a1_4 = temp_a1_3 + 4;
    M2C_FIELD(temp_a1_3, s32 *, 4) = 0x10000000;
    M2C_FIELD(temp_a1_4, s32 *, 4) = 0;
    temp_a1_5 = temp_a1_4 + 8;
    M2C_FIELD(temp_a1_4, s32 *, 8) = 0x14000000;
    temp_a1_6 = temp_a1_5 + 4;
    M2C_FIELD(temp_a1_5, s32 *, 4) = 0;
    var_a1_2 = DisableAlphaBlend__2PUPUi(temp_a1_6 + 4, temp_a1_6);
    var_s0 = &_10CBaseScene$m_horseArray;
    if (M2C_FIELD(&_10CBaseScene$m_horseArray, s32 *, 0x4000) > 0) {
        do {
            temp_a3 = *var_s0;
            if (M2C_FIELD(temp_a3, u8 *, 0x56) != 0) {
                temp_v1 = M2C_FIELD(temp_a3, void **, 0x5C);
                var_a1_2 = M2C_FIELD(temp_v1, s32 (**)(void *, s32, s32, void *), 0x1C)(temp_a3 + M2C_FIELD(temp_v1, s16 *, 0x18), var_a1_2, _13CSceneManager$m_pTexManager, temp_a3);
            }
            var_s1 += 1;
            var_s0 += 4;
        } while (var_s1 < M2C_FIELD(&_10CBaseScene$m_horseArray, s32 *, 0x4000));
    }
    var_s0_2 = 0;
    if (M2C_FIELD(&_10CBaseScene$m_soldierArray, s32 *, 0x4000) > 0) {
        var_s1_2 = &_10CBaseScene$m_soldierArray;
        do {
            temp_a3_2 = *var_s1_2;
            if (M2C_FIELD(temp_a3_2, u8 *, 0x56) != 0) {
                temp_v1_2 = M2C_FIELD(temp_a3_2, void **, 0x5C);
                var_a1_2 = M2C_FIELD(temp_v1_2, s32 (**)(void *, s32, s32, void *), 0x1C)(temp_a3_2 + M2C_FIELD(temp_v1_2, s16 *, 0x18), var_a1_2, _13CSceneManager$m_pTexManager, temp_a3_2);
            }
            var_s0_2 += 1;
            var_s1_2 += 4;
        } while (var_s0_2 < M2C_FIELD(&_10CBaseScene$m_soldierArray, s32 *, 0x4000));
    }
    var_s0_3 = 0;
    if (M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000) > 0) {
        var_s1_3 = &_10CBaseScene$m_leaderArray;
        do {
            temp_a3_3 = *var_s1_3;
            if ((temp_a3_3 != NULL) && (M2C_FIELD(temp_a3_3, u8 *, 0x56) != 0)) {
                temp_v1_3 = M2C_FIELD(temp_a3_3, void **, 0x5C);
                var_a1_2 = M2C_FIELD(temp_v1_3, s32 (**)(void *, s32, s32, void *), 0x1C)(temp_a3_3 + M2C_FIELD(temp_v1_3, s16 *, 0x18), var_a1_2, _13CSceneManager$m_pTexManager, temp_a3_3);
            }
            var_s0_3 += 1;
            var_s1_3 += 4;
        } while (var_s0_3 < M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000));
    }
    temp_v1_4 = M2C_FIELD(_10CBaseScene$m_pEffect3D, void **, 0x5C);
    temp_v1_5 = M2C_FIELD(_10CBaseScene$m_pLocus, void **, 0x5C);
    var_a1_3 = M2C_FIELD(temp_v1_5, s32 (**)(void *, s32, s32, void *), 0x24)(_10CBaseScene$m_pLocus + M2C_FIELD(temp_v1_5, s16 *, 0x20), M2C_FIELD(temp_v1_4, s32 (**)(void *, s32, s32, void *), 0x24)(_10CBaseScene$m_pEffect3D + M2C_FIELD(temp_v1_4, s16 *, 0x20), AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, var_a1_2, _13CSceneManager$m_pTexManager, 2), _13CSceneManager$m_pTexManager, _10CBaseScene$m_pEffect3D), _13CSceneManager$m_pTexManager, _10CBaseScene$m_pLocus);
    if (M2C_FIELD(arg0, s32 *, 0x70) < 2) {
        var_a1_3 = ResetFrameBuffGSReg__9CEffect2DPUi(_10CBaseScene$m_pEffect2D, AddNormalSpr__9CEffect2DPUiPUci(_10CBaseScene$m_pEffect2D, SetFrameBuffGSReg__9CEffect2DPUi(_10CBaseScene$m_pEffect2D, var_a1_3, M2C_UNALIGNED32(M2C_FIELD(D_003bc910, M2C_UNK *, 0))), sp, 0));
    }
    RenderFront__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager, AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, var_a1_3, _13CSceneManager$m_pTexManager, 3), _13CSceneManager$m_pTexManager);
}
