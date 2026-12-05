#ifndef DW2_007_GMAIN_H
#define DW2_007_GMAIN_H
/* Shared declarations for /home/asuzuki/act3/sc/gmain.c (TU 007). */
#include "ee_macros.h"
#include "region.h"

typedef float VuVector[4] __attribute__((aligned(16)));
typedef float VuMatrix[4][4] __attribute__((aligned(16)));

/* Fields of maindata used here (0x3ea0 bytes). */
typedef struct MainData {
#if DW2_REGION >= DW2_REGION_US
    unsigned char pad0[0x3e00];
    unsigned short w3e00;     /* 0x3e00 US: player value restored on a continue */
    unsigned char pad3e02[0x8e];
#else
    unsigned char pad0[0x3e90];
#endif
    unsigned char chara;      /* 0x3e90 */
    unsigned char stage;      /* 0x3e91 */
    unsigned char pad3e92[6];
    int side;                 /* 0x3e98 */
#if DW2_REGION >= DW2_REGION_US
    unsigned short continued; /* 0x3e9c US: the stage resumes from a continue save */
    unsigned short can_cheat; /* 0x3e9e */
#else
    unsigned char pad3e9c[4];
#endif
} MainData;
extern MainData maindata;

typedef struct PlayerUnit {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char pad0[__SIZEOF_POINTER__ == 8 ? 0x64 : 0x44];   /* (64-bit: 021_frame.h Frame, angle at 0x64, pos at 0x70) */
#else
    unsigned char pad0[0x44];
#endif
    float angle;              /* 0x44 */
    unsigned char pad48[8];
    VuVector pos;             /* 0x50 */
} PlayerUnit;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct PlayerData {
#if DW2_REGION >= DW2_REGION_US
    unsigned char pad0[0x12];
    short w12;                /* 0x12 US: set from maindata.w3e00 on a continue */
    unsigned char pad14[8];
#else
    unsigned char pad0[28];
#endif
    DW2_HEAP32(void) dw2_lock;    /* 0x1c: the bow's lock (022_object.h BowPlayer; x86-64: a heap offset) */
    void *dw2_p20;
    PlayerUnit *unit;         /* 0x24 */
    unsigned char pad28[0]; void *dw2_p28[2];
} PlayerData;
#else
typedef struct PlayerData {
#if DW2_REGION >= DW2_REGION_US
    unsigned char pad0[0x12];
    short w12;                /* 0x12 US: set from maindata.w3e00 on a continue */
    unsigned char pad14[0x10];
#else
    unsigned char pad0[36];
#endif
    PlayerUnit *unit;         /* 0x24 */
    unsigned char pad28[8];
} PlayerData;
#endif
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
#if DW2_REGION >= DW2_REGION_US
extern void load_comalgo(void);
extern void scenario_load_stage_status(void);
#endif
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
