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

M2C_UNK SetMotion__13CBaseModelObjP11CMotionData(); /* extern */
M2C_UNK SetupCut1__8CScene07();               /* extern */
M2C_UNK Trace__FPCce(); /* extern */
M2C_UNK Unit__7CMatrix();                     /* extern */
s32 rand();                                         /* extern */
extern s8 _10CBaseScene$m_leaderArray[];
extern void *_10CBaseScene$m_soldierArray;
extern s8 _13CSceneManager$m_modelArray[];
extern s8 _13CSceneManager$m_motionArray[];
extern s32 _13CSceneManager$m_nCurrentTick;
extern s32 nMaxSoldier;
static M2C_UNK D_003b4648;                          /* unable to generate initializer: unknown type; const */

void Init__8CScene07RC13_SOpeningInfo(void *arg0, s32 arg1) {
    void **sp0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 var_a1;
    s32 var_a2;
    s32 var_s0;
    s32 var_s3;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_v1;
    s8 temp_a0;
    void **temp_s0;
    void **var_s0_2;
    void **var_s2;
    void **var_s8;
    void *temp_a0_2;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s1_3;
    void *temp_s1_4;
    void *temp_s1_5;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_11;
    void *temp_v0_12;
    void *temp_v0_13;
    void *temp_v0_14;
    void *temp_v0_15;
    void *temp_v0_16;
    void *temp_v0_17;
    void *temp_v0_18;
    void *temp_v0_19;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    var_s4 = 0;
    _13CSceneManager$m_nCurrentTick = 0;
    sp0 = arg0 + 0x20;
    var_s0 = 0 * 4;
    do {
        temp_s0 = arg0 + 4 + var_s0;
        temp_v1 = *(s32 *)((*(s32 *)(arg1 + 0x64 + var_s0) * 4) + _10CBaseScene$m_leaderArray);
        *temp_s0 = temp_v1;
        Unit__7CMatrix(temp_v1);
        temp_a0 = var_s4 == 0;
        M2C_FIELD(*temp_s0, s8 *, 0x56) = temp_a0;
        temp_v0 = *temp_s0;
        M2C_FIELD(temp_v0, s8 *, 0x58) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x11C) = (s32) temp_a0;
        temp_v0_2 = *temp_s0;
        var_v1 = M2C_FIELD(temp_v0_2, s32 *, 0x3E4);
        temp_a2 = var_s4 + 1;
        if (var_v1 > 0) {
            var_s0_2 = temp_v0_2 + 0x3D4;
            do {
                temp_v0_3 = *var_s0_2;
                var_v1 -= 1;
                var_s0_2 += 4;
                M2C_FIELD(temp_v0_3, s32 *, 0x80B0) = 1;
            } while (var_v1 != 0);
        }
        var_s4 = temp_a2;
        var_s0 = var_s4 * 4;
    } while (var_s4 < 7);
    SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 4), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x1E4), temp_a2);
    SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 8), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x1E8));
    SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0xC), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x1EC));
    SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0x10), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x1F4));
    SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0x14), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x1F8));
    SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0x18), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x1FC));
    SetMotion__13CBaseModelObjP11CMotionData(M2C_FIELD(arg0, void **, 0x1C), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x1F0));
    temp_s1 = M2C_FIELD(arg0, void **, 4);
    temp_s2 = (M2C_FIELD(*M2C_FIELD(temp_s1, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
    if (M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xA0) != 0) {
        temp_s0_2 = temp_s1 + 0x150;
        M2C_FIELD(temp_s0_2, s32 *, 0x114) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xA0);
        SetMotion__13CBaseModelObjP11CMotionData(temp_s0_2, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x21C), M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xA0), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x21C));
        M2C_FIELD(temp_s0_2, s32 *, 0xE4) = temp_s2;
        M2C_FIELD(temp_s0_2, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s0_2, s32 *, 0x11C) = 1;
        M2C_FIELD(temp_s0_2, void **, 0xE0) = temp_s1;
    } else {
        temp_v0_4 = temp_s1 + 0x150;
        M2C_FIELD(temp_v0_4, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0_4, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_v0_4, s8 *, 0x56) = 0;
    }
    temp_v0_5 = temp_s1 + 0x290;
    M2C_FIELD(temp_v0_5, s8 *, 0x56) = 0;
    M2C_FIELD(temp_v0_5, s32 *, 0x11C) = 0;
    temp_s1_2 = M2C_FIELD(arg0, void **, 8);
    temp_s2_2 = (M2C_FIELD(*M2C_FIELD(temp_s1_2, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
    if (M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x7C) != 0) {
        temp_s0_3 = temp_s1_2 + 0x150;
        M2C_FIELD(temp_s0_3, s32 *, 0x114) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x7C);
        SetMotion__13CBaseModelObjP11CMotionData(temp_s0_3, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x220), M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x7C), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x220));
        M2C_FIELD(temp_s0_3, s32 *, 0xE4) = temp_s2_2;
        M2C_FIELD(temp_s0_3, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s0_3, s32 *, 0x11C) = 1;
        M2C_FIELD(temp_s0_3, void **, 0xE0) = temp_s1_2;
    } else {
        temp_v0_6 = temp_s1_2 + 0x150;
        M2C_FIELD(temp_v0_6, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0_6, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_v0_6, s8 *, 0x56) = 0;
    }
    temp_v0_7 = temp_s1_2 + 0x290;
    M2C_FIELD(temp_v0_7, s8 *, 0x56) = 0;
    M2C_FIELD(temp_v0_7, s32 *, 0x11C) = 0;
    temp_s1_3 = M2C_FIELD(arg0, void **, 0xC);
    temp_s2_3 = (M2C_FIELD(*M2C_FIELD(temp_s1_3, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
    if (M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xA4) != 0) {
        temp_s0_4 = temp_s1_3 + 0x150;
        M2C_FIELD(temp_s0_4, s32 *, 0x114) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xA4);
        SetMotion__13CBaseModelObjP11CMotionData(temp_s0_4, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x224), M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xA4), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x224));
        M2C_FIELD(temp_s0_4, s32 *, 0xE4) = temp_s2_3;
        M2C_FIELD(temp_s0_4, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s0_4, s32 *, 0x11C) = 1;
        M2C_FIELD(temp_s0_4, void **, 0xE0) = temp_s1_3;
    } else {
        temp_v0_8 = temp_s1_3 + 0x150;
        M2C_FIELD(temp_v0_8, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0_8, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_v0_8, s8 *, 0x56) = 0;
    }
    temp_v0_9 = temp_s1_3 + 0x290;
    M2C_FIELD(temp_v0_9, s8 *, 0x56) = 0;
    M2C_FIELD(temp_v0_9, s32 *, 0x11C) = 0;
    temp_s1_4 = M2C_FIELD(arg0, void **, 0x10);
    temp_s2_4 = (M2C_FIELD(*M2C_FIELD(temp_s1_4, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
    if (M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x88) != 0) {
        temp_s0_5 = temp_s1_4 + 0x150;
        M2C_FIELD(temp_s0_5, s32 *, 0x114) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x88);
        SetMotion__13CBaseModelObjP11CMotionData(temp_s0_5, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x22C), M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x88), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x22C));
        M2C_FIELD(temp_s0_5, s32 *, 0xE4) = temp_s2_4;
        M2C_FIELD(temp_s0_5, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s0_5, s32 *, 0x11C) = 1;
        M2C_FIELD(temp_s0_5, void **, 0xE0) = temp_s1_4;
    } else {
        temp_v0_10 = temp_s1_4 + 0x150;
        M2C_FIELD(temp_v0_10, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0_10, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_v0_10, s8 *, 0x56) = 0;
    }
    temp_v0_11 = temp_s1_4 + 0x290;
    M2C_FIELD(temp_v0_11, s8 *, 0x56) = 0;
    M2C_FIELD(temp_v0_11, s32 *, 0x11C) = 0;
    temp_s1_5 = M2C_FIELD(arg0, void **, 0x14);
    temp_s2_5 = (M2C_FIELD(*M2C_FIELD(temp_s1_5, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
    if (M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x84) != 0) {
        temp_s0_6 = temp_s1_5 + 0x150;
        M2C_FIELD(temp_s0_6, s32 *, 0x114) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x84);
        SetMotion__13CBaseModelObjP11CMotionData(temp_s0_6, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x22C), M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x84), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x22C));
        M2C_FIELD(temp_s0_6, s32 *, 0xE4) = temp_s2_5;
        M2C_FIELD(temp_s0_6, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s0_6, s32 *, 0x11C) = 1;
        M2C_FIELD(temp_s0_6, void **, 0xE0) = temp_s1_5;
    } else {
        temp_v0_12 = temp_s1_5 + 0x150;
        M2C_FIELD(temp_v0_12, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0_12, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_v0_12, s8 *, 0x56) = 0;
    }
    temp_v0_13 = temp_s1_5 + 0x290;
    M2C_FIELD(temp_v0_13, s8 *, 0x56) = 0;
    M2C_FIELD(temp_v0_13, s32 *, 0x11C) = 0;
    temp_s1_6 = M2C_FIELD(arg0, void **, 0x18);
    temp_s2_6 = (M2C_FIELD(*M2C_FIELD(temp_s1_6, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
    if (M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x90) != 0) {
        temp_s0_7 = temp_s1_6 + 0x150;
        M2C_FIELD(temp_s0_7, s32 *, 0x114) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x90);
        SetMotion__13CBaseModelObjP11CMotionData(temp_s0_7, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x228), M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x90), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x228));
        M2C_FIELD(temp_s0_7, s32 *, 0xE4) = temp_s2_6;
        M2C_FIELD(temp_s0_7, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s0_7, s32 *, 0x11C) = 1;
        M2C_FIELD(temp_s0_7, void **, 0xE0) = temp_s1_6;
    } else {
        temp_v0_14 = temp_s1_6 + 0x150;
        M2C_FIELD(temp_v0_14, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0_14, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_v0_14, s8 *, 0x56) = 0;
    }
    temp_v0_15 = temp_s1_6 + 0x290;
    M2C_FIELD(temp_v0_15, s8 *, 0x56) = 0;
    M2C_FIELD(temp_v0_15, s32 *, 0x11C) = 0;
    temp_s1_7 = M2C_FIELD(arg0, void **, 0x1C);
    temp_s2_7 = (M2C_FIELD(*M2C_FIELD(temp_s1_7, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
    if (M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xBC) != 0) {
        temp_s0_8 = temp_s1_7 + 0x150;
        M2C_FIELD(temp_s0_8, s32 *, 0x114) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xBC);
        SetMotion__13CBaseModelObjP11CMotionData(temp_s0_8, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x22C), M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xBC), M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x22C));
        M2C_FIELD(temp_s0_8, s32 *, 0xE4) = temp_s2_7;
        M2C_FIELD(temp_s0_8, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s0_8, s32 *, 0x11C) = 1;
        M2C_FIELD(temp_s0_8, void **, 0xE0) = temp_s1_7;
    } else {
        temp_v0_16 = temp_s1_7 + 0x150;
        M2C_FIELD(temp_v0_16, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0_16, s32 *, 0x11C) = 0;
        M2C_FIELD(temp_v0_16, s8 *, 0x56) = 0;
    }
    temp_v1_2 = temp_s1_7 + 0x290;
    M2C_FIELD(temp_v1_2, s8 *, 0x56) = 0;
    M2C_FIELD(temp_v1_2, s32 *, 0x11C) = 0;
    var_s4_2 = 0;
    if (nMaxSoldier > 0) {
        var_s2 = sp0;
        var_s8 = &_10CBaseScene$m_soldierArray;
        do {
            temp_v0_17 = *var_s8;
            *var_s2 = temp_v0_17;
            Unit__7CMatrix(temp_v0_17);
            M2C_FIELD(*var_s2, s8 *, 0x56) = 0;
            temp_v1_3 = *var_s2;
            M2C_FIELD(temp_v1_3, s8 *, 0x58) = 0;
            M2C_FIELD(temp_v1_3, s32 *, 0x11C) = 0;
            temp_a0_2 = *var_s2;
            if (!(rand() & 1)) {
                SetMotion__13CBaseModelObjP11CMotionData(temp_a0_2, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x200));
                var_a1 = M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x22C);
                var_a2 = M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xB4);
                var_s3 = (M2C_FIELD(*M2C_FIELD(*var_s2, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
                if (var_a2 == 0) {
                    goto block_33;
                }
                goto block_32;
            }
            SetMotion__13CBaseModelObjP11CMotionData(temp_a0_2, M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x204));
            var_a1 = M2C_FIELD(_13CSceneManager$m_motionArray, s32 *, 0x230);
            var_a2 = M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xAC);
            var_s3 = (M2C_FIELD(*M2C_FIELD(*var_s2, void ***, 0x114), s32 *, 0x10) < 0x21) ? 0x12 : 0x19;
            if (var_a2 != 0) {
block_32:
                temp_s0_9 = *var_s2 + 0x150;
                M2C_FIELD(temp_s0_9, s32 *, 0x114) = var_a2;
                SetMotion__13CBaseModelObjP11CMotionData(temp_s0_9, var_a1, var_a2);
                M2C_FIELD(temp_s0_9, s32 *, 0xE4) = var_s3;
                M2C_FIELD(temp_s0_9, s32 *, 0x11C) = 1;
                M2C_FIELD(temp_s0_9, s8 *, 0x56) = 1;
                M2C_FIELD(temp_s0_9, void **, 0xE0) = *var_s2;
            } else {
block_33:
                temp_v0_18 = *var_s2 + 0x150;
                M2C_FIELD(temp_v0_18, s32 *, 0xE0) = 0;
                M2C_FIELD(temp_v0_18, s32 *, 0x11C) = 0;
                M2C_FIELD(temp_v0_18, s8 *, 0x56) = 0;
            }
            temp_v0_19 = *var_s2 + 0x290;
            M2C_FIELD(temp_v0_19, s8 *, 0x56) = 0;
            M2C_FIELD(temp_v0_19, s32 *, 0x11C) = 0;
            var_s4_2 += 1;
            var_s8 += 4;
            var_s2 += 4;
        } while (var_s4_2 < nMaxSoldier);
    }
    SetupCut1__8CScene07(arg0);
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
    temp_a1 = M2C_FIELD(*M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x234), s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x60) = temp_a1;
    M2C_FIELD(arg0, s32 *, 0x64) = (s32) M2C_FIELD(*M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x238), s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x68) = (s32) M2C_FIELD(*M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x2BC), s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x6C) = (s32) M2C_FIELD(*M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x2C8), s32 *, 0x1C);
    Trace__FPCce(&D_003b4648, temp_a1, M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x238), M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x2BC), M2C_FIELD(_13CSceneManager$m_motionArray, void ***, 0x2C8));
}
