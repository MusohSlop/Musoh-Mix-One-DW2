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
s32 STGTL_Main();                            /* extern */
M2C_UNK army_rand_set();                            /* extern */
M2C_UNK ending_main();                              /* extern */
M2C_UNK engi_time_calc();                           /* extern */
s32 g_Briefing();                            /* extern */
s32 g_StageClear();           /* extern */
M2C_UNK game_flow_movie_play();                   /* extern */
M2C_UNK init_start_player_data();             /* extern */
M2C_UNK kSndWrapBGMplay();          /* extern */
M2C_UNK kSndWrapBGMstop();                          /* extern */
M2C_UNK kSndWrapFlush();                     /* extern */
s32 load_start_player_data();             /* extern */
M2C_UNK release_briefing_stage();                   /* extern */
extern s8 char_homeland[];
extern s8 flow_stage_data[];
extern s32 gGameMode;
extern s8 gstatus[];
extern s8 maindata[];

s32 engi_mode_flow(s32 arg0) {
    s32 temp_a1;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a3;
    s32 var_s1;
    s32 var_s6;
    u8 temp_a0;
    u8 temp_a1_2;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 var_s2;
    void *temp_v1;

    var_s6 = 0;
    var_s1 = 0;
    M2C_FIELD(maindata, u8 *, 0x3E92) = (u8) M2C_FIELD(gstatus, u8 *, 0x20);
    M2C_FIELD(maindata, s32 *, 0x3E78) = 0;
    M2C_FIELD(maindata, s32 *, 0x3E74) = 0;
    M2C_FIELD(maindata, s32 *, 0x3E70) = 0;
    if (arg0 != 0) {
        M2C_FIELD(maindata, s32 *, 0x3E88) = load_start_player_data(maindata + 0x3E70, M2C_FIELD(gstatus, u8 *, 0x20));
    } else {
        init_start_player_data(M2C_FIELD(maindata, u8 *, 0x3E90), M2C_FIELD(gstatus, u8 *, 0x20));
        M2C_FIELD(maindata, s32 *, 0x3E88) = (s32) *(M2C_FIELD(maindata, u8 *, 0x3E90) + char_homeland);
    }
    temp_v1 = maindata - 0x7890;
    var_s2 = M2C_FIELD(temp_v1, u8 *, 0x3E93);
    if ((s32) var_s2 < 5) {
loop_5:
        army_rand_set();
        temp_v1_2 = M2C_FIELD(temp_v1, u8 *, 0x3E93);
        temp_a1 = M2C_FIELD(temp_v1, s32 *, 0x3E88) * 0xA;
        gGameMode = 0;
        temp_a0 = *((temp_v1_2 * 2) + temp_a1 + flow_stage_data);
        temp_a1_2 = *((temp_v1_2 * 2) + temp_a1 + (flow_stage_data + 1));
        M2C_FIELD(temp_v1, u8 *, 0x3E91) = temp_a0;
        M2C_FIELD(temp_v1, s32 *, 0x3E98) = (s32) temp_a1_2;
        if (STGTL_Main(temp_a0 & 0xFF, temp_a1_2) == 0) {
            var_s1 = 1;
        } else {
            game_flow_movie_play(M2C_FIELD(temp_v1, u8 *, 0x3E91));
            InitSound(M2C_FIELD(temp_v1, u8 *, 0x3E91), 0, 1);
            LoadBankSet(1);
            if (g_Briefing(0) != 0) {
                var_s6 = GameMain(0);
                if (!(gGameMode & 0x200)) {
                    var_s1 = 1;
                    InitResultModel();
                    kSndWrapBGMplay(0x11, -1);
                    if (g_StageClear(0) != 0) {
                        if (gGameMode & 0x60) {
                            var_s1 = 2;
                        } else if ((g_StageClear(1) != 0) && (g_StageClear(2) != 0)) {
                            engi_time_calc();
                            temp_a2 = M2C_FIELD(temp_v1, s32 *, 0x3DE4) + M2C_FIELD(temp_v1, s32 *, 0x3DE0);
                            temp_a1_3 = temp_a2 > 0x1869F;
                            temp_a3 = (temp_a1_3 == 0) ? temp_a2 : 0x1869F;
                            M2C_FIELD(temp_v1, s32 *, 0x3E08) = (s32) (M2C_FIELD(temp_v1, s32 *, 0x3E08) + M2C_FIELD(temp_v1, s32 *, 0x3DCC));
                            M2C_FIELD(temp_v1, s32 *, 0x3DE4) = temp_a3;
                            if (g_StageClear(3, temp_a1_3, temp_a2, temp_a3) != 0) {
                                temp_v1_3 = M2C_FIELD(temp_v1, u8 *, 0x3E93);
                                var_s1 = 0;
                                if (temp_v1_3 == 4) {
                                    var_s1 = !(gGameMode & 0x80) ? 0 : 3;
                                }
                                M2C_FIELD(temp_v1, u8 *, 0x3E93) = (u8) (temp_v1_3 + 1);
                            }
                        }
                    }
                    FreeResultModel();
                    kSndWrapBGMstop();
                    kSndWrapFlush(1);
                    if (var_s1 == 2) {
                        GOVER_Main();
                    } else if (var_s1 == 3) {
                        ending_main();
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
            var_s2 += 1;
            if (var_s1 == 0) {
                if ((s32) var_s2 >= 5) {

                } else {
                    goto loop_5;
                }
            }
        }
    }
    if (var_s1 == 1) {
        MusouLoadPLoad(1);
    } else {
        MusouLoadPLoad(2);
    }
    return var_s6;
}
