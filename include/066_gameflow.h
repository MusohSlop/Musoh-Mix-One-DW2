#ifndef DW2_066_GAMEFLOW_H
#define DW2_066_GAMEFLOW_H
/* Shared declarations for /home/asuzuki/act3/sc/gameflow.c (TU 066). */
#include "region.h"

/* Play time is counted in frames: Europe runs at 50 Hz. GAMEFLOW_CSEC gives the hundredths of a second. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && !DW2_PAL
/* PC: every release counts 60 ticks a second (DW2_PAL 0: the US timing); a European play time was 6/5 too long */
#define GAMEFLOW_FPS 60
#define GAMEFLOW_CSEC(frames) ((frames) % 60 * 100 / 60)
#elif DW2_REGION >= DW2_REGION_EU
#define GAMEFLOW_FPS 50
#define GAMEFLOW_CSEC(frames) ((frames) % 50 * 2)
#else
#define GAMEFLOW_FPS 60
#define GAMEFLOW_CSEC(frames) ((frames) % 60 * 100 / 60)
#endif

#if DW2_REGION >= DW2_REGION_US
/* US: the whole maindata (0x3ea0 bytes) is copied back from a save block with doubleword moves. */
#define GAMEFLOW_MAINDATA_ALIGN __attribute__((aligned(8)))
#else
#define GAMEFLOW_MAINDATA_ALIGN
#endif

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
#if DW2_REGION >= DW2_REGION_US
    unsigned short resume;      /* 0x3e9c: US: continuing a suspended game (restored from gstatus2) */
    unsigned char pad3e9e[2];
#endif
} GAMEFLOW_MAINDATA_ALIGN GameFlowMainData;
extern GameFlowMainData maindata;

#if DW2_REGION >= DW2_REGION_US
/* US only: gstatus2 (0x380270, 0x25830 bytes) holds two 0x12c10-byte suspend blocks (Musou Mode, Free Mode),
 * each with a copy of maindata at 0xdf70 (engi_mode_flow 0x2ba568, free_mode_flow 0x2ba8a4). */
typedef struct GameFlowSaveBlock {
    unsigned char pad0[0xdf70];
    GameFlowMainData maindata;  /* 0xdf70 */
    unsigned char tail[0x12c10 - 0xdf70 - 0x3ea0];
} GameFlowSaveBlock;
typedef struct GameFlowStatus2 {
    GameFlowSaveBlock musou;    /* 0x00000 */
    GameFlowSaveBlock free;     /* 0x12c10 */
    unsigned char tail[0x25830 - 2 * 0x12c10];
} GameFlowStatus2;
extern GameFlowStatus2 gstatus2;
#endif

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
