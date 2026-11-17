#include "ee_macros.h"
typedef unsigned long long EffectTexture;
typedef struct EffectVector {float v[4];} EffectVector __attribute__((aligned(16)));
typedef struct SplashSource {unsigned char prefix[0x30];EffectVector direction,position;} SplashSource;
typedef struct SplashSheet {
 unsigned char prefix[0x160];EffectVector position;
 unsigned char gap170[0x48];float rotation;
 unsigned char gap1bc[0x24];EffectVector scale;unsigned short state;
 unsigned char gap1f2[4];unsigned short alpha;unsigned char gap1f8[4];unsigned short life,fade_count,unused200,mode;
 unsigned short frame,start,end,delay,tick,width,height;
 unsigned char gap212[14];EffectVector velocity,parameters,direction;
 unsigned char gap250[8];float height_override;unsigned char gap25c[4];
 void(*update)(struct SplashSheet*),(*draw)(struct SplashSheet*);
} SplashSheet;
extern SplashSheet *getList(int);
extern void set_sheet_obj(SplashSheet*,EffectVector*,float,float,EffectTexture,unsigned short);
extern void set_fog_sheet_obj(SplashSheet*),Setsheet_objST(SplashSheet*);
extern void sceVu0Normalize(EffectVector*,const EffectVector*),sceVu0ScaleVector(EffectVector*,const EffectVector*,float);
extern int rand(void);
extern EffectTexture SMOKE1_TEX;
extern void ExecSplashFallsSmokeRise(SplashSheet*);

extern EffectVector _arvObjPos[512];extern int _unDispFlag[64];
extern void GetViewZd(EffectVector*);
int _SetAllStgEfctObjPos(SplashSheet *sheet,EffectVector *directions){
 EffectVector view;
 int count,visible,i,life,result=1;
 float width,height,depth,xmin,ymin,zmin,xmax,ymax,zmax;
 EffectVector *position;
 switch(sheet->mode){
 case 0:width=1414.2;depth=width;count=512;break;
 case 1:case 2:width=1414.199951171875f;depth=width;count=512;break;
 case 3:width=1000.0f;depth=width;count=512;break;
 default:return 1;
 }
 height=600.0f;
 GetViewZd(&view);
 visible=count*sheet->fade_count/300;
 xmin=sheet->position.v[0]-(1.0f-view.v[0])*width*0.5f;
 ymin=sheet->position.v[1]-(1.0f-view.v[1])*height*0.5f;
 zmin=sheet->position.v[2]-(1.0f-view.v[2])*width*0.5f;
 xmax=xmin+width;ymax=ymin+height;zmax=zmin+width;
 life=sheet->life;
 position=_arvObjPos;
 for(i=0;i<count;i++,position++){
  ee_vadd_xyzw(position,position,&directions[i&31]);
  if(((i+life)&7)==7){
   if(position->v[1]>ymax){
    position->v[1]-=height;
    if(i<visible)_unDispFlag[i>>4]|=1<<(i&31);else _unDispFlag[i>>4]&=~(1<<(i&31));
   }else if(position->v[1]<ymin){
    position->v[1]+=height;
    if(visible<(count>>1))_unDispFlag[i>>4]&=~(1<<(i&31));
   }
   if(position->v[0]>xmax)position->v[0]-=width;else if(position->v[0]<xmin)position->v[0]+=width;
   if(position->v[2]>zmax)position->v[2]-=depth;else if(position->v[2]<zmin)position->v[2]+=depth;
  }
 }
 if(visible==0){for(i=0;i<(count>>4);i++)if(_unDispFlag[i])result=0;}
 return result;
}
