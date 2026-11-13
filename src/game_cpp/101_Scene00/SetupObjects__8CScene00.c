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
static s8 sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
M2C_UNK Activate__9CClothObjb();     /* extern */
s32 AddIntcHandler();    /* extern */
M2C_UNK AttachCloth__9CHumanObjP9CClothObj(); /* extern */
M2C_UNK ChangeActiveBuff__7CSprite();      /* extern */
s32 CreateFlagData__10CClothDataiiffib(); /* extern */
s32 CreateFromSDF__10CClothDataPUI80i(); /* extern */
M2C_UNK CreateStage__2SRv();                        /* extern */
M2C_UNK Create__10CModelDataPUI80i(); /* extern */
M2C_UNK Create__11CMotionDataPUI80(); /* extern */
M2C_UNK DisableIntc();                       /* extern */
M2C_UNK EnableIntc();                        /* extern */
M2C_UNK FixTexture__15CTextureManageri(); /* extern */
M2C_UNK FlushCache();                        /* extern */
u32 GetLeaderArea__Fi();                         /* extern */
M2C_UNK InitEnvelope__14CLightModelObj();  /* extern */
M2C_UNK MakePacket__7CSprite(); /* extern */
M2C_UNK RemoveIntcHandler();            /* extern */
M2C_UNK RotateX__7CMatrixf();         /* extern */
M2C_UNK RotateX__8CBaseObjf();           /* extern */
M2C_UNK RotateY__8CBaseObjf();           /* extern */
M2C_UNK RotateZ__8CBaseObjf();           /* extern */
M2C_UNK SetTextureID__10CClothDataUi();     /* extern */
M2C_UNK SetWind__14CEulerClothObjRC7CVector(); /* extern */
M2C_UNK Trace__FPCce(); /* extern */
M2C_UNK Unit__7CMatrix();                  /* extern */
M2C_UNK Unit__7CVector();                  /* extern */
void *__14CEulerClothObjRC10CClothDataPC13CBaseModelObjRC15SEulerClothDefs(); /* extern */
M2C_UNK __Q213CBaseModelObj11SMotionInfo(); /* extern */
M2C_UNK __Q27CSprite13SSpritePacket();     /* extern */
M2C_UNK *__builtin_new();                    /* extern */
M2C_UNK *__builtin_vec_new();           /* extern */
M2C_UNK exit();                              /* extern */
s32 rand();                                 /* extern */
M2C_UNK sceGsSyncPath();            /* extern */
extern M2C_UNK D_003bc890;
extern M2C_UNK _10CBaseScene$m_clothArray;
extern M2C_UNK _10CBaseScene$m_clothDataArray;
extern M2C_UNK _10CBaseScene$m_horseArray;
extern M2C_UNK _10CBaseScene$m_leaderArray;
extern void *_10CBaseScene$m_pOpeningInfo;
extern M2C_UNK _10CBaseScene$m_soldierArray;
extern M2C_UNK *_13CSceneManager$m_modelArray;
extern M2C_UNK _13CSceneManager$m_motionArray;
extern M2C_UNK _13CSceneManager$m_objArray;
extern void *_13CSceneManager$m_pSpriteManager;
extern void *_13CSceneManager$m_pTexManager;
extern s32 bUseModel;
extern s32 bUseMotion;
extern s32 bUseTexture;
extern f32 g_fPI;
extern M2C_UNK *g_pArena;
extern M2C_UNK *g_pCurrentArena;
extern void *g_pDisplayInfo;
extern M2C_UNK g_sdfModelInfo;
extern M2C_UNK g_sdfMotionInfo;
extern M2C_UNK g_sdfTexInfo;
extern M2C_UNK g_sdfUserDataInfo;
extern M2C_UNK s_flagDefs;
static M2C_UNK OnHandleVSync__Fi;                   /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3b20;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3b38;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3b48;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3b60;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3b78;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3b88;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3c00;                          /* unable to generate initializer: unknown type; const */
static M2C_UNK D_003b3cc8;                          /* unable to generate initializer: unknown type; const */
static s32 MODEL2FTX_TABLE[0x57] = {
    5,
    6,
    7,
    8,
    9,
    0xA,
    0xB,
    0xC,
    0xD,
    0xE,
    0xF,
    0x10,
    0x11,
    0x12,
    0x13,
    0x14,
    0x15,
    0x16,
    0x17,
    0x18,
    0x19,
    0x1A,
    0x1B,
    0x1C,
    0x1D,
    0x1E,
    0x1F,
    0x20,
    0x21,
    0x22,
    0x23,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    3,
    4,
    0x24,
    0x25,
    0x26,
    0x27,
    0x28,
    0x29,
    0x2A,
    0x2B,
    1,
    0x2C,
    0x2D,
    0x25,
    0x2E,
    0x26,
    0x27,
    0x2F,
    0x30,
    0x28,
    0x31,
    0x32,
    0x29,
    0x33,
    0x34,
    0x2A,
    0x35,
    0x2B,
    2,
    0x36,
    0x2A,
    0x37,
    0x38,
    0,
    3,
}; /* const */
static M2C_UNK s_clothDefs;                         /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$9CHorseObj;                      /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$9CHumanObj;                      /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$9CModelObj;                      /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$14CLightModelObj;                /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$13CBaseModelObj;                 /* unable to generate initializer: unknown type; const */
static M2C_UNK _vt$8CBaseObj;                       /* unable to generate initializer: unknown type; const */

