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
M2C_UNK RotateX__7CMatrixf(void *, f32);            /* extern */
M2C_UNK RotateY__7CMatrixf(void *, f32);            /* extern */
M2C_UNK RotateZ__7CMatrixf(void *, f32);            /* extern */
M2C_UNK SetDefaultMatrix__12CFixModelObj(); /* extern */
M2C_UNK Translate__7CMatrixRC7CVector(void *, void *, f32, f32, f32, s32); /* extern */
M2C_UNK Unit__7CMatrix();                     /* extern */
extern s8 _10CBaseScene$m_stageArray[];
extern s8 _13CSceneManager$m_modelArray[];
extern void *_13CSceneManager$m_pTexManager;
extern s32 g_bVisible;
extern f32 g_fPI;
extern f32 g_fRotate;
extern s32 g_nStageID;
static M2C_UNK POSTBL_KANTO1_KANTO_TREE;            /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_KANTO1_KANTO_POT;             /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_KOUKIN1_KOUKIN_TREE;          /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_KOUKIN1_KOUKIN_TENT;          /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_CHOUHAN1_CHOUHAN_TREE;        /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_KOROUKAN_KOROUKAN_HATA;       /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_KOROUKAN_KOROUKAN_TREE;       /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_SEKIHEKI_SEKIHEKI_SHIP1;      /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_SEKIHEKI_SEKIHEKI_SHIP2;      /* unable to generate initializer: unknown type; const */
static M2C_UNK POSTBL_JYOUNAI_OKI_JOUNAI_OKI;       /* unable to generate initializer: unknown type; const */

