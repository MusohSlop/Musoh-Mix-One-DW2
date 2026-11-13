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
M2C_UNK FreeResultModel();                          /* extern */
M2C_UNK GOVER_Main();                               /* extern */
s32 GameMain();                              /* extern */
M2C_UNK InitResultModel();                          /* extern */
M2C_UNK InitSound();            /* extern */
M2C_UNK LoadBankSet();                       /* extern */
M2C_UNK MusouLoadPLoad();                    /* extern */
s32 STGTL_Main();                                 /* extern */
M2C_UNK army_rand_set();                            /* extern */
s32 g_Briefing();                            /* extern */
s32 g_StageClear(); /* extern */
M2C_UNK init_start_player_data();             /* extern */
M2C_UNK kSndWrapBGMplay();          /* extern */
M2C_UNK kSndWrapBGMstop();                          /* extern */
M2C_UNK kSndWrapFlush();                     /* extern */
M2C_UNK release_briefing_stage();                   /* extern */
extern s32 gGameMode;
extern s8 gstatus[];
extern s8 maindata[];

s32 free_mode_flow(void) {
    s32 temp_a3;
    s32 temp_a4;
    s32 temp_hi;
    s32 temp_lo1;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;

    var_s2 = 0;
    M2C_FIELD(maindata, u8 *, 0x3E92) = (u8) M2C_FIELD(gstatus, u8 *, 0x20);
    M2C_FIELD(maindata, s8 *, 0x3E93) = 0;
    init_start_player_data(M2C_FIELD(maindata, u8 *, 0x3E90), M2C_FIELD(gstatus, u8 *, 0x20));
    army_rand_set();
    gGameMode = 0;
    if (STGTL_Main(M2C_FIELD(maindata, u8 *, 0x3E91)) != 0) {
        InitSound(M2C_FIELD(maindata, u8 *, 0x3E91), 0, 1);
        LoadBankSet(1);
        if (g_Briefing(0) != 0) {
            var_s2 = GameMain(0);
            if (!(gGameMode & 0x200)) {
                var_s1 = 1;
                InitResultModel();
                kSndWrapBGMplay(0x11, -1);
                if (g_StageClear(0) != 0) {
                    if (gGameMode & 0x60) {
                        var_s1 = 2;
                    } else if ((g_StageClear(1) != 0) && (g_StageClear(2) != 0)) {
                        temp_lo = (s32) M2C_FIELD(maindata, s32 *, 0x3E64) / 60;
                        temp_lo_2 = temp_lo / 60;
                        temp_hi = temp_lo_2 % 60;
                        temp_lo1 = (s32) (((s32) M2C_FIELD(maindata, s32 *, 0x3E64) % 60) * 0x64) / 60;
                        M2C_FIELD(maindata, s32 *, 0x3E84) = temp_lo1;
                        M2C_FIELD(maindata, s32 *, 0x3E80) = (s32) (temp_lo % 60);
                        M2C_FIELD(maindata, s32 *, 0x3E7C) = temp_hi;
                        temp_v0 = M2C_FIELD(maindata, s32 *, 0x3DE4) + M2C_FIELD(maindata, s32 *, 0x3DE0);
                        temp_a3 = temp_v0 > 0x1869F;
                        temp_a4 = (temp_a3 == 0) ? temp_v0 : 0x1869F;
                        M2C_FIELD(maindata, s32 *, 0x3DE4) = temp_a4;
                        var_s1 = (g_StageClear(3, temp_lo_2, temp_lo1, temp_a3, temp_a4, 0x3C, 0x3C, temp_hi) != 0) ? 2 : 1;
                    }
                }
                FreeResultModel();
                kSndWrapBGMstop();
                kSndWrapFlush(1);
                if (var_s1 == 2) {
                    GOVER_Main();
                }
            } else {
                var_s1 = 1;
            }
        } else {
            var_s1 = 1;
            InitSound(0U, 0, 0);
            LoadBankSet(0);
        }
        release_briefing_stage();
    } else {
        var_s1 = 1;
    }
    if (var_s1 == 1) {
        MusouLoadPLoad(1);
    }
    return var_s2;
}
