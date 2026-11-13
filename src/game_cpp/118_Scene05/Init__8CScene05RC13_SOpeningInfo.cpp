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
M2C_UNK CreateSun__9CEffect3DPf(...); /* extern */
s32 GetOppositeWeapon__Fi(...);                     /* extern */
s32 GetWeaponID__Fii(...);         /* extern */
s32 GetWeaponType__Fii(...);               /* extern */
M2C_UNK InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(...); /* extern */
M2C_UNK InitStage__2SRi7OP_TIME10OP_WEATHERfb(...); /* extern */
M2C_UNK SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(...); /* extern */
M2C_UNK SetFrameBuffEffectInfo__9CEffect2DUcUci(...); /* extern */
M2C_UNK SetMotion__13CBaseModelObjP11CMotionData(...); /* extern */
M2C_UNK SetSmokeColor__9CEffect3DUcUcUc(...); /* extern */
M2C_UNK SetSmokeObj__9CEffect3DP13CBaseModelObjUc(...); /* extern */
M2C_UNK Trace__FPCce(...);                      /* extern */
extern M2C_UNK _10CBaseScene$m_clothArray;
extern M2C_UNK _10CBaseScene$m_leaderArray;
extern s32 _10CBaseScene$m_pCameraMotion;
extern s32 _10CBaseScene$m_pEffect2D;
extern s32 _10CBaseScene$m_pEffect3D;
extern void *_10CBaseScene$m_soldierArray;
extern M2C_UNK _13CSceneManager$m_modelArray;
extern M2C_UNK _13CSceneManager$m_motionArray;
extern s32 _13CSceneManager$m_nCurrentTick;
extern s32 _13CSceneManager$m_pCamera;
extern s32 _13CSceneManager$m_pLightManager;
extern s32 _nHitCnt;
extern void *pModelData;