void InitStage__2SRi7OP_TIME10OP_WEATHERfb(s32 arg0, s32 arg1, s32 arg3, f32 fparg0) {
    f32 sp[4] __attribute__((aligned(16)));
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_s4;
    s32 var_s4_10;
    s32 var_s4_2;
    s32 var_s4_3;
    s32 var_s4_4;
    s32 var_s4_5;
    s32 var_s4_6;
    s32 var_s4_7;
    s32 var_s4_8;
    s32 var_s4_9;
    s32 var_v0;
    void **var_a4;
    void **var_s3;
    void **var_s3_10;
    void **var_s3_2;
    void **var_s3_3;
    void **var_s3_4;
    void **var_s3_5;
    void **var_s3_6;
    void **var_s3_7;
    void **var_s3_8;
    void **var_s3_9;
    void **var_v1;
    void *temp_a2;
    void *temp_s0;
    void *temp_s0_10;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_v0;
    void *var_s1;
    void *var_s1_10;
    void *var_s1_2;
    void *var_s1_3;
    void *var_s1_4;
    void *var_s1_5;
    void *var_s1_6;
    void *var_s1_7;
    void *var_s1_8;
    void *var_s1_9;
    void *var_s2;
    void *var_s2_10;
    void *var_s2_2;
    void *var_s2_3;
    void *var_s2_4;
    void *var_s2_5;
    void *var_s2_6;
    void *var_s2_7;
    void *var_s2_8;
    void *var_s2_9;

    g_fRotate = fparg0;
    g_nStageID = arg0;
    if (arg0 != -1) {
        temp_a1 = *((arg0 * 4) + _13CSceneManager$m_modelArray);
        g_bVisible = 1;
        M2C_FIELD(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 0), s32 *, 0x40) = temp_a1;
        SetDefaultMatrix__12CFixModelObj(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 0), temp_a1);
        RotateY__7CMatrixf(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 0), fparg0);
        temp_a1_2 = arg1 * 2;
        var_a3 = 0;
        var_a4 = _10CBaseScene$m_stageArray + 8;
        do {
            temp_a2 = *var_a4;
            M2C_FIELD(temp_a2, s32 *, 0x44) = 1;
            if (var_a3 < 2) {
                var_v0 = M2C_FIELD(_13CSceneManager$m_pTexManager, s32 *, 0x8030) + temp_a1_2;
            } else {
                var_v0 = M2C_FIELD(_13CSceneManager$m_pTexManager, s32 *, 0x8030) + temp_a1_2 + 1;
            }
            var_a3 += 1;
            M2C_FIELD(temp_a2, s32 *, 0x50) = var_v0;
            var_a4 += 4;
        } while (var_a3 < 4);
        var_a2 = 0;
        switch (arg0) {
        case 0x37:
            var_s2 = &POSTBL_KANTO1_KANTO_TREE + 0x10;
            var_s1 = &POSTBL_KANTO1_KANTO_TREE + 0x14;
            var_s3 = _10CBaseScene$m_stageArray + 0x18;
            var_s4 = 0x18;
            do {
                temp_s0 = *var_s3;
                var_s4 -= 1;
                var_s3 += 4;
                M2C_FIELD(temp_s0, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0xFC);
                Unit__7CMatrix(temp_s0);
                RotateX__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0, M2C_FIELD(var_s1, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0, M2C_FIELD(var_s2, f32 *, -8));
                temp_f1 = M2C_FIELD(var_s2, f32 *, -4);
                temp_f2 = M2C_FIELD(var_s2, f32 *, 0);
                temp_f0 = M2C_FIELD(var_s1, f32 *, 0);
                var_s2 += 0x18;
                var_s1 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0, sp, temp_f1, temp_f2, temp_f0, 0);
                RotateX__7CMatrixf(temp_s0, g_fPI);
                RotateY__7CMatrixf(temp_s0, fparg0);
            } while (var_s4 >= 0);
            var_s2_2 = &POSTBL_KANTO1_KANTO_POT + 0x10;
            var_s1_2 = &POSTBL_KANTO1_KANTO_POT + 0x14;
            var_s3_2 = _10CBaseScene$m_stageArray + 0x7C;
            var_s4_2 = 7;
            do {
                temp_s0_2 = *var_s3_2;
                var_s4_2 -= 1;
                var_s3_2 += 4;
                M2C_FIELD(temp_s0_2, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x100);
                Unit__7CMatrix(temp_s0_2);
                RotateX__7CMatrixf(temp_s0_2, M2C_FIELD(var_s1_2, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_2, M2C_FIELD(var_s1_2, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_2, M2C_FIELD(var_s2_2, f32 *, -8));
                temp_f1_2 = M2C_FIELD(var_s2_2, f32 *, -4);
                temp_f2_2 = M2C_FIELD(var_s2_2, f32 *, 0);
                temp_f0_2 = M2C_FIELD(var_s1_2, f32 *, 0);
                var_s2_2 += 0x18;
                var_s1_2 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_2, sp, temp_f1_2, temp_f2_2, temp_f0_2, 0);
                RotateX__7CMatrixf(temp_s0_2, g_fPI);
                RotateY__7CMatrixf(temp_s0_2, fparg0);
            } while (var_s4_2 >= 0);
            var_a2 = M2C_FIELD((_13CSceneManager$m_modelArray + 0x1170), s32 *, 0x104);
            break;
        case 0x51:
            var_v1 = _10CBaseScene$m_stageArray + 8;
            var_a1 = 3;
            do {
                temp_v0 = *var_v1;
                var_a1 -= 1;
                var_v1 += 4;
                M2C_FIELD(temp_v0, s32 *, 0x44) = 0;
            } while (var_a1 >= 0);
            break;
        case 0x38:
            var_s2_3 = &POSTBL_CHOUHAN1_CHOUHAN_TREE + 0x10;
            var_s1_3 = &POSTBL_CHOUHAN1_CHOUHAN_TREE + 0x14;
            var_s3_3 = _10CBaseScene$m_stageArray + 0x18;
            var_s4_3 = 5;
            do {
                temp_s0_3 = *var_s3_3;
                var_s4_3 -= 1;
                var_s3_3 += 4;
                M2C_FIELD(temp_s0_3, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x108);
                Unit__7CMatrix(temp_s0_3);
                RotateX__7CMatrixf(temp_s0_3, M2C_FIELD(var_s1_3, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_3, M2C_FIELD(var_s1_3, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_3, M2C_FIELD(var_s2_3, f32 *, -8));
                temp_f1_3 = M2C_FIELD(var_s2_3, f32 *, -4);
                temp_f2_3 = M2C_FIELD(var_s2_3, f32 *, 0);
                temp_f0_3 = M2C_FIELD(var_s1_3, f32 *, 0);
                var_s2_3 += 0x18;
                var_s1_3 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_3, sp, temp_f1_3, temp_f2_3, temp_f0_3, 0);
                RotateX__7CMatrixf(temp_s0_3, g_fPI);
                RotateY__7CMatrixf(temp_s0_3, fparg0);
            } while (var_s4_3 >= 0);
            var_a2 = M2C_FIELD((_13CSceneManager$m_modelArray + 0x1170), s32 *, 0x10C);
            break;
        case 0x39:
            var_a2 = M2C_FIELD((_13CSceneManager$m_modelArray + 0x1170), s32 *, 0x110);
            break;
        case 0x3C:
            var_s2_4 = &POSTBL_SEKIHEKI_SEKIHEKI_SHIP1 + 0x10;
            var_s1_4 = &POSTBL_SEKIHEKI_SEKIHEKI_SHIP1 + 0x14;
            var_s3_4 = _10CBaseScene$m_stageArray + 0x18;
            var_s4_4 = 7;
            do {
                temp_s0_4 = *var_s3_4;
                var_s4_4 -= 1;
                var_s3_4 += 4;
                M2C_FIELD(temp_s0_4, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x12C);
                Unit__7CMatrix(temp_s0_4);
                RotateX__7CMatrixf(temp_s0_4, M2C_FIELD(var_s1_4, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_4, M2C_FIELD(var_s1_4, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_4, M2C_FIELD(var_s2_4, f32 *, -8));
                temp_f1_4 = M2C_FIELD(var_s2_4, f32 *, -4);
                temp_f2_4 = M2C_FIELD(var_s2_4, f32 *, 0);
                temp_f0_4 = M2C_FIELD(var_s1_4, f32 *, 0);
                var_s2_4 += 0x18;
                var_s1_4 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_4, sp, temp_f1_4, temp_f2_4, temp_f0_4, 0);
                RotateX__7CMatrixf(temp_s0_4, g_fPI);
                RotateY__7CMatrixf(temp_s0_4, fparg0);
            } while (var_s4_4 >= 0);
            var_s2_5 = &POSTBL_SEKIHEKI_SEKIHEKI_SHIP2 + 0x10;
            var_s1_5 = &POSTBL_SEKIHEKI_SEKIHEKI_SHIP2 + 0x14;
            var_s3_5 = _10CBaseScene$m_stageArray + 0x38;
            var_s4_5 = 2;
            do {
                temp_s0_5 = *var_s3_5;
                var_s4_5 -= 1;
                var_s3_5 += 4;
                M2C_FIELD(temp_s0_5, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x130);
                Unit__7CMatrix(temp_s0_5);
                RotateX__7CMatrixf(temp_s0_5, M2C_FIELD(var_s1_5, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_5, M2C_FIELD(var_s1_5, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_5, M2C_FIELD(var_s2_5, f32 *, -8));
                temp_f1_5 = M2C_FIELD(var_s2_5, f32 *, -4);
                temp_f2_5 = M2C_FIELD(var_s2_5, f32 *, 0);
                temp_f0_5 = M2C_FIELD(var_s1_5, f32 *, 0);
                var_s2_5 += 0x18;
                var_s1_5 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_5, sp, temp_f1_5, temp_f2_5, temp_f0_5, 0);
                RotateX__7CMatrixf(temp_s0_5, g_fPI);
                RotateY__7CMatrixf(temp_s0_5, fparg0);
            } while (var_s4_5 >= 0);
            var_a2 = M2C_FIELD((_13CSceneManager$m_modelArray + 0x1170), s32 *, 0x134);
            break;
        case 0x3B:
            var_s2_6 = &POSTBL_KOROUKAN_KOROUKAN_TREE + 0x10;
            var_s1_6 = &POSTBL_KOROUKAN_KOROUKAN_TREE + 0x14;
            var_s3_6 = _10CBaseScene$m_stageArray + 0x18;
            var_s4_6 = 6;
            do {
                temp_s0_6 = *var_s3_6;
                var_s4_6 -= 1;
                var_s3_6 += 4;
                M2C_FIELD(temp_s0_6, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x120);
                Unit__7CMatrix(temp_s0_6);
                RotateX__7CMatrixf(temp_s0_6, M2C_FIELD(var_s1_6, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_6, M2C_FIELD(var_s1_6, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_6, M2C_FIELD(var_s2_6, f32 *, -8));
                temp_f1_6 = M2C_FIELD(var_s2_6, f32 *, -4);
                temp_f2_6 = M2C_FIELD(var_s2_6, f32 *, 0);
                temp_f0_6 = M2C_FIELD(var_s1_6, f32 *, 0);
                var_s2_6 += 0x18;
                var_s1_6 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_6, sp, temp_f1_6, temp_f2_6, temp_f0_6, 0);
                RotateX__7CMatrixf(temp_s0_6, g_fPI);
                RotateY__7CMatrixf(temp_s0_6, fparg0);
            } while (var_s4_6 >= 0);
            var_s2_7 = &POSTBL_KOROUKAN_KOROUKAN_HATA + 0x10;
            var_s1_7 = &POSTBL_KOROUKAN_KOROUKAN_HATA + 0x14;
            var_s3_7 = _10CBaseScene$m_stageArray + 0x34;
            var_s4_7 = 5;
            do {
                temp_s0_7 = *var_s3_7;
                var_s4_7 -= 1;
                var_s3_7 += 4;
                M2C_FIELD(temp_s0_7, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x124);
                Unit__7CMatrix(temp_s0_7);
                RotateX__7CMatrixf(temp_s0_7, M2C_FIELD(var_s1_7, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_7, M2C_FIELD(var_s1_7, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_7, M2C_FIELD(var_s2_7, f32 *, -8));
                temp_f1_7 = M2C_FIELD(var_s2_7, f32 *, -4);
                temp_f2_7 = M2C_FIELD(var_s2_7, f32 *, 0);
                temp_f0_7 = M2C_FIELD(var_s1_7, f32 *, 0);
                var_s2_7 += 0x18;
                var_s1_7 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_7, sp, temp_f1_7, temp_f2_7, temp_f0_7, 0);
                RotateX__7CMatrixf(temp_s0_7, g_fPI);
                RotateY__7CMatrixf(temp_s0_7, fparg0);
            } while (var_s4_7 >= 0);
            var_a2 = M2C_FIELD((_13CSceneManager$m_modelArray + 0x1170), s32 *, 0x128);
            break;
        case 0x3D:
            var_s2_8 = &POSTBL_JYOUNAI_OKI_JOUNAI_OKI + 0x10;
            var_s1_8 = &POSTBL_JYOUNAI_OKI_JOUNAI_OKI + 0x14;
            var_s3_8 = _10CBaseScene$m_stageArray + 0x18;
            var_s4_8 = 9;
            do {
                temp_s0_8 = *var_s3_8;
                var_s4_8 -= 1;
                var_s3_8 += 4;
                M2C_FIELD(temp_s0_8, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x138);
                Unit__7CMatrix(temp_s0_8);
                RotateX__7CMatrixf(temp_s0_8, M2C_FIELD(var_s1_8, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_8, M2C_FIELD(var_s1_8, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_8, M2C_FIELD(var_s2_8, f32 *, -8));
                temp_f1_8 = M2C_FIELD(var_s2_8, f32 *, -4);
                temp_f2_8 = M2C_FIELD(var_s2_8, f32 *, 0);
                temp_f0_8 = M2C_FIELD(var_s1_8, f32 *, 0);
                var_s2_8 += 0x18;
                var_s1_8 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_8, sp, temp_f1_8, temp_f2_8, temp_f0_8, 0);
                RotateX__7CMatrixf(temp_s0_8, g_fPI);
                RotateY__7CMatrixf(temp_s0_8, fparg0);
            } while (var_s4_8 >= 0);
            var_a2 = M2C_FIELD((_13CSceneManager$m_modelArray + 0x1170), s32 *, 0x13C);
            break;
        default:
            var_s2_9 = &POSTBL_KOUKIN1_KOUKIN_TREE + 0x10;
            var_s1_9 = &POSTBL_KOUKIN1_KOUKIN_TREE + 0x14;
            var_s3_9 = _10CBaseScene$m_stageArray + 0x18;
            var_s4_9 = 0xA;
            do {
                temp_s0_9 = *var_s3_9;
                var_s4_9 -= 1;
                var_s3_9 += 4;
                M2C_FIELD(temp_s0_9, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x114);
                Unit__7CMatrix(temp_s0_9);
                RotateX__7CMatrixf(temp_s0_9, M2C_FIELD(var_s1_9, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_9, M2C_FIELD(var_s1_9, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_9, M2C_FIELD(var_s2_9, f32 *, -8));
                temp_f1_9 = M2C_FIELD(var_s2_9, f32 *, -4);
                temp_f2_9 = M2C_FIELD(var_s2_9, f32 *, 0);
                temp_f0_9 = M2C_FIELD(var_s1_9, f32 *, 0);
                var_s2_9 += 0x18;
                var_s1_9 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_9, sp, temp_f1_9, temp_f2_9, temp_f0_9, 0);
                RotateX__7CMatrixf(temp_s0_9, g_fPI);
                RotateY__7CMatrixf(temp_s0_9, fparg0);
            } while (var_s4_9 >= 0);
            var_s2_10 = &POSTBL_KOUKIN1_KOUKIN_TENT + 0x10;
            var_s1_10 = &POSTBL_KOUKIN1_KOUKIN_TENT + 0x14;
            var_s3_10 = _10CBaseScene$m_stageArray + 0x44;
            var_s4_10 = 7;
            do {
                temp_s0_10 = *var_s3_10;
                var_s4_10 -= 1;
                var_s3_10 += 4;
                M2C_FIELD(temp_s0_10, s32 *, 0x40) = (s32) M2C_FIELD(_13CSceneManager$m_modelArray, s32 *, 0x118);
                Unit__7CMatrix(temp_s0_10);
                RotateX__7CMatrixf(temp_s0_10, M2C_FIELD(var_s1_10, f32 *, -0x14));
                RotateY__7CMatrixf(temp_s0_10, M2C_FIELD(var_s1_10, f32 *, -0x10));
                RotateZ__7CMatrixf(temp_s0_10, M2C_FIELD(var_s2_10, f32 *, -8));
                temp_f1_10 = M2C_FIELD(var_s2_10, f32 *, -4);
                temp_f2_10 = M2C_FIELD(var_s2_10, f32 *, 0);
                temp_f0_10 = M2C_FIELD(var_s1_10, f32 *, 0);
                var_s2_10 += 0x18;
                var_s1_10 += 0x18;
                Translate__7CMatrixRC7CVector(temp_s0_10, sp, temp_f1_10, temp_f2_10, temp_f0_10, 0);
                RotateX__7CMatrixf(temp_s0_10, g_fPI);
                RotateY__7CMatrixf(temp_s0_10, fparg0);
            } while (var_s4_10 >= 0);
            var_a2 = M2C_FIELD((_13CSceneManager$m_modelArray + 0x1170), s32 *, 0x11C);
            break;
        }
        if (var_a2 == 0) {
            M2C_FIELD(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 4), s32 *, 0x44) = 0;
            return;
        }
        M2C_FIELD(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 4), s32 *, 0x40) = var_a2;
        SetDefaultMatrix__12CFixModelObj(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 4));
        M2C_FIELD(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 4), s32 *, 0x44) = 1;
        RotateY__7CMatrixf(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 4), fparg0);
        M2C_FIELD(M2C_FIELD(_10CBaseScene$m_stageArray, void **, 4), s32 *, 0x48) = arg3;
    }
}
