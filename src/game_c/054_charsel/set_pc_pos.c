#include "ee_macros.h"
#include "054_charsel.h"
#include "042_maindata.h"
typedef float CVec[4] __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the unit's motion frame (021_frame.h's Frame; 054_charsel.h's CselModel) */
typedef struct CselMotion { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 unsigned char pad0[0x20]; void *dw2_p20[5]; void *model; void *dw2_p38; unsigned char pad38[4]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 float w40,angle,w48,one4c,x,w54,z,one5c;
 unsigned char pad60[96]; void *dw2_pc0[3]; unsigned char dw2_pad60_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad60_d0[220]; void *dw2_p1ac; unsigned char dw2_pad1b0[0x1cc-0x1b0]; void *dw2_p1cc; unsigned char dw2_pad1d0[0x200-0x1d0];
} CselMotion;
#else
typedef struct CselMotion {
 unsigned char pad0[0x34]; void *model; unsigned char pad38[8];
 float w40,angle,w48,one4c,x,w54,z,one5c;
 unsigned char pad60[0x200-0x60];
} CselMotion;
#endif
typedef struct CselCharacter {
 unsigned char pad0[0x16],b16,b17,pad18[4],b1c,pad1d[9];
 unsigned char chara,b27,b28,pad29[0x50-0x29];
 CselMotion m;
} CselCharacter;
typedef struct CselPositionBuff {
 CVec pos,interest,base;unsigned char pad30[CSEL_PKT_OFS+0x1c50-0x30];
 CselCharacter chars[28];
 unsigned char pad[0x7a90-0x39c0-28*0x250];
 int w7a90,w7a94;unsigned char pad7a98[8];int sel,cur,w7aa8,count;float radius;unsigned char pad7ab4[12];int w7ac0;
} CselPositionBuff;
extern CselPositionBuff *csel_buff;
extern unsigned char can_use_char[];
extern unsigned char g_csel_char_table[28][2];
extern int play_side_select,gGameMode;
extern float gZeroVector[4];
extern int check_can_use_charactor(int,int);
extern void setup_View(void),SetCameraPos(float *),SetCameraInt(float *),SetView(void);
extern void set_light_vector(int,float *),set_light_color(int,float *),SetAmbient(float *),SetLocalLight(float *,float *,int,float);
extern void init_motion_table(CselMotion *,int),set_motion(float,int,CselMotion *),GetOriginalWeaponID(int,int *,int *);
extern void *SetDispModelWeapon(void *,int,int);
extern void ClearDispModel(void *),clearList(void),setup_set_REG(void),init_csel_poli(float *);
void set_pc_pos(void)
{
 int i,id,sel,n;
 float r,s,c,a;
 CselCharacter *obj;
 csel_buff->w7ac0=0;
 maindata.swap=0;
 play_side_select=0;
 for(i=0;i<28;i++){if(maindata.stage==CSEL_STAGE_FREE)id=ssel_buff->current;else id=maindata.scenario;can_use_char[i]=check_can_use_charactor(i,id);}
 id=28;
 csel_buff->count=0;
 sel=0;
 for(i=0;i<28;i++){
  if(can_use_char[g_csel_char_table[i][0]]){
   if(g_csel_char_table[i][0]<id){sel=csel_buff->count;id=g_csel_char_table[i][0];}
   csel_buff->count++;
  }
 }
 setup_View();
 csel_buff->radius=((float)(csel_buff->count-9)*300.0f / 19.0f)+200.0f;
 i=0;
 csel_buff->base[0]=0;
 csel_buff->base[1]=0;
 r=csel_buff->radius;
 csel_buff->interest[2]=-r;
 csel_buff->base[2]=-r;
 csel_buff->base[3]=1.0f;
 csel_buff->pos[1]=-260.0f;
 csel_buff->pos[0]=csel_buff->base[0];
 csel_buff->interest[0]=csel_buff->base[0];
 csel_buff->pos[3]=1.0f;
 csel_buff->interest[1]=-100.0f;
 n=sel;
 csel_buff->interest[3]=1.0f;
 csel_buff->pos[2]=-r-710.0f;
 SetCameraPos(csel_buff->pos);
 SetCameraInt(csel_buff->interest);
 SetView();
 {
 CVec dir={1.0f,-1.0f,-1.0f,1.0f};
 CVec color={12.8f,12.8f,12.8f,0.0f};
 CVec ambient={12.8f,12.8f,12.8f,1.0f};
 CVec lcolor={230.4f,230.4f,230.4f,0.0f};
 CVec lpos={0.0f,-50.0f,-200.0f,1.0f};
 lpos[2]-=csel_buff->radius;
 set_light_vector(0,dir);
 set_light_color(0,color);
 set_light_vector(1,gZeroVector);
 set_light_color(1,gZeroVector);
 set_light_vector(2,gZeroVector);
 set_light_color(2,gZeroVector);
 SetAmbient(ambient);
 SetLocalLight(lpos,lcolor,-1,320.0f);
 }
 obj=csel_buff->chars;
 gGameMode=4;
 for(;i<28;i++,obj++){
  int w0,w1;
  CselMotion *m=&obj->m;
  float t=(float)n*6.2831855f;
  CselPositionBuff *buffer=csel_buff;
  float r;
  a=3.1415927f-t/(float)buffer->count;
  ee_vu0_sincos(a,&s,&c);
  r=buffer->radius;
  m->angle=a;
  obj->b16=1;
  obj->b17=6;
  m->w54=0;
  m->x=r*s;
  m->z=r*c;
  m->one5c=1.0f;
  m->w40=0;
  m->w48=0;
  m->one4c=1.0f;
  obj->b1c=0;
  obj->chara=g_csel_char_table[i][0];
  obj->b28=0;
  obj->b27=0;
  init_motion_table(m,0);
  set_motion(0.0f,obj->chara*3,m);
  GetOriginalWeaponID(obj->chara,&w0,&w1);
  SetDispModelWeapon(obj,w0,w1);
  if(can_use_char[g_csel_char_table[i][0]])n++;
  else ClearDispModel(m->model);
 }
 csel_buff->sel=sel;
 maindata.map=0;
 csel_buff->cur=0;
 for(i=0;i<28;i++){
  if(can_use_char[g_csel_char_table[i][0]]){
   if(sel==0){csel_buff->cur=i;break;}
   sel--;
  }
 }
 csel_buff->w7a90=0;
 csel_buff->w7aa8=0;
 csel_buff->w7a94=0;
 clearList();
 setup_set_REG();
 {
 CVec poli;
 poli[0]=csel_buff->base[0];
 poli[1]=csel_buff->base[1];
 poli[2]=csel_buff->base[2]-10.0f;
 poli[3]=csel_buff->base[3];
 init_csel_poli(poli);
 }
}
