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
M2C_UNK InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(); /* extern */
extern s8 _10CBaseScene$m_clothArray[];
extern s8 _10CBaseScene$m_horseArray[];
extern s32 _13CSceneManager$m_nCurrentTick;
extern s32 nMaxSoldier;

void Cut3Change__8CScene07i(s32 arg0, s32 arg1, void **arg2, s32 arg3, void **arg4) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 var_a3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s1_8;
    s32 var_s1_9;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s8 temp_s0;
    s8 temp_s0_2;
    s8 temp_s0_3;
    s8 temp_s0_4;
    s8 temp_s0_5;
    s8 temp_s0_6;
    s8 temp_s0_7;
    s8 var_s0;
    s8 var_s4;
    s8 var_s4_2;
    s8 var_s4_3;
    void **var_a0;
    void **var_a0_2;
    void **var_a0_3;
    void **var_a0_4;
    void **var_a0_5;
    void **var_a0_6;
    void **var_a0_7;
    void **var_a1;
    void **var_a1_2;
    void **var_a1_3;
    void **var_a1_4;
    void **var_a2;
    void **var_a2_2;
    void **var_a4;
    void **var_a4_2;
    void **var_a4_3;
    void **var_a5;
    void **var_s2;
    void **var_s2_2;
    void **var_s3;
    void **var_s3_2;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1;
    void *temp_v1_10;
    void *temp_v1_11;
    void *temp_v1_12;
    void *temp_v1_13;
    void *temp_v1_14;
    void *temp_v1_15;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *temp_v1_9;

    var_a2 = arg2;
    var_a3 = arg3;
    var_a4 = arg4;
    switch (arg1) {                                 /* irregular */
    case 0:
        var_s2 = arg0 + 8;
        var_s1 = 1;
        var_s3 = _10CBaseScene$m_horseArray + 4;
        do {
            temp_s0 = ((u32) (var_s1 - 3) > 2U) ? 0 : 1;
            M2C_FIELD(*var_s2, s8 *, 0x56) = temp_s0;
            temp_v0 = *var_s2;
            M2C_FIELD(temp_v0, s8 *, 0x58) = temp_s0;
            M2C_FIELD(temp_v0, s32 *, 0x11C) = (s32) temp_s0;
            AttachHorse__9CHumanObjP9CHorseObj(*var_s2, *var_s3);
            M2C_FIELD(*var_s3, s8 *, 0x56) = temp_s0;
            temp_v1 = *var_s3;
            M2C_FIELD(temp_v1, s8 *, 0x58) = temp_s0;
            M2C_FIELD(temp_v1, s32 *, 0x11C) = (s32) temp_s0;
            if (temp_s0 != 0) {
                temp_v0_2 = *var_s2;
                var_v1 = M2C_FIELD(temp_v0_2, s32 *, 0x3E4);
                if (var_v1 > 0) {
                    var_a0 = temp_v0_2 + 0x3D4;
                    do {
                        temp_v0_3 = *var_a0;
                        var_v1 -= 1;
                        var_a0 += 4;
                        M2C_FIELD(temp_v0_3, s32 *, 0x80B0) = 1;
                    } while (var_v1 != 0);
                }
                M2C_FIELD(*var_s3, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
            }
            var_s1 += 1;
            var_s3 += 4;
            var_s2 += 4;
        } while (var_s1 < 7);
        temp_a0 = nMaxSoldier;
        var_s1_2 = 0;
        if (temp_a0 > 0) {
            var_s2_2 = arg0 + 0x20;
            var_s3_2 = _10CBaseScene$m_horseArray + 0x1C;
            do {
                temp_a0_2 = temp_a0 / 2;
                var_s0 = 0;
                if (var_s1_2 >= temp_a0_2) {
                    var_s0 = ((temp_a0_2 + 5) < var_s1_2) ? 0 : 1;
                }
                var_s4 = 0;
                if ((var_s1_2 == temp_a0_2) || (var_s1_2 == (temp_a0_2 + 1))) {
                    var_s4 = 1;
                }
                M2C_FIELD(*var_s2_2, s8 *, 0x56) = var_s0;
                temp_v1_2 = *var_s2_2;
                M2C_FIELD(temp_v1_2, s8 *, 0x58) = 0;
                M2C_FIELD(temp_v1_2, s32 *, 0x11C) = (s32) var_s0;
                AttachHorse__9CHumanObjP9CHorseObj(*var_s2_2, *var_s3_2);
                M2C_FIELD(*var_s3_2, s8 *, 0x56) = var_s0;
                temp_v1_3 = *var_s3_2;
                M2C_FIELD(temp_v1_3, s8 *, 0x58) = var_s4;
                M2C_FIELD(temp_v1_3, s32 *, 0x11C) = (s32) var_s0;
                if (var_s0 != 0) {
                    M2C_FIELD(*var_s3_2, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
                }
                var_s1_2 += 1;
                var_s3_2 += 4;
                var_s2_2 += 4;
            } while (var_s1_2 < nMaxSoldier);
        }
        var_s1_3 = temp_a0 + 7;
        if (var_s1_3 < 0x21) {
            var_a1 = (var_s1_3 * 4) + _10CBaseScene$m_horseArray;
            do {
                var_s1_3 += 1;
                M2C_FIELD(*var_a1, s8 *, 0x56) = 0;
                temp_v1_4 = *var_a1;
                var_a1 += 4;
                M2C_FIELD(temp_v1_4, s32 *, 0x11C) = 0;
            } while (var_s1_3 < 0x21);
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0xD, _10CBaseScene$m_clothArray);
        return;
    case 2:
        var_a2_2 = arg0 + 8;
        var_s1_4 = 1;
        var_a5 = _10CBaseScene$m_horseArray + 4;
        do {
            temp_s0_2 = ((u32) (var_s1_4 - 3) > 2U) ? 0 : 1;
            M2C_FIELD(*var_a2_2, s8 *, 0x56) = temp_s0_2;
            temp_v1_5 = *var_a2_2;
            M2C_FIELD(temp_v1_5, s8 *, 0x58) = temp_s0_2;
            M2C_FIELD(temp_v1_5, s32 *, 0x11C) = (s32) temp_s0_2;
            M2C_FIELD(*var_a5, s8 *, 0x56) = temp_s0_2;
            temp_v1_6 = *var_a5;
            M2C_FIELD(temp_v1_6, s8 *, 0x58) = temp_s0_2;
            M2C_FIELD(temp_v1_6, s32 *, 0x11C) = (s32) temp_s0_2;
            if (temp_s0_2 != 0) {
                temp_v0_4 = *var_a2_2;
                var_v1_2 = M2C_FIELD(temp_v0_4, s32 *, 0x3E4);
                if (var_v1_2 > 0) {
                    var_a0_2 = temp_v0_4 + 0x3D4;
                    var_a4 = (void **)0x8000;
                    var_a3 = 1;
                    do {
                        temp_v0_5 = *var_a0_2;
                        var_v1_2 -= 1;
                        var_a0_2 += 4;
                        M2C_FIELD(temp_v0_5, s32 *, 0x80B0) = 1;
                    } while (var_v1_2 != 0);
                }
                M2C_FIELD(*var_a5, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
            }
            var_s1_4 += 1;
            var_a5 += 4;
            var_a2_2 += 4;
        } while (var_s1_4 < 7);
        var_s1_5 = 0;
        if (nMaxSoldier > 0) {
            var_a0_3 = arg0 + 0x20;
            var_a2_2 = _10CBaseScene$m_horseArray + 0x1C;
            do {
                var_s4_2 = 0;
                temp_a1 = (s32) (nMaxSoldier + ((u32) nMaxSoldier >> 0x1F)) >> 1;
                temp_s0_3 = var_s1_5 >= temp_a1;
                if ((var_s1_5 == (temp_a1 + 3)) || (var_s1_5 == (temp_a1 + 4)) || (var_s1_5 == (temp_a1 + 6))) {
                    var_s4_2 = 1;
                }
                M2C_FIELD(*var_a0_3, s8 *, 0x56) = temp_s0_3;
                temp_v1_7 = *var_a0_3;
                M2C_FIELD(temp_v1_7, s8 *, 0x58) = 0;
                M2C_FIELD(temp_v1_7, s32 *, 0x11C) = (s32) temp_s0_3;
                M2C_FIELD(*var_a2_2, s8 *, 0x56) = temp_s0_3;
                temp_v1_8 = *var_a2_2;
                M2C_FIELD(temp_v1_8, s8 *, 0x58) = var_s4_2;
                M2C_FIELD(temp_v1_8, s32 *, 0x11C) = (s32) temp_s0_3;
                if (temp_s0_3 != 0) {
                    M2C_FIELD(*var_a2_2, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
                }
                var_s1_5 += 1;
                var_a2_2 += 4;
                var_a0_3 += 4;
            } while (var_s1_5 < nMaxSoldier);
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0xD, _10CBaseScene$m_clothArray, var_a2_2, var_a3, var_a4, var_a5, 2, 1);
        return;
    case 1:
        var_a1_2 = arg0 + 8;
        var_s1_6 = 1;
        var_a4_2 = _10CBaseScene$m_horseArray + 4;
        do {
            temp_s0_4 = (u32) (var_s1_6 - 3) > 2U;
            M2C_FIELD(*var_a1_2, s8 *, 0x56) = temp_s0_4;
            temp_v0_6 = *var_a1_2;
            M2C_FIELD(temp_v0_6, s8 *, 0x58) = temp_s0_4;
            M2C_FIELD(temp_v0_6, s32 *, 0x11C) = (s32) temp_s0_4;
            if (temp_s0_4 != 0) {
                temp_v0_7 = *var_a1_2;
                var_v1_3 = M2C_FIELD(temp_v0_7, s32 *, 0x3E4);
                if (var_v1_3 > 0) {
                    var_a0_4 = temp_v0_7 + 0x3D4;
                    var_a3 = 0x8000;
                    var_a2 = (void **)1;
                    do {
                        temp_v0_8 = *var_a0_4;
                        var_v1_3 -= 1;
                        var_a0_4 += 4;
                        M2C_FIELD(temp_v0_8, M2C_UNK32 *, 0x80B0) = 1;
                    } while (var_v1_3 != 0);
                }
            }
            M2C_FIELD(*var_a4_2, s8 *, 0x56) = temp_s0_4;
            temp_v1_9 = *var_a4_2;
            M2C_FIELD(temp_v1_9, s8 *, 0x58) = temp_s0_4;
            M2C_FIELD(temp_v1_9, s32 *, 0x11C) = (s32) temp_s0_4;
            if (temp_s0_4 != 0) {
                M2C_FIELD(*var_a4_2, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
            }
            var_s1_6 += 1;
            var_a4_2 += 4;
            var_a1_2 += 4;
        } while (var_s1_6 < 7);
        var_s1_7 = 0;
        if (nMaxSoldier > 0) {
            var_a0_5 = arg0 + 0x20;
            var_a1_3 = _10CBaseScene$m_horseArray + 0x1C;
            do {
                temp_s0_5 = var_s1_7 < 3;
                M2C_FIELD(*var_a0_5, s8 *, 0x56) = temp_s0_5;
                temp_v1_10 = *var_a0_5;
                M2C_FIELD(temp_v1_10, s8 *, 0x58) = 0;
                M2C_FIELD(temp_v1_10, s32 *, 0x11C) = (s32) temp_s0_5;
                M2C_FIELD(*var_a1_3, s8 *, 0x56) = temp_s0_5;
                temp_v1_11 = *var_a1_3;
                M2C_FIELD(temp_v1_11, s8 *, 0x58) = (s8) (var_s1_7 == 1);
                M2C_FIELD(temp_v1_11, s32 *, 0x11C) = (s32) temp_s0_5;
                if (temp_s0_5 != 0) {
                    M2C_FIELD(*var_a1_3, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
                }
                var_s1_7 += 1;
                var_a1_3 += 4;
                var_a0_5 += 4;
            } while (var_s1_7 < nMaxSoldier);
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0xE, _10CBaseScene$m_clothArray, var_a2, var_a3, var_a4_2, (void **)2);
        return;
    case 3:
        var_a1_4 = arg0 + 8;
        var_s1_8 = 1;
        var_a4_3 = _10CBaseScene$m_horseArray + 4;
        do {
            temp_s0_6 = (u32) (var_s1_8 - 3) > 2U;
            M2C_FIELD(*var_a1_4, s8 *, 0x56) = temp_s0_6;
            temp_v1_12 = *var_a1_4;
            M2C_FIELD(temp_v1_12, s8 *, 0x58) = 0;
            M2C_FIELD(temp_v1_12, s32 *, 0x11C) = (s32) temp_s0_6;
            if (temp_s0_6 != 0) {
                temp_v0_9 = *var_a1_4;
                var_v1_4 = M2C_FIELD(temp_v0_9, s32 *, 0x3E4);
                if (var_v1_4 > 0) {
                    var_a0_6 = temp_v0_9 + 0x3D4;
                    var_a3 = 0x8000;
                    var_a2 = (void **)1;
                    do {
                        temp_v0_10 = *var_a0_6;
                        var_v1_4 -= 1;
                        var_a0_6 += 4;
                        M2C_FIELD(temp_v0_10, s32 *, 0x80B0) = 1;
                    } while (var_v1_4 != 0);
                }
            }
            M2C_FIELD(*var_a4_3, s8 *, 0x56) = temp_s0_6;
            temp_v1_13 = *var_a4_3;
            M2C_FIELD(temp_v1_13, s8 *, 0x58) = 0;
            M2C_FIELD(temp_v1_13, s32 *, 0x11C) = (s32) temp_s0_6;
            if (temp_s0_6 != 0) {
                M2C_FIELD(*var_a4_3, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
            }
            var_s1_8 += 1;
            var_a4_3 += 4;
            var_a1_4 += 4;
        } while (var_s1_8 < 7);
        var_s1_9 = 0;
        if (nMaxSoldier > 0) {
            var_a0_7 = arg0 + 0x20;
            var_a2 = _10CBaseScene$m_horseArray + 0x1C;
            var_a4_3 = (void **)5;
            var_a3 = 6;
            do {
                var_s4_3 = 0;
                temp_s0_7 = var_s1_9 < ((s32) (nMaxSoldier + ((u32) nMaxSoldier >> 0x1F)) >> 1);
                if ((var_s1_9 == 0) || (var_s1_9 == 2) || (var_s1_9 == 5) || (var_s1_9 == 6)) {
                    var_s4_3 = 1;
                }
                M2C_FIELD(*var_a0_7, s8 *, 0x56) = temp_s0_7;
                temp_v1_14 = *var_a0_7;
                M2C_FIELD(temp_v1_14, s8 *, 0x58) = 0;
                M2C_FIELD(temp_v1_14, s32 *, 0x11C) = (s32) temp_s0_7;
                M2C_FIELD(*var_a2, s8 *, 0x56) = temp_s0_7;
                temp_v1_15 = *var_a2;
                M2C_FIELD(temp_v1_15, s8 *, 0x58) = var_s4_3;
                M2C_FIELD(temp_v1_15, s32 *, 0x11C) = (s32) temp_s0_7;
                if (temp_s0_7 != 0) {
                    M2C_FIELD(*var_a2, s32 *, 0x14C) = (s32) _13CSceneManager$m_nCurrentTick;
                }
                var_s1_9 += 1;
                var_a2 += 4;
                var_a0_7 += 4;
            } while (var_s1_9 < nMaxSoldier);
        }
        InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0xE, _10CBaseScene$m_clothArray, var_a2, var_a3, var_a4_3, (void **)2);
        return;
    }
}
