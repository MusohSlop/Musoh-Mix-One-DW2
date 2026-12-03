#include "095_plane.h"

extern "C" void sceVu0CopyMatrix(void*,const void*);
struct CMatrix {
 typedef float Rows[4][4];
 Rows data __attribute__((aligned(16)));
 void Unit();
 operator Rows&();
 CMatrix(){Unit();}
 CMatrix(const CMatrix&other){sceVu0CopyMatrix(data,const_cast<CMatrix&>(other));}
 CMatrix&operator=(const CMatrix&other){sceVu0CopyMatrix(data,const_cast<CMatrix&>(other));return *this;}
};
struct CCamera {char pad[160];CMatrix matrix;void GetViewClipMatrix(CMatrix&);};
class CSceneManager{public:static CCamera*m_pCamera;};
extern "C" void sceVu0ApplyMatrix(float*,const void*,const float*),sceVu0DivVector(float*,const float*,float);
int g_CheckClip(float*);
extern "C" int abs(int);
struct Display {int width,height,x,y;};extern Display*g_pDisplayInfo;
struct Model {char pad[320];CMatrix first;char gap[128];CMatrix second;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); public:char dw2_pad_60[128]; void *dw2_pe0; public:char dw2_pad_e4[4]; void *dw2_pe8; public:char dw2_pad_ec[12]; void *dw2_pf8; public:char dw2_pad_fc[12];Model *models[4];int index;};
#else
class CBaseModelObj {public:char pad[264];Model *models[4];int index;};
#endif
int CEffect3D::CheckLenzFlareDisp(float*pos,int*x,int*y){
 CMatrix clip,screen;float v[4] __attribute__((aligned(16))),p[4] __attribute__((aligned(16)));
 CSceneManager::m_pCamera->GetViewClipMatrix(clip);screen=CSceneManager::m_pCamera->matrix;
 sceVu0ApplyMatrix(p,clip.data,pos);sceVu0DivVector(p,p,p[3]);if(g_CheckClip(p))return 0;
 sceVu0ApplyMatrix(p,screen.data,p);*x=(unsigned)p[0];*y=(unsigned)p[1];
 if(!(*x<g_pDisplayInfo->x-g_pDisplayInfo->width/2||*x>g_pDisplayInfo->x+g_pDisplayInfo->width/2||*y<g_pDisplayInfo->y-g_pDisplayInfo->height/2||*y>g_pDisplayInfo->y+g_pDisplayInfo->height/2)){
 for(int i=0;i<m_nLenzNum;i++){
  CMatrix world;
  if(m_LenzFlag[i]==0)world=m_pLenzObj[i]->models[m_pLenzObj[i]->index]->second;
  else world=m_pLenzObj[i]->models[m_pLenzObj[i]->index]->first;
  sceVu0CopyVector(v,world.data[3]);sceVu0ApplyMatrix(v,clip.data,v);sceVu0DivVector(v,v,v[3]);
  if(!g_CheckClip(v)){
   sceVu0ApplyMatrix(v,screen.data,v);
   int dx=abs(*x-(int)v[0]);
   int dy=abs(*y-(int)v[1]);
   if(!(m_LenzFlag[i]?dx<100:dx<30))continue;
   if(dy>=50)continue;
   /* FAKEMATCH: empty loop note stops loop.c moving the return block */
   do{}while(0);
   return dy-20<0?0:dy-20;
  }
 }
 return 32;
 }
 return 0;
}
