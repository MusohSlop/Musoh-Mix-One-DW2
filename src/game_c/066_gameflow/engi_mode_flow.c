#include "066_gameflow.h"

extern unsigned char char_homeland[];
extern unsigned char flow_stage_data[][5][2];
extern int load_start_player_data(int *times);
extern void game_flow_movie_play(int stage);
extern void engi_time_calc(void);
extern void ending_main(void);

int engi_mode_flow(int load)
{
    int result = 0;
    int next = 0;
    int i;

    maindata.difficulty = gstatus.difficulty;
    maindata.total_csec = 0;
    maindata.total_sec = 0;
    maindata.total_min = 0;
    if (load) {
        maindata.army = load_start_player_data(&maindata.total_min);
    } else {
        init_start_player_data(maindata.player);
        maindata.army = char_homeland[maindata.player];
    }
    for (i = maindata.flag3e93; i < 5; i++) {
        army_rand_set();
        gGameMode = 0;
        maindata.stage = flow_stage_data[maindata.army][maindata.flag3e93][0];
        maindata.sub_stage = flow_stage_data[maindata.army][maindata.flag3e93][1];
        if (!STGTL_Main(maindata.stage)) {
            next = 1;
            break;
        }
        game_flow_movie_play(maindata.stage);
        InitSound(maindata.stage, 0, 1);
        LoadBankSet(1);
        if (g_Briefing(0)) {
            result = GameMain();
            if (!(gGameMode & 0x200)) {
                next = 1;
                InitResultModel();
                kSndWrapBGMplay(0x11, -1);
                if (g_StageClear(0)) {
                    if (gGameMode & 0x60) {
                        next = 2;
                    } else if (g_StageClear(1) && g_StageClear(2)) {
                        int score;

                        engi_time_calc();
                        score = maindata.score + maindata.score_add;
                        maindata.bonus_total += maindata.stage_bonus;
                        maindata.score = score > 99999 ? 99999 : score;
                        if (g_StageClear(3)) {
                            int count = maindata.flag3e93;
                            int last_stage = 4;

                            next = 0;
                            if (count == last_stage)
                                next = (gGameMode & 0x80) ? 3 : 0;
                            maindata.flag3e93 = count + 1;
                        }
                    }
                }
                FreeResultModel();
                kSndWrapBGMstop();
                kSndWrapFlush(1);
                if (next == 2)
                    GOVER_Main();
                else if (next == 3)
                    ending_main();
            } else {
                next = 1;
            }
        } else {
            next = 1;
            InitSound(0, 0, 0);
            LoadBankSet(0);
        }
        release_briefing_stage();
        if (next)
            break;
    }
    if (next == 1)
        MusouLoadPLoad(1);
    else
        MusouLoadPLoad(2);
    return result;
}
