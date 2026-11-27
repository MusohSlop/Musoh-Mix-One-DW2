#ifndef DW2_024_DDINIT_H
#define DW2_024_DDINIT_H
/* 024_ddinit.c shared declarations (layouts from the exact units of this file in slot-A/slot-B) */
typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct Block { u32 word[4]; } Block;
typedef struct File { int sector, count; u32 bytes, pad; } File;
typedef struct Model { u64 texture; Block *data; u32 count; Block *parts; void *face; char rest[8]; } Model;
typedef struct Motion { short count, flag; char *data, *moves, *attacks; } Motion;
extern Motion gCommonMotion;
extern Model gModelData[39];
extern Motion gMotionData[24];
extern int gModelTable[40], gMotionTable[24];
extern void *gPlayerMotion;
extern File model_file_sec[], face_mot_sec[];
extern void *sec_read(int sector, int count);
extern void InitWeaponModel(void), InitHorseModel(void);
extern void FreeModelData(Model *), FreeMotionData(Motion *), FreeDispBuffer(void), free(void *);
extern void release_event_motion(void);
extern void SetSectorReadList(int sector, int count, void *destination);
#include "region.h"
/* CD sectors and counts of the select-character model/motion files and the common motion: Europe's disc
   layout differs (Japan and the US share theirs) */
#if DW2_REGION >= DW2_REGION_EU
#define DDINIT_CHARA_MODEL_SEC   0x59d
#define DDINIT_CHARA_MOTION_SEC  0x35de
#define DDINIT_CHARA_MOTION_CNT  0xdd
#define DDINIT_CHARA_MOVES       0x6e000
#define DDINIT_COMMON_MOTION_SEC 0x35a0
#define DDINIT_COMMON_MOTION_CNT 0x3e
#else
#define DDINIT_CHARA_MODEL_SEC   0x5c8
#define DDINIT_CHARA_MOTION_SEC  0x38ba
#define DDINIT_CHARA_MOTION_CNT  0x164
#define DDINIT_CHARA_MOVES       0xb1800
#define DDINIT_COMMON_MOTION_SEC 0x3871
#define DDINIT_COMMON_MOTION_CNT 0x49
#endif
#endif
