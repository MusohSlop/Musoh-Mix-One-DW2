/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int s128 __attribute__((mode(TI)));
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

M2C_UNK AttachHorse__9CHumanObjP9CHorseObj(); /* extern */
M2C_UNK ClearFrameBuffEffect__9CEffect2D();      /* extern */
M2C_UNK ClearSmoke__9CEffect3D();                /* extern */
M2C_UNK InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(); /* extern */
M2C_UNK SetMotion__13CBaseModelObjP11CMotionData(); /* extern */
M2C_UNK SetSmokeAutoMove__9CEffect3DUc(); /* extern */
M2C_UNK SetSmokeObj__9CEffect3DP13CBaseModelObjUc(); /* extern */
extern s8 _10CBaseScene$m_clothArray[];
extern s8 _10CBaseScene$m_horseArray[];
extern s32 _10CBaseScene$m_pEffect2D;
extern s32 _10CBaseScene$m_pEffect3D;
extern s8 _13CSceneManager$m_motionArray[];
extern s32 nMaxSoldier;

void SetupCut4__8CScene07(s32 arg0) {
    s32 temp_a0;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_v0;
    s32 var_v1;
    void **temp_a1;
    void **var_a0;
    void **var_a1;
    void **var_s0;
    void **var_s1;
    void **var_s4;
    void **var_v1_2;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a1_2;
    s8 *temp_s0;
    void *temp_s0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *var_v0_2;

    var_s2 = 0;
    ClearSmoke__9CEffect3D(_10CBaseScene$m_pEffect3D);
    SetSmokeAutoMove__9CEffect3DUc(_10CBaseScene$m_pEffect3D, 1);
    ClearFrameBuffEffect__9CEffect2D(_10CBaseScene$m_pEffect2D);
    temp_s0 = arg0 + 4;
    var_v0 = 0 * 4;
    do {
        temp_v0 = *(temp_s0 + var_v0);
        var_v1 = M2C_FIELD(temp_v0, s32 *, 0x3E4);
        if (var_v1 > 0) {
            var_a0 = temp_v0 + 0x3D4;
            do {
                temp_v0_2 = *var_a0;
                var_v1 -= 1;
                var_a0 += 4;
                M2C_FIELD(temp_v0_2, s32 *, 0x80B0) = 1;
            } while (var_v1 != 0);
        }
        if (var_s2 != 3) {
            temp_a0 = var_s2 * 4;
            if (var_s2 != 6) {
                temp_a1 = temp_s0 + temp_a0;
                M2C_FIELD(*temp_a1, s8 *, 0x56) = 0;
                temp_v1 = *temp_a1;
                M2C_FIELD(temp_v1, s8 *, 0x58) = 0;
                M2C_FIELD(temp_v1, s32 *, 0x11C) = 0;
                temp_v0_3 = *(temp_a0 + _10CBaseScene$m_horseArray);
                M2C_FIELD(temp_v0_3, s8 *, 0x58) = 0;
                M2C_FIELD(temp_v0_3, s8 *, 0x56) = 0;
                M2C_FIELD(temp_v0_3, s32 *, 0x11C) = 0;
            }
        }
        var_s2 += 1;
        var_v0 = var_s2 * 4;
    } while (var_s2 < 7);
    var_s4 = _10CBaseScene$m_horseArray + 0xC;
    var_s1 = temp_s0 + 0xC;
    var_s2_2 = 3;
    var_v0_2 = M2C_FIELD(temp_s0, void **, 0xC);
loop_9:
    M2C_FIELD(var_v0_2, s8 *, 0x56) = 1;
    temp_v1_2 = *var_s1;
    M2C_FIELD(temp_v1_2, s8 *, 0x58) = 1;
    M2C_FIELD(temp_v1_2, s32 *, 0x11C) = 1;
    temp_s0_2 = *var_s4;
    M2C_FIELD(temp_s0_2, s8 *, 0x56) = 1;
    M2C_FIELD(temp_s0_2, s8 *, 0x58) = 1;
    M2C_FIELD(temp_s0_2, s32 *, 0x11C) = 1;
    SetMotion__13CBaseModelObjP11CMotionData(temp_s0_2, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x208));
    if (var_s2_2 != 3) {
        var_v1_2 = M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x2C4);
    } else {
        var_v1_2 = M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x2C0);
    }
    temp_a1_2 = temp_s0_2 + 0x140;
    M2C_FIELD(temp_s0_2, void ***, 0x140) = var_v1_2;
    M2C_FIELD(temp_a1_2, s32 *, 0xC) = 0;
    M2C_FIELD(temp_a1_2, s32 *, 4) = 0;
    M2C_FIELD(temp_a1_2, s32 *, 8) = (s32) (M2C_FIELD(*var_v1_2, s32 *, 0x1C) - 1);
    temp_a0_2 = *var_s1;
    M2C_FIELD(temp_s0_2, s32 *, 0xF4) = 0xF;
    var_s2_2 += 3;
    var_s4 += 0xC;
    var_s1 += 0xC;
    AttachHorse__9CHumanObjP9CHorseObj(temp_a0_2, temp_s0_2);
    SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D, temp_s0_2, 1);
    if (var_s2_2 < 7) {
        var_v0_2 = *var_s1;
        goto loop_9;
    }
    var_s2_3 = 0;
    if (nMaxSoldier > 0) {
        var_s0 = arg0 + 0x20;
        var_a1 = _10CBaseScene$m_horseArray + 0x1C;
        do {
            var_s2_3 += 1;
            M2C_FIELD(*var_s0, s8 *, 0x56) = 0;
            temp_a0_3 = *var_s0;
            var_s0 += 4;
            M2C_FIELD(temp_a0_3, s8 *, 0x58) = 0;
            M2C_FIELD(temp_a0_3, s32 *, 0x11C) = 0;
            temp_v1_3 = *var_a1;
            M2C_FIELD(temp_v1_3, s8 *, 0x58) = 0;
            M2C_FIELD(temp_v1_3, s8 *, 0x56) = 0;
            M2C_FIELD(temp_v1_3, s32 *, 0x11C) = 0;
            var_a1 += 4;
        } while (var_s2_3 < nMaxSoldier);
    }
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0xF, _10CBaseScene$m_clothArray);
}
