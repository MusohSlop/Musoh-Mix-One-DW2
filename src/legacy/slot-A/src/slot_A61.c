#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
typedef unsigned char u8;
extern u8 gCharaParam[11856],algo_buff[80];
extern void msVoiceOn3D(int,int,int,void*),write_char(int,int),msSeOnIdEnv(int,int,int,int,int),msSeModifyIdEnv(int,int,int,int),msSeOffIdEnv(int,int);
extern int msCheckSeIdOnEnv(int,int);
extern int gDataSector[2];extern char*gDataFileName[2];
extern int sceCdSearchFile(void*,char*);
void env_sound_set(int enable){if(enable){msSeOnIdEnv(0,13,127,64,13);algo_buff[14]=0;msSeModifyIdEnv(0,0,64,13);}else if(msCheckSeIdOnEnv(0,13)){algo_buff[14]=0;msSeOffIdEnv(0,13);}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: PLAY AS (0x22ab78): the player's unit speaks with its character's voice, as the others do */
/* (64-bit: the battle unit's active flag at 0x210 and position at 0x1d0, include/026_unitalgo.h) */
void SetCharaVoice(u8*p,int voice){if(p[__SIZEOF_POINTER__ == 8 ? 0x210 : 480]){int bank,id;if(MOD_PICK(PLAY_AS,p[23]==0,0)){bank=6;id=0;}else{u8*q=gCharaParam+p[38]*304;bank=*(short*)(q+236);id=*(short*)(q+238);if(voice==3)voice=2;else if(voice>=4)voice--;}msVoiceOn3D(bank,id,voice,p+(__SIZEOF_POINTER__ == 8 ? 0x1d0 : 416));}}
#else
void SetCharaVoice(u8*p,int voice){if(p[480]){int bank,id;if(p[23]==0){bank=6;id=0;}else{u8*q=gCharaParam+p[38]*304;bank=*(short*)(q+236);id=*(short*)(q+238);if(voice==3)voice=2;else if(voice>=4)voice--;}msVoiceOn3D(bank,id,voice,p+416);}}
#endif
typedef struct {int sector,count;void**buffer;int status;} ReadEntry;
extern ReadEntry gSecReadList[];
extern int gSecReadListCnt,gSecReadListNow;
extern void*pMemAlign(int,int);
