#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
typedef unsigned long long u64;
extern int sceGsSyncPath(int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void WaitLoadImage(void) {r_sync(0);}
#else
void WaitLoadImage(void) {sceGsSyncPath(0,0);}
#endif
extern void SetGraphicMode(int,int,int,int),msSeOff(int);
void SetGraphicModeDefault(void) {SetGraphicMode(640,216,2,1);}
void IntoBriefingPlayer(void) {msSeOff(0);}
unsigned int get_attack_se(unsigned short se) {return se;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a model is 0x30 bytes on x86-64 (024_ddinit.h's Model: its pointers 8 bytes) */
typedef struct ModelData {unsigned char unknown[__SIZEOF_POINTER__ == 8 ? 48 : 32];} ModelData;
#else
typedef struct ModelData {unsigned char unknown[32];} ModelData;
#endif
extern ModelData gModelData[39];
ModelData *GetModelData(int index) {return &gModelData[index];}
void UnlinkList(unsigned short *list) {*list=3;}
int SetTest(u64 *p,u64 test) {p[1]=0x47;p[0]=test;return 4;}
typedef struct FogInfo {float unknown[2];float near_value,far_value;float unknown_tail[2];} FogInfo;
extern FogInfo Fog_inf;
void set_fog_param(float near_value,float far_value) {Fog_inf.near_value=near_value;Fog_inf.far_value=far_value;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* Weather reads the game's own values, before the display adjustment. */
extern void dw2_mod_fog_read(float *, float *);
void get_fog_param(float *near_value,float *far_value) {dw2_mod_fog_read(near_value,far_value);}
#else
void get_fog_param(float *near_value,float *far_value) {*near_value=Fog_inf.near_value;*far_value=Fog_inf.far_value;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct PlayerData {unsigned char unknown0[0x12];short arrow_count;unsigned char unknown1[12]; void *dw2_p20;void *motion;unsigned char unknown2[0]; void *dw2_p28[2];} PlayerData;
#else
typedef struct PlayerData {unsigned char unknown0[0x12];short arrow_count;unsigned char unknown1[0x10];void *motion;unsigned char unknown2[8];} PlayerData;
#endif
extern PlayerData gPlayerData;
int check_player_arrow(void) {return gPlayerData.arrow_count>0;}
extern void sceVu0TransMatrix(void *,void *,void *);
void TransMatrix(void *matrix,void *translation) {sceVu0TransMatrix(matrix,matrix,translation);}
extern unsigned char part_convP[80];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *,int,__SIZE_TYPE__);
#else
extern void *memset(void *,int,unsigned int);
#endif
void clear_part_convP(void) {memset(part_convP,0,80);}
