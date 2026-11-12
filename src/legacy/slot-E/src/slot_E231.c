typedef unsigned long long u64;
typedef struct {float position[4];void *objects[2];int lifetime;} FireCommand;
typedef struct {char body[2448];float texcoords[4][4];char pad[288];unsigned short alpha,timer,count,pad1;float scale;char pad2[68];int fade_time;char pad3[20];void (*exec)(),(*draw)();} Effect;
extern Effect *getList(int);extern u64 PART_YEL;
extern void _SetEffectFireBlowSheet(float*,int),set_vu1_part_obj(Effect*,float*,u64,int,int),SetBlurLen(Effect*,float),set_vu1_part_data(Effect*,float*,float,float),_ControlPtclFireChipDown(),draw_vu1_part();
void g_SetEffectFirePillarBlowUp(FireCommand *command) {
 float direction[4];int lifetime;Effect *effect;
 direction[0]=0;direction[1]=-1;direction[2]=0;direction[3]=1;
 _SetEffectFireBlowSheet(command->position,command->lifetime);
 lifetime=command->lifetime;effect=getList(3);
 if(effect) {
  command->position[1]-=300.0f;
  set_vu1_part_obj(effect,command->position,PART_YEL,128,100);
  effect->scale=10.0f;SetBlurLen(effect,0.1f);
  effect->texcoords[0][0]=0.001953125f;effect->texcoords[0][1]=0.001953125f;effect->texcoords[0][2]=1;effect->texcoords[0][3]=0;
  effect->texcoords[1][0]=0.001953125f;effect->texcoords[1][1]=0.123046875f;effect->texcoords[1][2]=1;effect->texcoords[1][3]=0;
  effect->texcoords[2][0]=0.123046875f;effect->texcoords[2][1]=0.001953125f;effect->texcoords[2][2]=1;effect->texcoords[2][3]=0;
  effect->texcoords[3][0]=0.123046875f;effect->texcoords[3][1]=0.123046875f;effect->texcoords[3][2]=1;effect->texcoords[3][3]=0;
  effect->exec=_ControlPtclFireChipDown;effect->draw=draw_vu1_part;
  set_vu1_part_data(effect,direction,1.1f,100.0f);
  effect->timer=lifetime;effect->fade_time=20;
 }
}
