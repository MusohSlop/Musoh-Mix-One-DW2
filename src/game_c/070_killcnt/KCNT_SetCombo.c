#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define KCNT_COMBO_TIMER 104            /* EU (50 Hz): addiu v0,zero,104 */
#else
#define KCNT_COMBO_TIMER 120
#endif
struct PlayerData16 { unsigned char pad0[20]; short combo; unsigned char pad1[14]; unsigned char *stage; unsigned char pad2[8]; };
extern struct PlayerData16 gPlayerData;
extern unsigned char _byStgEfctWindMode,_byStgEfctFireMode;
extern int KComTimer,KComBackUp;
extern int g_GetWeatherType(void *);
extern void change_gulbufdata(int);
extern int StageClear(int);
void g_InitStgEfctWind(void){
 int type=g_GetWeatherType(gPlayerData.stage+0x150);
 int mode=1;if(type==6)mode=2;_byStgEfctWindMode=mode;
}
void g_InitStgEfctFire(void){
 int type=g_GetWeatherType(gPlayerData.stage+0x150);
 int mode=1;if(type==7)mode=2;_byStgEfctFireMode=mode;
}
void KCNT_SetCombo(void){KComTimer=KCNT_COMBO_TIMER;}
void KCNT_MoveCombo(void){
 if(KComTimer>0){KComTimer--;KComBackUp=gPlayerData.combo<100?gPlayerData.combo:99;}
}
int g_StageClear(int argument){int result;change_gulbufdata(0);result=StageClear(argument);change_gulbufdata(1);return result;}
