#ifndef DW2_007_GMAIN_H
#define DW2_007_GMAIN_H
/* Shared declarations for /home/asuzuki/act3/sc/gmain.c (TU 007). */
#include "ee_macros.h"

typedef float VuVector[4] __attribute__((aligned(16)));
typedef float VuMatrix[4][4] __attribute__((aligned(16)));

/* Fields of maindata used here (0x3ea0 bytes). */
typedef struct MainData {
    unsigned char pad0[0x3e90];
    unsigned char chara;      /* 0x3e90 */
    unsigned char stage;      /* 0x3e91 */
    unsigned char pad3e92[6];
    int side;                 /* 0x3e98 */
    unsigned char pad3e9c[4];
} MainData;
extern MainData maindata;

typedef struct PlayerUnit {
    unsigned char pad0[0x44];
    float angle;              /* 0x44 */
    unsigned char pad48[8];
    VuVector pos;             /* 0x50 */
} PlayerUnit;
typedef struct PlayerData {
    unsigned char pad0[36];
    PlayerUnit *unit;         /* 0x24 */
    unsigned char pad28[8];
} PlayerData;
extern PlayerData gPlayerData;

extern int gGameMode;

extern void sceVu0TransMatrix(VuMatrix m0, VuMatrix m1, VuVector tv);
extern void sceVu0ApplyMatrix(VuVector v0, VuMatrix m, VuVector v1);

extern void NowLoadingStartStage(void);
extern void NowLoadingEnd(void);
extern void ReadMainGameData(void);
extern void StartSectorReadList(void);
extern int BlockSectorReadList(void);
extern void InitSound(int, int, int);
extern void LoadBankSet(int);
extern void init_stage_data(void);
extern void setup_sheet(void);
extern void init_effect_data(int);
extern void InitArrow(void);
extern void init_horse(void);
extern void InitDispData(int, int, int);
extern void InitItem(void);
extern void init_comalgo(void);
extern void init_minimap(void);
extern void init_maindata(void);
extern void init_player(int);
extern void setup_View(void);
extern void SetCameraInt(VuVector);
extern void SetCameraPos(VuVector);
extern void load_win_camdata(void);
extern void init_situation(void);
extern void g_ReadEventStageData(int);
extern void SMES_InitMess(void);
extern void MKNJ_InitTex(void);
extern void MKNJ_InitName(void);
extern void EINF_InitBan(void);
extern void IMES_InitInfo(void);
extern void init_mainsprt(void);
extern void DMES_InitFont(void);
extern void kSndWrapBGMplay(int, int);
extern void SetPadCheckON(void);
extern int GameLoop(void);
extern void kSndWrapBGMstop(void);
extern void msSeAllOff(void);
extern void StopAllActuator(void);
extern void end_mainsprt(void);
extern void MKNJ_EndTex(void);
extern void g_CloseEventStageData(void);
extern void end_situation(void);
extern void end_maindata(void);
extern void end_minimap(void);
extern void end_comalgo(void);
extern void end_effect_data(void);
extern void clear_win_camdata(void);
extern void release_chara_data(void);
extern void release_arrow(void);
extern void release_stage(void);
extern void release_stage_light(void);
extern void FreeAllObj(void);
extern void ReleaseItem(void);
extern void kSndWrapFlush(int);
extern void FlushCache(int);

#endif
