#include "066_gameflow.h"

int free_mode_flow(void)
{
    int result = 0;
    int next;

    maindata.difficulty = gstatus.difficulty;
    maindata.flag3e93 = 0;
#if DW2_REGION >= DW2_REGION_US
    if (maindata.resume) {
        GameFlowMainData *saved = &gstatus2.free.maindata;

        maindata = *saved;
        maindata.resume = 1;
    } else {
        init_start_player_data(maindata.player);
        army_rand_set();
    }
#else
    init_start_player_data(maindata.player);
    army_rand_set();
#endif
    gGameMode = 0;
    if (STGTL_Main(maindata.stage)) {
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
                        int frames = maindata.engi_frames;
                        int secs, score;

                        maindata.csec = GAMEFLOW_CSEC(frames);
                        secs = frames / GAMEFLOW_FPS;
                        maindata.sec = secs % 60;
#if DW2_REGION >= DW2_REGION_US
                        maindata.min = secs / 60;
#else
                        maindata.min = secs / 60 % 60;
#endif
                        score = maindata.score + maindata.score_add;
                        maindata.score = score > 99999 ? 99999 : score;
                        next = g_StageClear(3) ? 2 : 1;
                    }
                }
                FreeResultModel();
                kSndWrapBGMstop();
                kSndWrapFlush(1);
                if (next == 2)
                    GOVER_Main();
            } else {
                next = 1;
            }
        } else {
            next = 1;
            InitSound(0, 0, 0);
            LoadBankSet(0);
        }
        release_briefing_stage();
    } else {
        next = 1;
    }
    if (next == 1)
        MusouLoadPLoad(1);
    return result;
}
