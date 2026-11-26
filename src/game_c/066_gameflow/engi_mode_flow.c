#include "066_gameflow.h"

enum { CHARACTER_COUNT = 28, CAMPAIGN_FACTIONS = 3, CAMPAIGN_STAGES = 5 };
enum { CAMPAIGN_ADVANCE, CAMPAIGN_ABORT, CAMPAIGN_GAME_OVER, CAMPAIGN_ENDING };
enum {
    GAME_PLAYER_DEAD = 0x20,
    GAME_SCENARIO_LOST = 0x40,
    GAME_SCENARIO_CLEARED = 0x80,
    GAME_SOFT_RESET = 0x200
};

typedef struct CampaignStage {
    unsigned char stage, sub_stage;
} CampaignStage;

extern unsigned char char_homeland[CHARACTER_COUNT];
extern CampaignStage flow_stage_data[CAMPAIGN_FACTIONS][CAMPAIGN_STAGES];
extern int load_start_player_data(int *clock);
extern void game_flow_movie_play(int stage);
extern void engi_time_calc(void);
extern void ending_main(void);

int engi_mode_flow(int load)
{
    int result = 0;
    int next = CAMPAIGN_ADVANCE;
    int i;

    maindata.difficulty = gstatus.difficulty;
    maindata.total_csec = 0;
    maindata.total_sec = 0;
    maindata.total_min = 0;
    if (load) {
#if DW2_REGION >= DW2_REGION_US
        if (maindata.resume) {
            GameFlowMainData *saved = &gstatus2.musou.maindata;

            maindata = *saved;
            maindata.resume = 1;
        } else
#endif
        /* Restores three consecutive words for minutes, seconds, and centiseconds. */
        maindata.army = load_start_player_data(&maindata.total_min);
    } else {
        init_start_player_data(maindata.player);
        maindata.army = char_homeland[maindata.player];
    }
    for (i = maindata.flag3e93; i < CAMPAIGN_STAGES; i++) {
        army_rand_set();
        gGameMode = 0;
        maindata.stage = flow_stage_data[maindata.army][maindata.flag3e93].stage;
        maindata.sub_stage = flow_stage_data[maindata.army][maindata.flag3e93].sub_stage;
        if (!STGTL_Main(maindata.stage))
            goto abort_stage;
#if DW2_REGION >= DW2_REGION_US
        if (!maindata.resume)
#endif
        game_flow_movie_play(maindata.stage);
        InitSound(maindata.stage, 0, 1);
        LoadBankSet(1);
        if (g_Briefing(0)) {
            result = GameMain();
            if (!(gGameMode & GAME_SOFT_RESET)) {
                next = CAMPAIGN_ABORT;
                InitResultModel();
                kSndWrapBGMplay(0x11, -1);
                if (g_StageClear(0)) {
                    if (gGameMode & (GAME_PLAYER_DEAD | GAME_SCENARIO_LOST)) {
                        next = CAMPAIGN_GAME_OVER;
                    } else if (g_StageClear(1) && g_StageClear(2)) {
                        int score;

                        engi_time_calc();
                        score = maindata.score + maindata.score_add;
                        /* Accumulate the player's stage KO count for campaign records. */
                        maindata.bonus_total += maindata.stage_bonus;
                        maindata.score = score > 99999 ? 99999 : score;
                        if (g_StageClear(3)) {
                            int count = maindata.flag3e93;
#if DW2_REGION >= DW2_REGION_US

                            next = CAMPAIGN_ADVANCE;
                            if (count == CAMPAIGN_STAGES - 1)
#else
                            int last_stage = CAMPAIGN_STAGES - 1;

                            next = CAMPAIGN_ADVANCE;
                            if (count == last_stage)
#endif
                                next = (gGameMode & GAME_SCENARIO_CLEARED) ? CAMPAIGN_ENDING : CAMPAIGN_ADVANCE;
                            maindata.flag3e93 = count + 1;
                        }
                    }
                }
                FreeResultModel();
                kSndWrapBGMstop();
                kSndWrapFlush(1);
                if (next == CAMPAIGN_GAME_OVER)
                    GOVER_Main();
                else if (next == CAMPAIGN_ENDING)
                    ending_main();
            } else {
                next = CAMPAIGN_ABORT;
            }
        } else {
            next = CAMPAIGN_ABORT;
            InitSound(0, 0, 0);
            LoadBankSet(0);
        }
        release_briefing_stage();
        if (next)
            break;
#if DW2_REGION >= DW2_REGION_US
        maindata.resume = 0;
#endif
    }
    goto done;
abort_stage:
    next = CAMPAIGN_ABORT;
done:
    if (next == CAMPAIGN_ABORT)
        MusouLoadPLoad(1);
    else
        MusouLoadPLoad(2);
    return result;
}
