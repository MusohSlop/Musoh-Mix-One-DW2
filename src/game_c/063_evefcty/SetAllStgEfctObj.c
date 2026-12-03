#include "063_evefcty.h"
extern int g_bEventNow,_isEventDynamic;
extern EffectVector _arvObjNowDir[32];
extern void g_StopStgEfctAllSE(void),_ChangeWeather(SplashSheet*),GetViewPos(EffectVector*);
extern void _UpDateSnowEnv(SplashSheet*,float),_UpDateRainEnv(SplashSheet*,float),_UpDateScuallEnv(SplashSheet*,float),_UpDateWindEnv(SplashSheet*,float),_UpDateFireEnv(SplashSheet*,float);
extern void _SetAllSnowObjDir(SplashSheet*,EffectVector*,EffectVector*,int);
extern int _SetAllStgEfctObjPos(SplashSheet*,EffectVector*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void*,int,__SIZE_TYPE__);
#else
extern void *memset(void*,int,unsigned);
#endif
extern void init_sight_stage_range(void),incdec_light_cof(int,EffectVector*);
static __inline__ void stop_weather(SplashSheet *sheet){
 EffectVector zero;
 memset(&zero,0,16);
 sheet->unused200=0;
 init_sight_stage_range();
 incdec_light_cof(15,&zero);
 g_StopStgEfctAllSE();
}
void SetAllStgEfctObj(SplashSheet *sheet){
 EffectVector directions[32];
 int period,done;
 float weight;
 if(g_bEventNow){if(!_isEventDynamic){g_StopStgEfctAllSE();return;}}
 else _ChangeWeather(sheet);
 GetViewPos(&sheet->position);
 if(!sheet->unused200)return;
 if(sheet->life==65535)sheet->life=0;else sheet->life++;
 period=sheet->mode==5?60:300;
 if(sheet->unused200==1){
  if(sheet->fade_count>=period)sheet->unused200=2;else sheet->fade_count++;
 }else if(sheet->unused200==3){
  if(sheet->fade_count==0)sheet->unused200=4;else sheet->fade_count--;
 }
 weight=ee_vu0_sin((float)sheet->fade_count*1.5707963705062866f/(float)period);
 switch(sheet->mode){
 case 0:
  _UpDateSnowEnv(sheet,weight);
  _SetAllSnowObjDir(sheet,&sheet->velocity,directions,sheet->life);
  done=_SetAllStgEfctObjPos(sheet,directions);break;
 case 1:case 2:
  _UpDateRainEnv(sheet,weight);
  done=_SetAllStgEfctObjPos(sheet,_arvObjNowDir);break;
 case 3:
  _UpDateScuallEnv(sheet,weight);
  done=_SetAllStgEfctObjPos(sheet,_arvObjNowDir);break;
 case 4:_UpDateWindEnv(sheet,weight);done=1;break;
 case 5:_UpDateFireEnv(sheet,weight);done=1;break;
 default:return;
 }
 if(done&&sheet->unused200==4){
  stop_weather(sheet);
 }
}
