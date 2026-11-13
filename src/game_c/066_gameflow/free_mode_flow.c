#include "066_gameflow.h"

typedef struct GameStatus {
    unsigned char pad0[0x20];
    unsigned char difficulty;   /* 0x20 */
} GameStatus;
extern GameStatus gstatus;
extern int gGameMode;

extern void init_start_player_data(int player, int difficulty);
extern void army_rand_set(void);
extern int STGTL_Main(int stage);
extern void InitSound(unsigned int stage, int a, int b);
extern void LoadBankSet(int bank);
extern int g_Briefing(int mode);
extern int GameMain(int mode);
extern void InitResultModel(void);
extern void kSndWrapBGMplay(int no, int ch);
extern int g_StageClear(int mode);
extern void FreeResultModel(void);
extern void kSndWrapBGMstop(void);
extern void kSndWrapFlush(int mode);
extern void GOVER_Main(void);
extern void release_briefing_stage(void);
extern void MusouLoadPLoad(int mode);

int free_mode_flow(void)
{
    int result = 0;
    int next;

    maindata.difficulty = gstatus.difficulty;
    maindata.flag3e93 = 0;
    init_start_player_data(maindata.player, gstatus.difficulty);
    army_rand_set();
    gGameMode = 0;
    if (STGTL_Main(maindata.stage)) {
        InitSound(maindata.stage, 0, 1);
        LoadBankSet(1);
        if (g_Briefing(0)) {
            result = GameMain(0);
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

                        maindata.csec = frames % 60 * 100 / 60;
                        secs = frames / 60;
                        maindata.sec = secs % 60;
                        maindata.min = secs / 60 % 60;
                        score = maindata.score + maindata.score_add;
                        if (score > 99999)
                            score = 99999;
                        maindata.score = score;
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
