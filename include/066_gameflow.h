#ifndef DW2_066_GAMEFLOW_H
#define DW2_066_GAMEFLOW_H
/* Shared declarations for /home/asuzuki/act3/sc/gameflow.c (TU 066). */

/* Fields of maindata used by this TU. */
typedef struct GameFlowMainData {
    unsigned char pad0[0x3dcc];
    int stage_bonus;            /* 0x3dcc */
    unsigned char pad3dd0[0x3de0 - 0x3dd0];
    int score_add;              /* 0x3de0 */
    int score;                  /* 0x3de4 */
    unsigned char pad3de8[0x3e08 - 0x3de8];
    int bonus_total;            /* 0x3e08 */
    unsigned char pad3e0c[0x3e64 - 0x3e0c];
    int engi_frames;            /* 0x3e64 */
    unsigned char pad3e68[8];
    int total_min;              /* 0x3e70 */
    int total_sec;              /* 0x3e74 */
    int total_csec;             /* 0x3e78 */
    int min;                    /* 0x3e7c */
    int sec;                    /* 0x3e80 */
    int csec;                   /* 0x3e84 */
    int army;                   /* 0x3e88 */
    unsigned char pad3e8c[4];
    unsigned char player;       /* 0x3e90 */
    unsigned char stage;        /* 0x3e91 */
    unsigned char difficulty;   /* 0x3e92 */
    unsigned char flag3e93;     /* 0x3e93: free mode flag / engi stage counter */
    unsigned char pad3e94[4];
    int sub_stage;              /* 0x3e98 */
} GameFlowMainData;
extern GameFlowMainData maindata;

typedef struct GameStatus {
    unsigned char pad0[0x20];
    unsigned char difficulty;   /* 0x20 */
} GameStatus;
extern GameStatus gstatus;
extern int gGameMode;

extern void init_start_player_data(int player);
extern void army_rand_set(void);
extern int STGTL_Main(int stage);
extern void InitSound(unsigned int stage, int a, int b);
extern void LoadBankSet(int bank);
extern int g_Briefing(int mode);
extern int GameMain(void);
extern void InitResultModel(void);
extern void kSndWrapBGMplay(int no, int ch);
extern int g_StageClear(int mode);
extern void FreeResultModel(void);
extern void kSndWrapBGMstop(void);
extern void kSndWrapFlush(int mode);
extern void GOVER_Main(void);
extern void release_briefing_stage(void);
extern void MusouLoadPLoad(int mode);

#endif
