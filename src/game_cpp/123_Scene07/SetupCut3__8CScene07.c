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
M2C_UNK AttachHorse__9CHumanObjP9CHorseObj(); /* extern */
M2C_UNK ClearSmoke__9CEffect3D();                /* extern */
M2C_UNK InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(); /* extern */
M2C_UNK InitStage__2SRi7OP_TIME10OP_WEATHERfb(); /* extern */
M2C_UNK SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(); /* extern */
M2C_UNK SetFrameBuffEffectInfo__9CEffect2DUcUci(); /* extern */
M2C_UNK SetMotion__13CBaseModelObjP11CMotionData(); /* extern */
M2C_UNK SetSmokeAutoMove__9CEffect3DUc(); /* extern */
M2C_UNK SetSmokeColor__9CEffect3DUcUcUc(); /* extern */
M2C_UNK SetSmokeObj__9CEffect3DP13CBaseModelObjUc(); /* extern */
M2C_UNK SetSunDisp__9CEffect3Di();      /* extern */
s32 rand();                                         /* extern */
extern void *_10CBaseScene$m_horseArray;
extern s32 _10CBaseScene$m_pEffect2D;
extern s32 _10CBaseScene$m_pEffect3D;
extern void *_10CBaseScene$m_soldierArray;
extern s8 _13CSceneManager$m_motionArray[];
extern s32 _13CSceneManager$m_pCamera;
extern s32 _13CSceneManager$m_pLightManager;
extern void *_13CSceneManager$m_pSpriteManager;
extern s32 _23CEulerGlobalInteraction$s_bUseWorldWind;
extern s32 nMaxSoldier;

void SetupCut3__8CScene07(void *arg0) {
    s32 temp_a1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_v0;
    s32 var_v0_2;
    void **temp_v1_3;
    void **var_s0;
    void **var_s0_2;
    void **var_s2;
    void **var_s3;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a1_2;
    void *temp_s0;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;
    void *temp_v1_2;

    var_s1 = 5;
    var_s0 = arg0 + 8;
    ClearSmoke__9CEffect3D(_10CBaseScene$m_pEffect3D);
    SetSmokeAutoMove__9CEffect3DUc(_10CBaseScene$m_pEffect3D, 0);
    SetSmokeColor__9CEffect3DUcUcUc(_10CBaseScene$m_pEffect3D, 0x78, 0x6E, 0x50);
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x56) = 0;
    temp_v1 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_v1, s8 *, 0x58) = 0;
    M2C_FIELD(temp_v1, s32 *, 0x11C) = 0;
    M2C_FIELD(_10CBaseScene$m_horseArray, s8 *, 0x58) = 0;
    M2C_FIELD(_10CBaseScene$m_horseArray, s8 *, 0x56) = 0;
    M2C_FIELD(_10CBaseScene$m_horseArray, s32 *, 0x11C) = 0;
    do {
        var_s1 -= 1;
        M2C_FIELD(*var_s0, s8 *, 0x56) = 0;
        temp_v0 = *var_s0;
        M2C_FIELD(temp_v0, s8 *, 0x58) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x11C) = 0;
        temp_a0 = *var_s0;
        var_s0 += 4;
        AttachHorse__9CHumanObjP9CHorseObj(temp_a0, 0);
    } while (var_s1 >= 0);
    var_s1_2 = 0;
    if (nMaxSoldier > 0) {
        var_s0_2 = arg0 + 0x20;
        var_s2 = &_10CBaseScene$m_soldierArray;
        do {
            temp_v1_2 = *var_s2;
            var_s1_2 += 1;
            var_s2 += 4;
            *var_s0_2 = temp_v1_2;
            M2C_FIELD(temp_v1_2, s8 *, 0x56) = 0;
            temp_v0_2 = *var_s0_2;
            M2C_FIELD(temp_v0_2, s8 *, 0x58) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0x11C) = 0;
            temp_a0_2 = *var_s0_2;
            var_s0_2 += 4;
            AttachHorse__9CHumanObjP9CHorseObj(temp_a0_2, 0);
        } while (var_s1_2 < nMaxSoldier);
    }
    var_s3 = &_10CBaseScene$m_horseArray + 4;
    var_s1_3 = 1;
    do {
        temp_s2 = *var_s3;
        M2C_FIELD(temp_s2, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s2, s32 *, 0x11C) = 1;
        temp_s0 = temp_s2 + 0xE8;
        SetMotion__13CBaseModelObjP11CMotionData(temp_s2, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x208));
        M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) (rand() % (s32) (M2C_FIELD(temp_s0, s32 *, 8) + 1));
        var_v0 = 0x8F;
        if (var_s1_3 != 6) {
            var_v0 = var_s1_3 + 0x8F;
            if (var_s1_3 >= 3) {
                if (var_s1_3 < 6) {
                    var_v0 = var_s1_3 + 0x9C;
                } else {
                    temp_a1 = (s32) nMaxSoldier / 2;
                    var_v0 = var_s1_3 + 0x8B;
                    if (var_s1_3 >= (temp_a1 + 7)) {
                        if (var_s1_3 < (nMaxSoldier + 7)) {
                            var_v0 = var_s1_3 - (temp_a1 - 0x9B);
                        } else {
                            if (var_s1_3 & 1) {
                                var_v0_2 = ((s32) ((var_s1_3 - 7) - nMaxSoldier) / 2) + 0x92;
                            } else {
                                var_v0_2 = ((s32) ((var_s1_3 - 8) - nMaxSoldier) / 2) + 0xA2;
                            }
                            var_v0 = temp_a1 + var_v0_2;
                        }
                    }
                }
            }
        }
        temp_a1_2 = temp_s2 + 0x140;
        temp_v1_3 = *((var_v0 * 4) + _13CSceneManager$m_motionArray);
        M2C_FIELD(temp_s2, void ***, 0x140) = temp_v1_3;
        M2C_FIELD(temp_a1_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_a1_2, s32 *, 4) = 0;
        M2C_FIELD(temp_a1_2, s32 *, 8) = (s32) (M2C_FIELD(*temp_v1_3, s32 *, 0x1C) - 1);
        if (var_s1_3 < 7) {
            SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D, temp_s2, 1);
        }
        var_s1_3 += 1;
        var_s3 += 4;
    } while (var_s1_3 < 0x21);
    SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D, 3, 5, 1);
    InitStage__2SRi7OP_TIME10OP_WEATHERfb(0x39, 0, 0, 0, 0);
    M2C_FIELD(M2C_FIELD(_13CSceneManager$m_pSpriteManager, void **, 0x400C), s32 *, 0xF8) = 0;
    SetSunDisp__9CEffect3Di(_10CBaseScene$m_pEffect3D, 0);
    SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager, _13CSceneManager$m_pCamera, 0, 0, 7);
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0xC, 0x3940F0);
    _23CEulerGlobalInteraction$s_bUseWorldWind = 0;
}
