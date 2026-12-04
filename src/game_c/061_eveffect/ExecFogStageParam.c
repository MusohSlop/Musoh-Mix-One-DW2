#include "region.h"
#if DW2_PAL
#define FOG_STAGE_TIME 50
#elif DW2_REGION >= DW2_REGION_US
#define FOG_STAGE_TIME 60
#else
#define FOG_STAGE_TIME 60
#endif
typedef unsigned short u16;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_listobj.h"   /* the event cont pool's object on x86-64: data from 0x20, the fog sheets at 0x70/0x78 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_10[486];u16 alpha;} Sheet;
#else
typedef struct {char pad[502];u16 alpha;} Sheet;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[8];void *dw2_link[2];DW2_LIST_A10;u16 ticks;char pad2[4];u16 time;char pad3[56];float normal,target,speed;DW2_LIST_PAD(dw2_pad5c,4);Sheet *sheet,*other;} Fog;
#else
typedef struct {char pad[16];u16 ticks;char pad2[4];u16 time;char pad3[56];float normal,target,speed;Sheet *sheet,*other;} Fog;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[32]; void *dw2_p20;char *state;} Player;
#else
typedef struct {char pad[36];char *state;} Player;
#endif
typedef struct {float near,far;} FogRange;
extern Player gPlayerData;
extern int g_bEventNow,g_IsStgEfctEvent(Sheet*),g_GetWeatherType(void*);
extern void get_fog_param(float*,float*),set_sight_stage_range(float,float);
#define MoveFogRange(near,far,target,SPEED) { \
 float next_, speed_; \
 if((target)<(near)){ \
  speed_=(SPEED); \
  next_=(near)-speed_; \
  (near)=next_; \
  if(next_<(target)){speed_=(target)-next_;(near)=(target);} \
  (far)-=speed_; \
 }else if((near)<(target)){ \
  speed_=(SPEED); \
  next_=(near)+speed_; \
  (near)=next_; \
  if((target)<next_){speed_=next_-(target);(near)=(target);} \
  (far)+=speed_; \
 } \
}
void ExecFogStageParam(Fog *fog){
 float fog_near,fog_far;int enabled;
 Sheet *sheet=fog->sheet;
 if(!sheet)return;
 ++fog->ticks;
 get_fog_param(&fog_near,&fog_far);
 if(g_bEventNow){
  if(!g_IsStgEfctEvent(fog->sheet))enabled=0;
  else enabled=fog->time>=FOG_STAGE_TIME;
 }else{
  int active=0,time;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  switch(g_GetWeatherType(gPlayerData.state+(__SIZEOF_POINTER__ == 8 ? 0x180 : 336))){
#else
  switch(g_GetWeatherType(gPlayerData.state+336)){
#endif
   case 4:active=1;
   default:fog->target=fog->normal;break;
   case 5:active=1;fog->target=1500.0f;break;
  }
  time=fog->time*active+active;
  if(time>FOG_STAGE_TIME)time=FOG_STAGE_TIME;
  fog->time=time;
  enabled=fog->time>=FOG_STAGE_TIME;
 }
 if(!enabled){if(sheet->alpha)--sheet->alpha;}
 else if(sheet->alpha<44)++sheet->alpha;
  {float target=fog->target;MoveFogRange(fog_near,fog_far,target,fog->speed)}
 if(fog->other)fog->other->alpha=sheet->alpha;
 if(!g_bEventNow)set_sight_stage_range(fog_near,fog_far);
}