void SetupObjects__8CScene00(void) {
    f32 spF0;
    f32 spF4;
    f32 spF8;
    s32 spFC;
    s32 sp100;
    s8 *sp104;
    s32 sp108;
    s32 sp10C;
    void **sp110;
    s32 sp114;
    s32 sp118;
    s32 sp11C;
    void **sp120;
    M2C_UNK *sp124;
    M2C_UNK *sp128;
    s32 sp12C;
    M2C_UNK *sp130;
    M2C_UNK *sp134;
    M2C_UNK *sp138;
    M2C_UNK *sp13C;
    M2C_UNK *sp140;
    M2C_UNK *sp144;
    M2C_UNK *sp148;
    M2C_UNK *sp14C;
    M2C_UNK *sp150;
    s32 sp154;
    M2C_UNK *sp158;
    s32 sp15C;
    M2C_UNK *sp160;
    M2C_UNK *sp164;
    M2C_UNK *sp168;
    M2C_UNK *sp16C;
    s32 sp170;
    M2C_UNK *sp174;
    s32 sp178;
    M2C_UNK **sp17C;
    M2C_UNK **var_v0_2;
    M2C_UNK **var_v1_2;
    M2C_UNK *temp_a0;
    M2C_UNK *temp_a3;
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_s0_3;
    M2C_UNK *temp_s4;
    M2C_UNK *temp_s4_2;
    M2C_UNK *temp_s5;
    M2C_UNK *temp_s6;
    M2C_UNK *temp_s7;
    M2C_UNK *temp_s7_2;
    M2C_UNK *temp_s7_3;
    M2C_UNK *temp_s7_4;
    M2C_UNK *temp_s8;
    M2C_UNK *temp_s8_2;
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_10;
    M2C_UNK *temp_v0_12;
    M2C_UNK *temp_v0_13;
    M2C_UNK *temp_v0_14;
    M2C_UNK *temp_v0_15;
    M2C_UNK *temp_v0_17;
    M2C_UNK *temp_v0_18;
    M2C_UNK *temp_v0_22;
    M2C_UNK *temp_v0_23;
    M2C_UNK *temp_v0_25;
    M2C_UNK *temp_v0_26;
    M2C_UNK *temp_v0_28;
    M2C_UNK *temp_v0_29;
    M2C_UNK *temp_v0_2;
    M2C_UNK *temp_v0_31;
    M2C_UNK *temp_v0_32;
    M2C_UNK *temp_v0_36;
    M2C_UNK *temp_v0_4;
    M2C_UNK *temp_v0_6;
    M2C_UNK *temp_v0_7;
    M2C_UNK *temp_v0_9;
    M2C_UNK *var_s0;
    M2C_UNK *var_s0_12;
    M2C_UNK *var_s0_14;
    M2C_UNK *var_s0_16;
    M2C_UNK *var_s0_18;
    M2C_UNK *var_s0_20;
    M2C_UNK *var_s0_22;
    M2C_UNK *var_s0_24;
    M2C_UNK *var_s0_28;
    M2C_UNK *var_s0_2;
    M2C_UNK *var_s0_30;
    M2C_UNK *var_s0_4;
    M2C_UNK *var_s0_6;
    M2C_UNK *var_s0_8;
    M2C_UNK *var_s1_10;
    M2C_UNK *var_s1_13;
    M2C_UNK *var_s1_16;
    M2C_UNK *var_s1_19;
    M2C_UNK *var_s1_20;
    M2C_UNK *var_s1_22;
    M2C_UNK *var_s1_4;
    M2C_UNK *var_s1_7;
    M2C_UNK *var_s1_8;
    M2C_UNK *var_s2_2;
    M2C_UNK *var_s3_6;
    M2C_UNK *var_v0;
    M2C_UNK *var_v0_4;
    M2C_UNK temp_a4;
    M2C_UNK var_a2;
    f32 *var_a0_3;
    s16 temp_s3;
    s16 temp_s4_3;
    s32 *temp_s0_7;
    s32 *var_a1_2;
    s32 *var_s0_31;
    s32 *var_s1;
    s32 *var_s2_4;
    s32 *var_s3;
    s32 *var_s3_3;
    s32 *var_s4;
    s32 *var_s4_2;
    s32 *var_s5;
    s32 *var_s5_2;
    s32 *var_s6;
    s32 *var_v1_4;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a5;
    s32 temp_a5_2;
    s32 temp_s0;
    s32 temp_s0_4;
    s32 temp_s0_6;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_v0_11;
    s32 temp_v0_16;
    s32 temp_v0_19;
    s32 temp_v0_20;
    s32 temp_v0_24;
    s32 temp_v0_27;
    s32 temp_v0_30;
    s32 temp_v0_34;
    s32 temp_v0_5;
    s32 temp_v0_8;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a2_2;
    s32 var_s0_10;
    s32 var_s0_11;
    s32 var_s0_13;
    s32 var_s0_15;
    s32 var_s0_17;
    s32 var_s0_19;
    s32 var_s0_21;
    s32 var_s0_23;
    s32 var_s0_25;
    s32 var_s0_26;
    s32 var_s0_27;
    s32 var_s0_29;
    s32 var_s0_3;
    s32 var_s0_5;
    s32 var_s0_7;
    s32 var_s0_9;
    s32 var_s1_11;
    s32 var_s1_12;
    s32 var_s1_14;
    s32 var_s1_15;
    s32 var_s1_17;
    s32 var_s1_18;
    s32 var_s1_21;
    s32 var_s1_23;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_9;
    s32 var_s2;
    s32 var_s2_3;
    s32 var_s2_5;
    s32 var_s3_2;
    s32 var_s3_4;
    s32 var_s3_5;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_3;
    s32 var_v1_5;
    u16 temp_s1_4;
    u16 temp_s2;
    u16 temp_s2_2;
    u32 temp_v0_21;
    u32 temp_v0_3;
    u8 temp_v0_38;
    void **temp_s1_6;
    s8 *temp_s0_5;
    s8 *temp_s1_3;
    s8 *temp_s1_5;
    s8 *temp_s2_3;
    s8 *temp_s2_4;
    s8 *temp_s2_5;
    s8 *temp_s6_2;
    s8 *temp_v0_33;
    s8 *temp_v0_35;
    s8 *temp_v0_37;
    s8 *temp_v1;
    s8 *temp_v1_5;
    s8 *var_s3_7;
    s8 *var_s5_3;

    var_s2 = 0;
    sp100 = AddIntcHandler(2, &OnHandleVSync__Fi, 0);
    var_s3 = &bUseTexture;
    g_pCurrentArena = g_pArena;
    var_s4 = &g_sdfTexInfo + 4;
    var_s1 = sp;
    do {
        if (*var_s3 != 0) {
            temp_v1 = M2C_FIELD(_13CSceneManager$m_pTexManager, void **, 0x8028);
            temp_s0 = *var_s4 << 0xB;
            *var_s1 = M2C_FIELD(_13CSceneManager$m_pTexManager, s32 *, 0x4000);
            M2C_FIELD(temp_v1, M2C_UNK (**)(void *, M2C_UNK *, void *), 0x24)(_13CSceneManager$m_pTexManager + M2C_FIELD(temp_v1, s16 *, 0x20), g_pCurrentArena, _13CSceneManager$m_pTexManager);
            g_pCurrentArena += temp_s0;
            Trace__FPCce(&D_003b3b20, var_s2, *var_s1);
        }
        var_s2 += 1;
        var_s1 += 4;
        var_s4 += 8;
        var_s3 += 4;
    } while (var_s2 < 0x39);
    var_s6 = MODEL2FTX_TABLE;
    var_s5 = &g_sdfModelInfo + 4;
    var_s4_2 = &bUseModel;
    var_s3_2 = 0;
    do {
        var_s2_2 = NULL;
        if (*var_s4_2 != 0) {
            temp_s0_2 = g_pCurrentArena;
            temp_s1 = *var_s5 << 0xB;
            temp_v0 = __builtin_new(0x30);
            var_s2_2 = temp_v0;
            M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
            M2C_FIELD(temp_v0, s32 *, 8) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x18) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x20) = 0;
            M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
            Create__10CModelDataPUI80i(var_s2_2, temp_s0_2, *(sp + (*var_s6 * 4)));
            g_pCurrentArena += temp_s1;
            Trace__FPCce(&D_003b3b38, var_s3_2);
        }
        var_s3_2 += 1;
        var_s6 += 4;
        var_s5 += 8;
        var_s4_2 += 4;
        (&_13CSceneManager$m_modelArray)[M2C_FIELD(&_13CSceneManager$m_modelArray, s32 *, 0x800)] = var_s2_2;
        M2C_FIELD(&_13CSceneManager$m_modelArray, s32 *, 0x800) = (s32) (M2C_FIELD(&_13CSceneManager$m_modelArray, s32 *, 0x800) + 1);
    } while (var_s3_2 < 0x57);
    var_s5_2 = &g_sdfMotionInfo + 4;
    var_s3_3 = &bUseMotion;
    var_s2_3 = 0;
    do {
        var_s0 = NULL;
        if (*var_s3_3 != 0) {
            temp_s0_3 = g_pCurrentArena;
            temp_s1_2 = *var_s5_2 << 0xB;
            temp_v0_2 = __builtin_new(8);
            *temp_v0_2 = NULL;
            var_s0 = temp_v0_2;
            Create__11CMotionDataPUI80(var_s0, temp_s0_3);
            g_pCurrentArena += temp_s1_2;
            Trace__FPCce(&D_003b3b48, var_s2_3, M2C_FIELD(*var_s0, s32 *, 0x1C));
        }
        var_s2_3 += 1;
        var_s5_2 += 8;
        var_s3_3 += 4;
        *((M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x800) * 4) + &_13CSceneManager$m_motionArray) = var_s0;
        M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x800) = (s32) (M2C_FIELD(&_13CSceneManager$m_motionArray, s32 *, 0x800) + 1);
    } while (var_s2_3 < 0x13E);
    sp104 = _10CBaseScene$m_pOpeningInfo;
    temp_v0_3 = GetLeaderArea__Fi(M2C_FIELD(_10CBaseScene$m_pOpeningInfo, s32 *, 0xA0));
    switch (temp_v0_3) {
    case 1:
        var_a2 = 6;
        break;
    case 2:
        var_a2 = 0xE;
        break;
    case 3:
        var_a2 = 0x13;
        break;
    case 5:
        var_a2 = 0;
        break;
    case 4:
        var_a2 = 2;
        break;
    default:
        var_a2 = 5;
        break;
    }
    var_s1_2 = 0;
    sp108 = CreateFlagData__10CClothDataiiffib(M2C_FIELD(&s_flagDefs, s32 *, 0), M2C_FIELD(&s_flagDefs, s32 *, 4), var_a2, 1, M2C_FIELD(&s_flagDefs, f32 *, 8), M2C_FIELD(&s_flagDefs, f32 *, 0xC));
    *((M2C_FIELD(&_10CBaseScene$m_clothDataArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_clothDataArray) = sp108;
    M2C_FIELD(&_10CBaseScene$m_clothDataArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_clothDataArray, s32 *, 0x4000) + 1);
    Trace__FPCce(&D_003b3b60, 0x16, sp108);
    var_s2_4 = &g_sdfUserDataInfo + 4;
    do {
        temp_s0_4 = *var_s2_4;
        var_s2_4 += 8;
        temp_a1 = var_s1_2;
        temp_a2 = M2C_FIELD(&_10CBaseScene$m_clothDataArray, s32 *, 0x4000) + 1;
        *((M2C_FIELD(&_10CBaseScene$m_clothDataArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_clothDataArray) = CreateFromSDF__10CClothDataPUI80i(g_pCurrentArena, 0);
        temp_a3 = g_pCurrentArena + (temp_s0_4 << 0xB);
        M2C_FIELD(&_10CBaseScene$m_clothDataArray, s32 *, 0x4000) = temp_a2;
        var_s1_2 += 1;
        g_pCurrentArena = temp_a3;
        Trace__FPCce(&D_003b3b78, temp_a1, temp_a2, temp_a3, &D_003b3b78);
    } while (var_s1_2 < 0x16);
    sp10C = 0;
    sp17C = &_13CSceneManager$m_modelArray;
loop_25:
    temp_s5 = *sp17C;
    if (temp_s5 != NULL) {
        temp_s1_3 = M2C_FIELD(temp_s5, void **, 4);
        var_s3_4 = 1;
        Trace__FPCce(&D_003b3b88, sp10C, (s32) M2C_FIELD(temp_s1_3, u16 *, 0xE));
        temp_s4 = __builtin_new(0x3F0);
        temp_a0 = temp_s4;
        sp110 = M2C_FIELD(&_13CSceneManager$m_modelArray, void ***, 0x7C);
        M2C_FIELD(temp_s4, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
        temp_s2 = M2C_FIELD(temp_s1_3, u16 *, 0xE);
        var_s0_2 = temp_s4 + 0x60;
        Unit__7CMatrix(temp_a0);
        temp_v0_4 = temp_s4 + 0x40;
        M2C_FIELD(temp_s4, s32 *, 0x40) = 0;
        M2C_FIELD(temp_v0_4, f32 *, 0xC) = 1.0f;
        M2C_FIELD(temp_v0_4, s32 *, 4) = 0;
        M2C_FIELD(temp_v0_4, s32 *, 8) = 0;
        M2C_FIELD(temp_s4, u16 *, 0x54) = temp_s2;
        M2C_FIELD(temp_s4, M2C_UNK **, 0x5C) = &_vt$13CBaseModelObj;
        M2C_FIELD(temp_s4, f32 *, 0x50) = 1.0f;
        M2C_FIELD(temp_s4, s8 *, 0x56) = 1;
        M2C_FIELD(temp_s4, s8 *, 0x57) = 1;
        M2C_FIELD(temp_s4, s8 *, 0x58) = 0;
        do {
            var_s3_4 -= 1;
            Unit__7CMatrix(var_s0_2);
            var_s0_2 += 0x40;
        } while (var_s3_4 != -1);
        var_s0_3 = 0;
        __Q213CBaseModelObj11SMotionInfo(temp_s4 + 0xE8);
        temp_s8 = temp_s4 + 0x108;
        sp124 = temp_s4 + 0x140;
        __Q213CBaseModelObj11SMotionInfo(temp_s4 + 0xF8);
        sp128 = temp_s4 + 0x150;
        M2C_FIELD(temp_s4, M2C_UNK **, 0x114) = temp_s5;
        sp134 = temp_s4 + 0x190;
        sp138 = temp_s4 + 0x1B0;
        sp144 = temp_s4 + 0x290;
        RotateX__7CMatrixf(temp_s4, g_fPI);
        sp150 = temp_s4 + 0x2D0;
        M2C_FIELD(temp_s4, s32 *, 0x11C) = 1;
        sp158 = temp_s4 + 0x2F0;
        M2C_FIELD(temp_s4, s32 *, 0x118) = 0;
        sp168 = temp_s4 + 0x3D4;
        M2C_FIELD(temp_s4, s32 *, 0xE0) = 0;
        do {
            temp_v0_5 = M2C_FIELD(*M2C_FIELD(temp_s4, M2C_UNK **, 0x114), s32 *, 0x10);
            var_s1_3 = temp_v0_5 - 1;
            temp_v0_6 = __builtin_vec_new(temp_v0_5 * 0xC0);
            var_s0_4 = temp_v0_6;
            if (var_s1_3 != -1) {
                do {
                    var_s1_3 -= 1;
                    Unit__7CMatrix(var_s0_4);
                    Unit__7CMatrix(var_s0_4 + 0x40);
                    Unit__7CMatrix(var_s0_4 + 0x80);
                    var_s0_4 += 0xC0;
                } while (var_s1_3 != -1);
            }
            temp_s8[var_s0_3] = temp_v0_6;
            var_s0_3 += 1;
            if (temp_s8[var_s0_3] == NULL) {
                exit(0);
            }
        } while (var_s0_3 < 2);
        temp_v0_7 = __builtin_vec_new(M2C_FIELD(*M2C_FIELD(temp_s4, M2C_UNK **, 0x114), s32 *, 0x10) * 0x50);
        var_s0_5 = M2C_FIELD(*M2C_FIELD(temp_s4, M2C_UNK **, 0x114), s32 *, 0x10) - 1;
        var_s1_4 = temp_v0_7;
        if (var_s0_5 != -1) {
            do {
                var_s0_5 -= 1;
                Unit__7CMatrix(var_s1_4);
                Unit__7CVector(var_s1_4 + 0x40);
                var_s1_4 += 0x50;
            } while (var_s0_5 != -1);
        }
        M2C_FIELD(temp_s4, M2C_UNK **, 0x110) = temp_v0_7;
        M2C_FIELD(temp_s4, M2C_UNK **, 0x5C) = &_vt$14CLightModelObj;
        var_s1_5 = 1;
        var_s0_6 = sp138;
        M2C_FIELD(temp_s4, s32 *, 0x130) = 0;
        M2C_FIELD(temp_s4, s32 *, 0x134) = 0;
        InitEnvelope__14CLightModelObj(temp_s4);
        M2C_FIELD(temp_s4, s32 *, 0x140) = 0;
        M2C_FIELD(temp_s4, M2C_UNK **, 0x5C) = &_vt$9CHumanObj;
        M2C_FIELD(sp124, s32 *, 4) = 0;
        M2C_FIELD(sp124, s32 *, 0xC) = 0;
        M2C_FIELD(sp124, s32 *, 8) = 0;
        M2C_FIELD(sp128, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
        Unit__7CMatrix(sp128);
        M2C_FIELD(temp_s4, s32 *, 0x190) = 0;
        M2C_FIELD(sp134, f32 *, 0xC) = 1.0f;
        M2C_FIELD(sp134, s32 *, 4) = 0;
        M2C_FIELD(sp134, s32 *, 8) = 0;
        M2C_FIELD(sp128, M2C_UNK **, 0x5C) = &_vt$13CBaseModelObj;
        M2C_FIELD(sp128, f32 *, 0x50) = 1.0f;
        M2C_FIELD(sp128, s16 *, 0x54) = -1;
        M2C_FIELD(sp128, s8 *, 0x56) = 1;
        M2C_FIELD(sp128, s8 *, 0x57) = 1;
        M2C_FIELD(sp128, s8 *, 0x58) = 0;
        do {
            var_s1_5 -= 1;
            Unit__7CMatrix(var_s0_6);
            var_s0_6 += 0x40;
        } while (var_s1_5 != -1);
        var_s0_7 = 0;
        __Q213CBaseModelObj11SMotionInfo(sp128 + 0xE8);
        temp_s7 = sp128 + 0x108;
        __Q213CBaseModelObj11SMotionInfo(sp128 + 0xF8);
        M2C_FIELD(sp128, void ***, 0x114) = sp110;
        RotateX__7CMatrixf(sp128, g_fPI);
        M2C_FIELD(sp128, s32 *, 0x118) = 0;
        M2C_FIELD(sp128, s32 *, 0x11C) = 1;
        M2C_FIELD(sp128, s32 *, 0xE0) = 0;
loop_41:
        sp170 = var_s0_7 * 4;
        temp_v0_8 = M2C_FIELD(*M2C_FIELD(sp128, void ***, 0x114), s32 *, 0x10);
        var_s1_6 = temp_v0_8 - 1;
        temp_v0_9 = __builtin_vec_new(temp_v0_8 * 0xC0);
        var_s0_8 = temp_v0_9;
        if (var_s1_6 != -1) {
            do {
                var_s1_6 -= 1;
                Unit__7CMatrix(var_s0_8);
                Unit__7CMatrix(var_s0_8 + 0x40);
                Unit__7CMatrix(var_s0_8 + 0x80);
                var_s0_8 += 0xC0;
            } while (var_s1_6 != -1);
        }
        temp_s7[var_s0_7] = temp_v0_9;
        var_s0_7 += 1;
        if (*(temp_s7 + sp170) == 0) {
            exit(0);
        }
        if (var_s0_7 < 2) {
            goto loop_41;
        }
        temp_v0_10 = __builtin_vec_new(M2C_FIELD(*M2C_FIELD(sp128, void ***, 0x114), s32 *, 0x10) * 0x50);
        var_s0_9 = M2C_FIELD(*M2C_FIELD(sp128, void ***, 0x114), s32 *, 0x10) - 1;
        var_s1_7 = temp_v0_10;
        if (var_s0_9 != -1) {
            do {
                var_s0_9 -= 1;
                Unit__7CMatrix(var_s1_7);
                Unit__7CVector(var_s1_7 + 0x40);
                var_s1_7 += 0x50;
            } while (var_s0_9 != -1);
        }
        M2C_FIELD(sp128, M2C_UNK **, 0x110) = temp_v0_10;
        M2C_FIELD(sp128, M2C_UNK **, 0x5C) = &_vt$14CLightModelObj;
        var_s0_10 = 1;
        var_s1_8 = sp158;
        M2C_FIELD(sp128, s32 *, 0x130) = 0;
        M2C_FIELD(sp128, s32 *, 0x134) = 0;
        InitEnvelope__14CLightModelObj(sp128);
        M2C_FIELD(sp128, M2C_UNK **, 0x5C) = &_vt$9CModelObj;
        M2C_FIELD(sp144, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
        Unit__7CMatrix(sp144);
        M2C_FIELD(temp_s4, s32 *, 0x2D0) = 0;
        M2C_FIELD(sp150, f32 *, 0xC) = 1.0f;
        M2C_FIELD(sp150, s32 *, 4) = 0;
        M2C_FIELD(sp150, s32 *, 8) = 0;
        M2C_FIELD(sp144, M2C_UNK **, 0x5C) = &_vt$13CBaseModelObj;
        M2C_FIELD(sp144, f32 *, 0x50) = 1.0f;
        M2C_FIELD(sp144, s16 *, 0x54) = -1;
        M2C_FIELD(sp144, s8 *, 0x56) = 1;
        M2C_FIELD(sp144, s8 *, 0x57) = 1;
        M2C_FIELD(sp144, s8 *, 0x58) = 0;
        do {
            var_s0_10 -= 1;
            Unit__7CMatrix(var_s1_8);
            var_s1_8 += 0x40;
        } while (var_s0_10 != -1);
        var_s0_11 = 0;
        __Q213CBaseModelObj11SMotionInfo(sp144 + 0xE8);
        temp_s7_2 = sp144 + 0x108;
        __Q213CBaseModelObj11SMotionInfo(sp144 + 0xF8);
        M2C_FIELD(sp144, void ***, 0x114) = sp110;
        RotateX__7CMatrixf(sp144, g_fPI);
        M2C_FIELD(sp144, s32 *, 0x118) = 0;
        M2C_FIELD(sp144, s32 *, 0x11C) = 1;
        M2C_FIELD(sp144, s32 *, 0xE0) = 0;
loop_55:
        sp178 = var_s0_11 * 4;
        temp_v0_11 = M2C_FIELD(*M2C_FIELD(sp144, void ***, 0x114), s32 *, 0x10);
        var_s1_9 = temp_v0_11 - 1;
        temp_v0_12 = __builtin_vec_new(temp_v0_11 * 0xC0);
        var_s0_12 = temp_v0_12;
        if (var_s1_9 != -1) {
            do {
                var_s1_9 -= 1;
                Unit__7CMatrix(var_s0_12);
                Unit__7CMatrix(var_s0_12 + 0x40);
                Unit__7CMatrix(var_s0_12 + 0x80);
                var_s0_12 += 0xC0;
            } while (var_s1_9 != -1);
        }
        temp_s7_2[var_s0_11] = temp_v0_12;
        var_s0_11 += 1;
        if (*(temp_s7_2 + sp178) == 0) {
            exit(0);
        }
        if (var_s0_11 < 2) {
            goto loop_55;
        }
        temp_v0_13 = __builtin_vec_new(M2C_FIELD(*M2C_FIELD(sp144, void ***, 0x114), s32 *, 0x10) * 0x50);
        var_s0_13 = M2C_FIELD(*M2C_FIELD(sp144, void ***, 0x114), s32 *, 0x10) - 1;
        var_s1_10 = temp_v0_13;
        if (var_s0_13 != -1) {
            do {
                var_s0_13 -= 1;
                Unit__7CMatrix(var_s1_10);
                Unit__7CVector(var_s1_10 + 0x40);
                var_s1_10 += 0x50;
            } while (var_s0_13 != -1);
        }
        M2C_FIELD(sp144, M2C_UNK **, 0x110) = temp_v0_13;
        M2C_FIELD(sp144, s32 *, 0x130) = 0;
        M2C_FIELD(sp144, M2C_UNK **, 0x5C) = &_vt$14CLightModelObj;
        M2C_FIELD(sp144, s32 *, 0x134) = 0;
        InitEnvelope__14CLightModelObj(sp144);
        M2C_FIELD(temp_s4, s32 *, 0x3D0) = 0;
        M2C_FIELD(sp144, M2C_UNK **, 0x5C) = &_vt$9CModelObj;
        M2C_FIELD(sp128, s32 *, 0x11C) = 0;
        M2C_FIELD(sp128, s8 *, 0x56) = 0;
        M2C_FIELD(sp144, s32 *, 0x11C) = 0;
        M2C_FIELD(sp144, s8 *, 0x56) = 0;
        Unit__7CMatrix(sp128);
        Unit__7CMatrix(sp144);
        var_v1 = 3;
        var_v0 = sp168 + 0xC;
        do {
            *var_v0 = NULL;
            var_v1 -= 1;
            var_v0 -= 4;
        } while (var_v1 >= 0);
        M2C_FIELD(temp_s4, s32 *, 0x3E4) = 0;
        if (temp_s4 != NULL) {
            M2C_FIELD(temp_s4, s8 *, 0x56) = 0;
            M2C_FIELD(temp_s4, s32 *, 0x11C) = 0;
            *((M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_leaderArray) = temp_s4;
            *((M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) * 4) + &_13CSceneManager$m_objArray) = temp_s4;
            M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000) + 1);
            M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) = (s32) (M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) + 1);
            goto block_71;
        }
        Trace__FPCce((M2C_UNK *)0x3B3BA0);
        return;
    }
    *((M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_leaderArray) = 0;
    M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_leaderArray, s32 *, 0x4000) + 1);
block_71:
    temp_a5 = sp10C + 1;
    sp10C = temp_a5;
    sp17C += 4;
    if (temp_a5 >= 0x1C) {
        Trace__FPCce((M2C_UNK *)0x3B3BD8, 0x1C);
        var_s1_11 = 0;
        do {
            temp_s4_2 = (&_13CSceneManager$m_modelArray)[(var_s1_11 <= 6) ? 0x35 : 0x36];
            var_a1 = var_s1_11;
            if (temp_s4_2 != NULL) {
                temp_s0_5 = M2C_FIELD(temp_s4_2, void **, 4);
                sp12C = var_s1_11 + 1;
                var_s3_5 = 1;
                Trace__FPCce(&D_003b3c00, var_a1, (s32) M2C_FIELD(temp_s0_5, u16 *, 0xE), &D_003b3c00);
                temp_v0_14 = __builtin_new(0x150);
                temp_s1_4 = M2C_FIELD(temp_s0_5, u16 *, 0xE);
                M2C_FIELD(temp_v0_14, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
                var_s0_14 = temp_v0_14 + 0x60;
                Unit__7CMatrix(temp_v0_14);
                temp_v0_15 = temp_v0_14 + 0x40;
                M2C_FIELD(temp_v0_14, s32 *, 0x40) = 0;
                M2C_FIELD(temp_v0_15, f32 *, 0xC) = 1.0f;
                M2C_FIELD(temp_v0_15, s32 *, 4) = 0;
                M2C_FIELD(temp_v0_15, s32 *, 8) = 0;
                M2C_FIELD(temp_v0_14, u16 *, 0x54) = temp_s1_4;
                M2C_FIELD(temp_v0_14, s8 *, 0x57) = 1;
                M2C_FIELD(temp_v0_14, f32 *, 0x50) = 1.0f;
                M2C_FIELD(temp_v0_14, s8 *, 0x56) = 1;
                M2C_FIELD(temp_v0_14, s8 *, 0x58) = 0;
                M2C_FIELD(temp_v0_14, M2C_UNK **, 0x5C) = &_vt$13CBaseModelObj;
                do {
                    var_s3_5 -= 1;
                    Unit__7CMatrix(var_s0_14);
                    var_s0_14 += 0x40;
                } while (var_s3_5 != -1);
                var_s0_15 = 0;
                __Q213CBaseModelObj11SMotionInfo(temp_v0_14 + 0xE8);
                temp_s6 = temp_v0_14 + 0x108;
                sp148 = temp_v0_14 + 0x140;
                __Q213CBaseModelObj11SMotionInfo(temp_v0_14 + 0xF8);
                M2C_FIELD(temp_v0_14, M2C_UNK **, 0x114) = temp_s4_2;
                RotateX__7CMatrixf(temp_v0_14, g_fPI);
                M2C_FIELD(temp_v0_14, s32 *, 0x118) = 0;
                M2C_FIELD(temp_v0_14, s32 *, 0x11C) = 1;
                M2C_FIELD(temp_v0_14, s32 *, 0xE0) = 0;
                do {
                    temp_v0_16 = M2C_FIELD(*M2C_FIELD(temp_v0_14, M2C_UNK **, 0x114), s32 *, 0x10);
                    var_s1_12 = temp_v0_16 - 1;
                    temp_v0_17 = __builtin_vec_new(temp_v0_16 * 0xC0);
                    var_s0_16 = temp_v0_17;
                    if (var_s1_12 != -1) {
                        do {
                            var_s1_12 -= 1;
                            Unit__7CMatrix(var_s0_16);
                            Unit__7CMatrix(var_s0_16 + 0x40);
                            Unit__7CMatrix(var_s0_16 + 0x80);
                            var_s0_16 += 0xC0;
                        } while (var_s1_12 != -1);
                    }
                    temp_s6[var_s0_15] = temp_v0_17;
                    var_s0_15 += 1;
                    if (temp_s6[var_s0_15] == NULL) {
                        exit(0);
                    }
                } while (var_s0_15 < 2);
                temp_v0_18 = __builtin_vec_new(M2C_FIELD(*M2C_FIELD(temp_v0_14, M2C_UNK **, 0x114), s32 *, 0x10) * 0x50, 0x50);
                var_s1_13 = temp_v0_18;
                temp_v1_2 = M2C_FIELD(*M2C_FIELD(temp_v0_14, M2C_UNK **, 0x114), s32 *, 0x10);
                var_s0_17 = temp_v1_2 - 1;
                if (temp_v1_2 != 0) {
                    do {
                        var_s0_17 -= 1;
                        Unit__7CMatrix(var_s1_13);
                        Unit__7CVector(var_s1_13 + 0x40);
                        var_s1_13 += 0x50;
                    } while (var_s0_17 != -1);
                }
                M2C_FIELD(temp_v0_14, M2C_UNK **, 0x110) = temp_v0_18;
                M2C_FIELD(temp_v0_14, s32 *, 0x130) = 0;
                M2C_FIELD(temp_v0_14, s32 *, 0x134) = 0;
                M2C_FIELD(temp_v0_14, M2C_UNK **, 0x5C) = &_vt$14CLightModelObj;
                InitEnvelope__14CLightModelObj(temp_v0_14);
                M2C_FIELD(temp_v0_14, s32 *, 0x140) = 0;
                M2C_FIELD(sp148, s32 *, 4) = 0;
                M2C_FIELD(sp148, s32 *, 0xC) = 0;
                M2C_FIELD(sp148, s32 *, 8) = 0;
                M2C_FIELD(temp_v0_14, s8 *, 0x56) = 0;
                M2C_FIELD(temp_v0_14, M2C_UNK **, 0x5C) = &_vt$9CHorseObj;
                M2C_FIELD(temp_v0_14, s32 *, 0x11C) = 0;
                *((M2C_FIELD(&_10CBaseScene$m_horseArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_horseArray) = temp_v0_14;
                *((M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) * 4) + &_13CSceneManager$m_objArray) = temp_v0_14;
                var_a0 = M2C_FIELD(&_10CBaseScene$m_horseArray, s32 *, 0x4000) + 1;
                var_a1 = M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) + 1;
                M2C_FIELD(&_10CBaseScene$m_horseArray, s32 *, 0x4000) = var_a0;
                M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) = var_a1;
            } else {
                var_a0 = (s32) &_10CBaseScene$m_horseArray;
                sp12C = var_s1_11 + 1;
                *(s32 *)((M2C_FIELD(&_10CBaseScene$m_horseArray, s32 *, 0x4000) * 4) + (s32) &_10CBaseScene$m_horseArray) = 0;
                M2C_FIELD((s32) &_10CBaseScene$m_horseArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_horseArray, s32 *, 0x4000) + 1);
            }
            var_s1_11 = sp12C;
        } while (var_s1_11 < 0x21);
        temp_v0_19 = rand(var_a0, var_a1);
        temp_a0_2 = temp_v0_19 + 0xF;
        temp_v1_3 = temp_v0_19 > -1;
        sp11C = 0;
        temp_a0_3 = (s32) ((temp_v1_3 != 0) ? temp_v0_19 : temp_a0_2) >> 4;
        temp_v0_20 = temp_v0_19 - (temp_a0_3 * 0x10);
        sp114 = temp_v0_20;
        sp114 = ((temp_v0_20 ^ 4) == 0) ? (temp_v0_20 + 1) : sp114;
        sp118 = rand(temp_a0_3) % 15;
loop_90:
        if (M2C_FIELD(sp104, s32 *, 0xD0) != 0) {
            var_v0_2 = &(&_13CSceneManager$m_modelArray)[((sp11C & 1) ^ 1) + 0x1C];
            goto block_102;
        }
        if (sp118 > 0) {
            if (sp118 >= 6) {
                if (sp118 < 8) {
                    if (sp11C == 4) {
                        temp_v0_21 = rand(sp11C);
                        var_v0_2 = &(&_13CSceneManager$m_modelArray)[(temp_v0_21 - (((s32) (temp_v0_21 + (temp_v0_21 >> 0x1F)) >> 1) * 2)) + 0x1C];
                        goto block_102;
                    }
                    var_s3_6 = (&_13CSceneManager$m_modelArray)[(rand(sp11C) % 3) + 0x1C];
                } else {
                    goto block_100;
                }
            } else {
                var_v0_3 = 0x1E;
                if (sp11C == sp114) {
                    var_v1_2 = (M2C_UNK **)0x3A0000;
                } else {
                    goto block_100;
                }
                goto block_101;
            }
        } else {
block_100:
            var_v0_3 = (rand(sp11C) % 2) + 0x1C;
            var_v1_2 = &_13CSceneManager$m_modelArray;
block_101:
            var_v0_2 = &var_v1_2[var_v0_3];
block_102:
            var_s3_6 = *var_v0_2;
        }
        if (var_s3_6 != NULL) {
            temp_s1_5 = M2C_FIELD(var_s3_6, void **, 4);
            temp_v0_22 = __builtin_new(0x3F0);
            var_s0_18 = temp_v0_22 + 0x60;
            sp120 = M2C_FIELD(&_13CSceneManager$m_modelArray, void ***, 0x7C);
            M2C_FIELD(temp_v0_22, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
            temp_s2_2 = M2C_FIELD(temp_s1_5, u16 *, 0xE);
            Unit__7CMatrix(temp_v0_22);
            var_s1_14 = 1;
            temp_v0_23 = temp_v0_22 + 0x40;
            M2C_FIELD(temp_v0_22, s32 *, 0x40) = 0;
            M2C_FIELD(temp_v0_23, f32 *, 0xC) = 1.0f;
            M2C_FIELD(temp_v0_23, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_23, s32 *, 8) = 0;
            M2C_FIELD(temp_v0_22, u16 *, 0x54) = temp_s2_2;
            M2C_FIELD(temp_v0_22, M2C_UNK **, 0x5C) = &_vt$13CBaseModelObj;
            M2C_FIELD(temp_v0_22, f32 *, 0x50) = 1.0f;
            M2C_FIELD(temp_v0_22, s8 *, 0x56) = 1;
            M2C_FIELD(temp_v0_22, s8 *, 0x57) = 1;
            M2C_FIELD(temp_v0_22, s8 *, 0x58) = 0;
            do {
                var_s1_14 -= 1;
                Unit__7CMatrix(var_s0_18);
                var_s0_18 += 0x40;
            } while (var_s1_14 != -1);
            var_s0_19 = 0;
            __Q213CBaseModelObj11SMotionInfo(temp_v0_22 + 0xE8);
            temp_s8_2 = temp_v0_22 + 0x108;
            sp160 = temp_v0_22 + 0x140;
            __Q213CBaseModelObj11SMotionInfo(temp_v0_22 + 0xF8);
            sp164 = temp_v0_22 + 0x150;
            M2C_FIELD(temp_v0_22, M2C_UNK **, 0x114) = var_s3_6;
            sp16C = temp_v0_22 + 0x190;
            sp174 = temp_v0_22 + 0x1B0;
            sp130 = temp_v0_22 + 0x290;
            RotateX__7CMatrixf(temp_v0_22, g_fPI);
            sp13C = temp_v0_22 + 0x2D0;
            M2C_FIELD(temp_v0_22, s32 *, 0x11C) = 1;
            sp140 = temp_v0_22 + 0x2F0;
            M2C_FIELD(temp_v0_22, s32 *, 0x118) = 0;
            sp14C = temp_v0_22 + 0x3D4;
            M2C_FIELD(temp_v0_22, s32 *, 0xE0) = 0;
            do {
                temp_v0_24 = M2C_FIELD(*M2C_FIELD(temp_v0_22, M2C_UNK **, 0x114), s32 *, 0x10);
                var_s1_15 = temp_v0_24 - 1;
                temp_v0_25 = __builtin_vec_new(temp_v0_24 * 0xC0);
                var_s0_20 = temp_v0_25;
                if (var_s1_15 != -1) {
                    do {
                        var_s1_15 -= 1;
                        Unit__7CMatrix(var_s0_20);
                        Unit__7CMatrix(var_s0_20 + 0x40);
                        Unit__7CMatrix(var_s0_20 + 0x80);
                        var_s0_20 += 0xC0;
                    } while (var_s1_15 != -1);
                }
                temp_s8_2[var_s0_19] = temp_v0_25;
                var_s0_19 += 1;
                if (temp_s8_2[var_s0_19] == NULL) {
                    exit(0);
                }
            } while (var_s0_19 < 2);
            temp_v0_26 = __builtin_vec_new(M2C_FIELD(*M2C_FIELD(temp_v0_22, M2C_UNK **, 0x114), s32 *, 0x10) * 0x50);
            var_s0_21 = M2C_FIELD(*M2C_FIELD(temp_v0_22, M2C_UNK **, 0x114), s32 *, 0x10) - 1;
            var_s1_16 = temp_v0_26;
            if (var_s0_21 != -1) {
                do {
                    var_s0_21 -= 1;
                    Unit__7CMatrix(var_s1_16);
                    Unit__7CVector(var_s1_16 + 0x40);
                    var_s1_16 += 0x50;
                } while (var_s0_21 != -1);
            }
            M2C_FIELD(temp_v0_22, M2C_UNK **, 0x110) = temp_v0_26;
            M2C_FIELD(temp_v0_22, M2C_UNK **, 0x5C) = &_vt$14CLightModelObj;
            var_s1_17 = 1;
            var_s0_22 = sp174;
            M2C_FIELD(temp_v0_22, s32 *, 0x130) = 0;
            M2C_FIELD(temp_v0_22, s32 *, 0x134) = 0;
            InitEnvelope__14CLightModelObj(temp_v0_22);
            M2C_FIELD(temp_v0_22, s32 *, 0x140) = 0;
            M2C_FIELD(temp_v0_22, M2C_UNK **, 0x5C) = &_vt$9CHumanObj;
            M2C_FIELD(sp160, s32 *, 4) = 0;
            M2C_FIELD(sp160, s32 *, 0xC) = 0;
            M2C_FIELD(sp160, s32 *, 8) = 0;
            M2C_FIELD(sp164, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
            Unit__7CMatrix(sp164);
            M2C_FIELD(temp_v0_22, s32 *, 0x190) = 0;
            M2C_FIELD(sp16C, f32 *, 0xC) = 1.0f;
            M2C_FIELD(sp16C, s32 *, 4) = 0;
            M2C_FIELD(sp16C, s32 *, 8) = 0;
            M2C_FIELD(sp164, M2C_UNK **, 0x5C) = &_vt$13CBaseModelObj;
            M2C_FIELD(sp164, f32 *, 0x50) = 1.0f;
            M2C_FIELD(sp164, s16 *, 0x54) = -1;
            M2C_FIELD(sp164, s8 *, 0x56) = 1;
            M2C_FIELD(sp164, s8 *, 0x57) = 1;
            M2C_FIELD(sp164, s8 *, 0x58) = 0;
            do {
                var_s1_17 -= 1;
                Unit__7CMatrix(var_s0_22);
                var_s0_22 += 0x40;
            } while (var_s1_17 != -1);
            var_s0_23 = 0;
            __Q213CBaseModelObj11SMotionInfo(sp164 + 0xE8);
            temp_s7_3 = sp164 + 0x108;
            __Q213CBaseModelObj11SMotionInfo(sp164 + 0xF8);
            M2C_FIELD(sp164, void ***, 0x114) = sp120;
            RotateX__7CMatrixf(sp164, g_fPI);
            M2C_FIELD(sp164, s32 *, 0x118) = 0;
            M2C_FIELD(sp164, s32 *, 0x11C) = 1;
            M2C_FIELD(sp164, s32 *, 0xE0) = 0;
loop_119:
            sp154 = var_s0_23 * 4;
            temp_v0_27 = M2C_FIELD(*M2C_FIELD(sp164, void ***, 0x114), s32 *, 0x10);
            var_s1_18 = temp_v0_27 - 1;
            temp_v0_28 = __builtin_vec_new(temp_v0_27 * 0xC0);
            var_s0_24 = temp_v0_28;
            if (var_s1_18 != -1) {
                do {
                    var_s1_18 -= 1;
                    Unit__7CMatrix(var_s0_24);
                    Unit__7CMatrix(var_s0_24 + 0x40);
                    Unit__7CMatrix(var_s0_24 + 0x80);
                    var_s0_24 += 0xC0;
                } while (var_s1_18 != -1);
            }
            temp_s7_3[var_s0_23] = temp_v0_28;
            var_s0_23 += 1;
            if (*(temp_s7_3 + sp154) == 0) {
                exit(0);
            }
            if (var_s0_23 < 2) {
                goto loop_119;
            }
            temp_v0_29 = __builtin_vec_new(M2C_FIELD(*M2C_FIELD(sp164, void ***, 0x114), s32 *, 0x10) * 0x50);
            var_s0_25 = M2C_FIELD(*M2C_FIELD(sp164, void ***, 0x114), s32 *, 0x10) - 1;
            var_s1_19 = temp_v0_29;
            if (var_s0_25 != -1) {
                do {
                    var_s0_25 -= 1;
                    Unit__7CMatrix(var_s1_19);
                    Unit__7CVector(var_s1_19 + 0x40);
                    var_s1_19 += 0x50;
                } while (var_s0_25 != -1);
            }
            M2C_FIELD(sp164, M2C_UNK **, 0x110) = temp_v0_29;
            M2C_FIELD(sp164, M2C_UNK **, 0x5C) = &_vt$14CLightModelObj;
            var_s0_26 = 1;
            var_s1_20 = sp140;
            M2C_FIELD(sp164, s32 *, 0x130) = 0;
            M2C_FIELD(sp164, s32 *, 0x134) = 0;
            InitEnvelope__14CLightModelObj(sp164);
            M2C_FIELD(sp164, M2C_UNK **, 0x5C) = &_vt$9CModelObj;
            M2C_FIELD(sp130, M2C_UNK **, 0x5C) = &_vt$8CBaseObj;
            Unit__7CMatrix(sp130);
            M2C_FIELD(temp_v0_22, s32 *, 0x2D0) = 0;
            M2C_FIELD(sp13C, f32 *, 0xC) = 1.0f;
            M2C_FIELD(sp13C, s32 *, 4) = 0;
            M2C_FIELD(sp13C, s32 *, 8) = 0;
            M2C_FIELD(sp130, M2C_UNK **, 0x5C) = &_vt$13CBaseModelObj;
            M2C_FIELD(sp130, f32 *, 0x50) = 1.0f;
            M2C_FIELD(sp130, s16 *, 0x54) = -1;
            M2C_FIELD(sp130, s8 *, 0x56) = 1;
            M2C_FIELD(sp130, s8 *, 0x57) = 1;
            M2C_FIELD(sp130, s8 *, 0x58) = 0;
            do {
                var_s0_26 -= 1;
                Unit__7CMatrix(var_s1_20);
                var_s1_20 += 0x40;
            } while (var_s0_26 != -1);
            var_s0_27 = 0;
            __Q213CBaseModelObj11SMotionInfo(sp130 + 0xE8);
            temp_s7_4 = sp130 + 0x108;
            __Q213CBaseModelObj11SMotionInfo(sp130 + 0xF8);
            M2C_FIELD(sp130, void ***, 0x114) = sp120;
            RotateX__7CMatrixf(sp130, g_fPI);
            M2C_FIELD(sp130, s32 *, 0x118) = 0;
            M2C_FIELD(sp130, s32 *, 0x11C) = 1;
            M2C_FIELD(sp130, s32 *, 0xE0) = 0;
loop_133:
            sp15C = var_s0_27 * 4;
            temp_v0_30 = M2C_FIELD(*M2C_FIELD(sp130, void ***, 0x114), s32 *, 0x10);
            var_s1_21 = temp_v0_30 - 1;
            temp_v0_31 = __builtin_vec_new(temp_v0_30 * 0xC0);
            var_s0_28 = temp_v0_31;
            if (var_s1_21 != -1) {
                do {
                    var_s1_21 -= 1;
                    Unit__7CMatrix(var_s0_28);
                    Unit__7CMatrix(var_s0_28 + 0x40);
                    Unit__7CMatrix(var_s0_28 + 0x80);
                    var_s0_28 += 0xC0;
                } while (var_s1_21 != -1);
            }
            temp_s7_4[var_s0_27] = temp_v0_31;
            var_s0_27 += 1;
            if (*(temp_s7_4 + sp15C) == 0) {
                exit(0);
            }
            if (var_s0_27 < 2) {
                goto loop_133;
            }
            temp_v0_32 = __builtin_vec_new(M2C_FIELD(*M2C_FIELD(sp130, void ***, 0x114), s32 *, 0x10) * 0x50);
            var_s0_29 = M2C_FIELD(*M2C_FIELD(sp130, void ***, 0x114), s32 *, 0x10) - 1;
            var_s1_22 = temp_v0_32;
            if (var_s0_29 != -1) {
                do {
                    var_s0_29 -= 1;
                    Unit__7CMatrix(var_s1_22);
                    Unit__7CVector(var_s1_22 + 0x40);
                    var_s1_22 += 0x50;
                } while (var_s0_29 != -1);
            }
            M2C_FIELD(sp130, M2C_UNK **, 0x110) = temp_v0_32;
            M2C_FIELD(sp130, s32 *, 0x130) = 0;
            M2C_FIELD(sp130, M2C_UNK **, 0x5C) = &_vt$14CLightModelObj;
            M2C_FIELD(sp130, s32 *, 0x134) = 0;
            InitEnvelope__14CLightModelObj(sp130);
            M2C_FIELD(temp_v0_22, s32 *, 0x3D0) = 0;
            M2C_FIELD(sp130, M2C_UNK **, 0x5C) = &_vt$9CModelObj;
            M2C_FIELD(sp164, s32 *, 0x11C) = 0;
            M2C_FIELD(sp164, s8 *, 0x56) = 0;
            M2C_FIELD(sp130, s32 *, 0x11C) = 0;
            M2C_FIELD(sp130, s8 *, 0x56) = 0;
            Unit__7CMatrix(sp164);
            Unit__7CMatrix(sp130);
            var_v1_3 = 3;
            var_v0_4 = sp14C + 0xC;
            do {
                *var_v0_4 = NULL;
                var_v1_3 -= 1;
                var_v0_4 -= 4;
            } while (var_v1_3 >= 0);
            M2C_FIELD(temp_v0_22, s32 *, 0x3E4) = 0;
            if (temp_v0_22 != NULL) {
                M2C_FIELD(temp_v0_22, s8 *, 0x56) = 0;
                M2C_FIELD(temp_v0_22, s32 *, 0x11C) = 0;
                *((M2C_FIELD(&_10CBaseScene$m_soldierArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_soldierArray) = temp_v0_22;
                *((M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) * 4) + &_13CSceneManager$m_objArray) = temp_v0_22;
                M2C_FIELD(&_10CBaseScene$m_soldierArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_soldierArray, s32 *, 0x4000) + 1);
                M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) = (s32) (M2C_FIELD(&_13CSceneManager$m_objArray, s32 *, 0x800) + 1);
                goto block_149;
            }
            Trace__FPCce((M2C_UNK *)0x3B3C18);
            return;
        }
        temp_v1_4 = M2C_FIELD((void *)0x38C0D0, s32 *, 0x4000);
        *(s32 *)(s32 *)(0x38C0D0 + (temp_v1_4 * 4)) = 0;
        M2C_FIELD((void *)0x38C0D0, s32 *, 0x4000) = (s32) (temp_v1_4 + 1);
block_149:
        temp_a5_2 = sp11C + 1;
        sp11C = temp_a5_2;
        if (temp_a5_2 >= 0x10) {
            Trace__FPCce((M2C_UNK *)0x3B3C50, 0x10);
            temp_s2_3 = &s_clothDefs + 8;
            temp_v0_33 = __14CEulerClothObjRC10CClothDataPC13CBaseModelObjRC15SEulerClothDefs(__builtin_new(0x10100), sp108, NULL, temp_s2_3);
            *((M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_clothArray) = temp_v0_33;
            var_s5_3 = temp_s2_3 + 0x54;
            M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) + 1);
            var_s3_7 = temp_s2_3 + 0x4C;
            spF0 = M2C_FIELD(&s_flagDefs, f32 *, 0x10);
            spF4 = M2C_FIELD(&s_flagDefs, f32 *, 0x14);
            spF8 = M2C_FIELD(&s_flagDefs, f32 *, 0x18);
            spFC = 0;
            SetWind__14CEulerClothObjRC7CVector(temp_v0_33, &spF0);
            M2C_FIELD(temp_v0_33, s8 *, 0x56) = 0;
            Activate__9CClothObjb(temp_v0_33, 0);
            RotateX__8CBaseObjf(temp_v0_33, M2C_FIELD(&s_flagDefs, f32 *, 0x1C));
            RotateY__8CBaseObjf(temp_v0_33, M2C_FIELD(&s_flagDefs, f32 *, 0x20));
            RotateZ__8CBaseObjf(temp_v0_33, M2C_FIELD(&s_flagDefs, f32 *, 0x24));
            temp_v1_5 = temp_v0_33 + 0x40;
            M2C_FIELD(temp_v0_33, f32 *, 0x40) = (f32) M2C_FIELD(&s_flagDefs, f32 *, 0x28);
            M2C_FIELD(temp_v1_5, f32 *, 8) = (f32) M2C_FIELD(&s_flagDefs, f32 *, 0x30);
            M2C_FIELD(temp_v1_5, f32 *, 4) = (f32) M2C_FIELD(&s_flagDefs, f32 *, 0x2C);
            do {
                temp_v0_34 = M2C_FIELD(var_s3_7, s32 *, 4);
                if (((&bUseModel)[temp_v0_34] != 0) && (temp_s0_6 = M2C_FIELD(var_s3_7, s32 *, 0), ((temp_s0_6 < 0x17) != 0))) {
                    temp_s1_6 = (temp_v0_34 * 4) + &_10CBaseScene$m_leaderArray;
                    temp_s0_7 = (temp_s0_6 * 4) + &_10CBaseScene$m_clothDataArray;
                    temp_s2_4 = __14CEulerClothObjRC10CClothDataPC13CBaseModelObjRC15SEulerClothDefs(__builtin_new(0x10100), *temp_s0_7, *temp_s1_6, var_s5_3);
                    SetTextureID__10CClothDataUi(*temp_s0_7, M2C_FIELD(*temp_s1_6, s16 *, 0x54));
                    *((M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_clothArray) = temp_s2_4;
                    M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) + 1);
                    AttachCloth__9CHumanObjP9CClothObj(*temp_s1_6, temp_s2_4);
                } else {
                    *((M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) * 4) + &_10CBaseScene$m_clothArray) = 0;
                    M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) = (s32) (M2C_FIELD(&_10CBaseScene$m_clothArray, s32 *, 0x4000) + 1);
                }
                var_s3_7 += 0x54;
                var_s5_3 += 0x54;
            } while ((s32) var_s3_7 < (s32) (temp_s2_3 + 0x784));
            Trace__FPCce((M2C_UNK *)0x3B3C78, 0x17);
            var_s2_5 = 1;
            CreateStage__2SRv();
            Trace__FPCce((M2C_UNK *)0x3B3CA0);
            temp_s6_2 = _13CSceneManager$m_pSpriteManager;
            temp_v0_35 = *M2C_FIELD(_13CSceneManager$m_pTexManager, void ***, 4);
            temp_s4_3 = M2C_FIELD(temp_v0_35, s16 *, 0xA);
            temp_s3 = M2C_FIELD(temp_v0_35, s16 *, 8);
            temp_v0_36 = __builtin_new(0x100);
            var_s0_30 = temp_v0_36;
            do {
                var_s2_5 -= 1;
                __Q27CSprite13SSpritePacket(var_s0_30);
                var_s0_30 += 0x70;
            } while (var_s2_5 != -1);
            M2C_FIELD(temp_v0_36, s32 *, 0xF4) = 0;
            M2C_FIELD(temp_v0_36, s32 *, 0xF0) = 4;
            temp_s2_5 = temp_s6_2 + 0x400C;
            M2C_FIELD(temp_v0_36, f32 *, 0xE8) = 640.0f;
            var_a0_2 = 0;
            M2C_FIELD(temp_v0_36, s32 *, 0xF8) = 1;
            M2C_FIELD(temp_v0_36, f32 *, 0xEC) = 224.0f;
            M2C_FIELD(temp_v0_36, f32 *, 0xE4) = (f32) (0.0f + (f32) M2C_FIELD(g_pDisplayInfo, s32 *, 0xC));
            M2C_FIELD(temp_v0_36, f32 *, 0xE0) = (f32) (0.0f + (f32) M2C_FIELD(g_pDisplayInfo, s32 *, 8));
            do {
                var_a2_2 = 3;
                temp_v0_37 = (var_a0_2 * 0x70) + temp_v0_36;
                temp_v1_6 = var_a0_2 * 0x70;
                M2C_FIELD(temp_v0_37, s32 *, 0x44) = (s32) (temp_s4_3 * 0x10);
                M2C_FIELD(temp_v0_37, s32 *, 0x10) = 0;
                var_a0_3 = &spF0;
                M2C_FIELD(temp_v0_37, s32 *, 0x14) = 0;
                M2C_FIELD(temp_v0_37, s32 *, 0x40) = (s32) (temp_s3 * 0x10);
                var_a1_2 = temp_v1_6 + (temp_v0_36 + 0x20);
                temp_a4 = M2C_UNALIGNED32(M2C_FIELD(&D_003bc890, M2C_UNK *, 0));
                spF0 = temp_a4;
                var_v1_4 = temp_v1_6 + (temp_v0_36 + 0x50);
loop_160:
                var_a2_2 -= 1;
                *var_a1_2 = (s32) *var_a0_3;
                var_a1_2 += 4;
                temp_v0_38 = *var_a0_3;
                var_a0_3 += 1;
                *var_v1_4 = (s32) temp_v0_38;
                var_v1_4 += 4;
                if (var_a2_2 >= 0) {
                    goto loop_160;
                }
                MakePacket__7CSprite(temp_v0_36, var_a1_2, var_a2_2, &D_003bc890, temp_a4);
                ChangeActiveBuff__7CSprite(temp_v0_36);
                var_a0_2 += 1;
            } while (var_a0_2 < 2);
            temp_a1_2 = M2C_FIELD(temp_s2_5, s32 *, 0x4000);
            temp_a1_3 = temp_a1_2 + 1;
            *(temp_s2_5 + (temp_a1_2 * 4)) = temp_v0_36;
            M2C_FIELD(temp_s2_5, s32 *, 0x4000) = temp_a1_3;
            M2C_FIELD(M2C_FIELD(_13CSceneManager$m_pSpriteManager, void **, 0x400C), s32 *, 0xF8) = 0;
            Trace__FPCce(&D_003b3cc8, temp_a1_3, (s32) _13CSceneManager$m_pSpriteManager);
            Trace__FPCce((M2C_UNK *)0x3B3CF0);
            if (M2C_FIELD(&_13CSceneManager$m_modelArray, s32 *, 0x78) != 0) {
                FixTexture__15CTextureManageri(_13CSceneManager$m_pTexManager, *(sp + (MODEL2FTX_TABLE[0x1E] * 4)));
                FlushCache(0);
                sceGsSyncPath(0, 0);
            }
            if (M2C_FIELD(&_13CSceneManager$m_modelArray, s32 *, 0x70) != 0) {
                FixTexture__15CTextureManageri(_13CSceneManager$m_pTexManager, *(sp + (MODEL2FTX_TABLE[0x1C] * 4)));
                FlushCache(0);
                sceGsSyncPath(0, 0);
            }
            if (M2C_FIELD(&_13CSceneManager$m_modelArray, s32 *, 0x74) != 0) {
                FixTexture__15CTextureManageri(_13CSceneManager$m_pTexManager, *(sp + (MODEL2FTX_TABLE[0x1D] * 4)), MODEL2FTX_TABLE);
                FlushCache(0);
                sceGsSyncPath(0, 0);
            }
            var_s1_23 = 0x15;
            FlushCache(0);
            sceGsSyncPath(0, 0);
            var_s0_31 = &MODEL2FTX_TABLE[0x1F];
            var_v1_5 = MODEL2FTX_TABLE[0x1F];
loop_169:
            var_s1_23 -= 1;
            var_s0_31 += 4;
            FixTexture__15CTextureManageri(_13CSceneManager$m_pTexManager, *(sp + (var_v1_5 * 4)));
            FlushCache(0);
            sceGsSyncPath(0, 0);
            if (var_s1_23 >= 0) {
                var_v1_5 = *var_s0_31;
                goto loop_169;
            }
            DisableIntc(2);
            RemoveIntcHandler(2, sp100);
            EnableIntc(2);
            return;
        }
        goto loop_90;
    }
    goto loop_25;
}
