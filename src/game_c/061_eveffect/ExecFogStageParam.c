typedef unsigned short u16;
typedef struct {char pad[502];u16 alpha;} Sheet;
typedef struct {char pad[16];u16 ticks;char pad2[4];u16 time;char pad3[56];float normal,target,speed;Sheet *sheet,*other;} Fog;
typedef struct {char pad[36];char *state;} Player;
typedef struct {float near,far;} FogRange;
extern Player gPlayerData;
extern int g_bEventNow,g_IsStgEfctEvent(Sheet*),g_GetWeatherType(void*);
extern void get_fog_param(float*,float*),set_sight_stage_range(float,float);
static inline void MoveFogRange(FogRange *range,float target,float speed){
 if(target<range->near){
  float next=range->near-speed;
  range->near=next;
  if(next<target){speed=target-next;range->near=target;}
  range->far-=speed;
 }else if(range->near<target){
  float next=range->near+speed;
  range->near=next;
  if(target<next){speed=next-target;range->near=target;}
  range->far+=speed;
 }
}
void ExecFogStageParam(Fog *fog){
 FogRange range;int enabled;
 Sheet *sheet=fog->sheet;
 if(!sheet)return;
 ++fog->ticks;
 get_fog_param(&range.near,&range.far);
 if(g_bEventNow){
  if(!g_IsStgEfctEvent(fog->sheet))enabled=0;
  else enabled=fog->time>=60;
 }else{
  int active=0,time;
  float target;
  switch(g_GetWeatherType(gPlayerData.state+336)){
   case 4:active=1;target=fog->normal;break;
   case 5:active=1;target=1500.0f;break;
   default:target=fog->normal;break;
  }
  fog->target=target;
  time=fog->time*active+active;
  if(time>60)time=60;
  fog->time=time;
  enabled=fog->time>=60;
 }
 if(!enabled){if(sheet->alpha)--sheet->alpha;}
 else if(sheet->alpha<44)++sheet->alpha;
 MoveFogRange(&range,fog->target,fog->speed);
 if(fog->other)fog->other->alpha=sheet->alpha;
 if(!g_bEventNow)set_sight_stage_range(range.near,range.far);
}