void Init__8CScene05RC13_SOpeningInfo(void *arg0, void *arg1, s32 arg2) {
    s32 *var_s3;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a3;
    s32 temp_a4;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s3_3;
    s32 temp_s6;
    s32 temp_s8;
    s32 temp_v0_11;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 var_a2;
    s32 var_s1;
    s32 var_v1;
    s32 var_v1_2;
    void **var_a0;
    void **var_s0;
    void **var_s2;
    void *temp_a0;
    void *temp_a2;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s1_3;
    void *temp_s7;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_12;
    void *temp_v0_13;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1;
    void *temp_v1_2;

    var_a2 = arg2;
    temp_s7 = arg1 + 0x48;
    _13CSceneManager$m_nCurrentTick = 0;
    temp_v1 = *((M2C_FIELD(arg1, s32 *, 0x48) * 4) + &_10CBaseScene$m_leaderArray);
    M2C_FIELD(arg0, void **, 4) = temp_v1;
    M2C_FIELD(temp_v1, s8 *, 0x56) = 1;
    temp_v0 = M2C_FIELD(arg0, void **, 4);
    var_v1 = M2C_FIELD(temp_v0, s32 *, 0x3E4);
    M2C_FIELD(temp_v0, s32 *, 0x11C) = 1;
    if (var_v1 > 0) {
        var_a0 = temp_v0 + 0x3D4;
        var_a2 = 0x8000;
        do {
            temp_v0_2 = *var_a0;
            var_v1 -= 1;
            var_a0 += 4;
            M2C_FIELD(temp_v0_2, s32 *, 0x80B0) = 1;
        } while (var_v1 != 0);
    }
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(8, &_10CBaseScene$m_clothArray, var_a2);
    var_s1 = 5;
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x58) = 1;
    var_s3 = &_13CSceneManager$m_motionArray + 0x198;
    var_s2 = &pModelData;
    var_s0 = &_10CBaseScene$m_soldierArray;
    do {
        temp_v1_2 = *var_s0;
        var_s1 -= 1;
        *var_s2 = M2C_FIELD(temp_v1_2, void **, 0x114);
        M2C_FIELD(temp_v1_2, s8 *, 0x56) = 1;
        var_s2 += 4;
        M2C_FIELD(temp_v1_2, void **, 0x114) = (void *) M2C_FIELD(&_13CSceneManager$m_modelArray, void **, 0x158);
        temp_v0_3 = *var_s0;
        M2C_FIELD(temp_v0_3, s32 *, 0x11C) = 1;
        SetMotion__13CBaseModelObjP11CMotionData(temp_v0_3, *var_s3);
        var_s3 += 4;
        M2C_FIELD(*var_s0, s8 *, 0x58) = 1;
        temp_a0 = *var_s0;
        var_s0 += 4;
        temp_v0_4 = temp_a0 + 0x150;
        temp_a2 = temp_a0 + 0x290;
        M2C_FIELD(temp_v0_4, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_a0, u16 *, 0x54) = (u16) M2C_FIELD(M2C_FIELD(M2C_FIELD(&_13CSceneManager$m_modelArray, void **, 0x158), void **, 4), u16 *, 0xE);
        M2C_FIELD(temp_v0_4, s8 *, 0x56) = 0;
        M2C_FIELD(temp_v0_4, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_a2, s8 *, 0x56) = 0;
        M2C_FIELD(temp_a2, s32 *, 0x11C) = 0;
    } while (var_s1 >= 0);
    temp_v0_5 = GetWeaponID__Fii(M2C_FIELD(arg1, s32 *, 0x48), 5, temp_a2);
    temp_s6 = GetOppositeWeapon__Fi(temp_v0_5);
    temp_v0_6 = GetWeaponType__Fii(temp_v0_5, 0);
    switch (temp_v0_6) {                            /* irregular */
    default:
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x194));
        temp_s1 = M2C_FIELD(arg0, void **, 4);
        temp_a2_2 = *((temp_v0_5 * 4) + &_13CSceneManager$m_modelArray);
        temp_s3 = (M2C_FIELD(*M2C_FIELD(temp_s1, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
        if (temp_a2_2 != 0) {
            temp_s0 = temp_s1 + 0x150;
            M2C_FIELD(temp_s0, s32 *, 0x114) = temp_a2_2;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x1B0), temp_a2_2, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x1B0));
            M2C_FIELD(temp_s0, s32 *, 0xE4) = temp_s3;
            M2C_FIELD(temp_s0, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0, void **, 0xE0) = temp_s1;
        } else {
            temp_v0_7 = temp_s1 + 0x150;
            M2C_FIELD(temp_v0_7, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_7, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_7, s8 *, 0x56) = 0;
        }
        temp_v0_8 = temp_s1 + 0x290;
        M2C_FIELD(temp_v0_8, s8 *, 0x56) = 0;
        M2C_FIELD(temp_v0_8, s32 *, 0x11C) = 0;
        var_v1_2 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x1C4);
block_25:
        _10CBaseScene$m_pCameraMotion = var_v1_2;
        break;
    case 2:
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x190));
        temp_s1_2 = M2C_FIELD(arg0, void **, 4);
        temp_a2_3 = *((temp_v0_5 * 4) + &_13CSceneManager$m_modelArray);
        temp_s3_2 = (M2C_FIELD(*M2C_FIELD(temp_s1_2, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
        if (temp_a2_3 != 0) {
            temp_s0_2 = temp_s1_2 + 0x150;
            M2C_FIELD(temp_s0_2, s32 *, 0x114) = temp_a2_3;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_2, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x1C0), temp_a2_3, M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x1C0));
            M2C_FIELD(temp_s0_2, s32 *, 0xE4) = temp_s3_2;
            M2C_FIELD(temp_s0_2, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_2, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0_2, void **, 0xE0) = temp_s1_2;
        } else {
            temp_v0_9 = temp_s1_2 + 0x150;
            M2C_FIELD(temp_v0_9, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_9, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_9, s8 *, 0x56) = 0;
        }
        temp_v0_10 = temp_s1_2 + 0x290;
        M2C_FIELD(temp_v0_10, s8 *, 0x56) = 0;
        M2C_FIELD(temp_v0_10, s32 *, 0x11C) = 0;
        var_v1_2 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x1C4);
        goto block_25;
    case 3:
        SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD((void *)0x3A0960, s32 *, 0x18C));
        temp_s1_3 = M2C_FIELD(arg0, void **, 4);
        temp_a3 = *((temp_v0_5 * 4) + &_13CSceneManager$m_modelArray);
        temp_s8 = M2C_FIELD((void *)0x3A0960, s32 *, 0x1B8);
        temp_v0_11 = M2C_FIELD(*M2C_FIELD(temp_s1_3, void ***, 0x114), s32 *, 0x10) < 0x21;
        temp_a4 = M2C_FIELD((void *)0x3A0960, s32 *, 0x1BC);
        temp_s2 = *((temp_s6 * 4) + &_13CSceneManager$m_modelArray);
        temp_s3_3 = (temp_v0_11 != 0) ? 0x12 : 0x19;
        if (temp_a3 != 0) {
            temp_s0_3 = temp_s1_3 + 0x150;
            M2C_FIELD(temp_s0_3, s32 *, 0x114) = temp_a3;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_3, temp_a4, 0x12, temp_a3, temp_a4);
            M2C_FIELD(temp_s0_3, s32 *, 0xE4) = temp_s3_3;
            M2C_FIELD(temp_s0_3, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_3, s32 *, 0x11C) = 1;
            M2C_FIELD(temp_s0_3, void **, 0xE0) = temp_s1_3;
        } else {
            temp_v0_12 = temp_s1_3 + 0x150;
            M2C_FIELD(temp_v0_12, s32 *, 0xE0) = 0;
            M2C_FIELD(temp_v0_12, s32 *, 0x11C) = 0;
            M2C_FIELD(temp_v0_12, s8 *, 0x56) = 0;
        }
        temp_s0_4 = temp_s1_3 + 0x290;
        if (temp_s2 != 0) {
            M2C_FIELD(temp_s0_4, s32 *, 0x114) = temp_s2;
            SetMotion__13CBaseModelObjP11CMotionData(temp_s0_4, temp_s8);
            M2C_FIELD(temp_s0_4, s32 *, 0xE4) = (s32) ((temp_v0_11 == 0) ? 0x17 : 0x10);
            M2C_FIELD(temp_s0_4, s8 *, 0x56) = 1;
            M2C_FIELD(temp_s0_4, void **, 0xE0) = temp_s1_3;
            M2C_FIELD(temp_s0_4, s32 *, 0x11C) = 1;
        } else {
            temp_v0_13 = temp_s1_3 + 0x290;
            M2C_FIELD(temp_v0_13, s8 *, 0x56) = 0;
            M2C_FIELD(temp_v0_13, s32 *, 0x11C) = 0;
        }
        var_v1_2 = M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x1B4);
        goto block_25;
    }
    SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D, M2C_FIELD(arg0, void **, 4), 0);
    SetSmokeColor__9CEffect3DUcUcUc(_10CBaseScene$m_pEffect3D, 0x3C, 0x37, 0x28);
    if (M2C_FIELD(temp_s7, s32 *, 8) == 0) {
        CreateSun__9CEffect3DPf(_10CBaseScene$m_pEffect3D, sp, 100.0f, -2400.0f, 5000.0f, 1.0f);
    }
    SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D, 3, 5, 1);
    SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager, _13CSceneManager$m_pCamera, M2C_FIELD(temp_s7, s32 *, 8), M2C_FIELD(temp_s7, s32 *, 0xC), 5);
    _nHitCnt = 0;
    InitStage__2SRi7OP_TIME10OP_WEATHERfb(M2C_FIELD(temp_s7, s32 *, 4), M2C_FIELD(temp_s7, s32 *, 8), M2C_FIELD(temp_s7, s32 *, 0xC), 0, 0);
    Trace__FPCce(0x3B4428);
}
}
