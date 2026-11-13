extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,const void*);
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(){Unit__7CMatrix(this);}Matrix(const Matrix &other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));}Matrix& operator=(const Matrix& other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));return *this;}};

struct Camera {char pad[160];Matrix matrix;};
class CSceneManager{public:static Camera*m_pCamera;};
extern "C" void GetViewClipMatrix__7CCameraR7CMatrix(Camera*,Matrix&);
extern "C" void sceVu0CopyVector(float*,const float*),sceVu0ApplyMatrix(float*,const void*,const float*),sceVu0DivVector(float*,const float*,float);
extern "C" int g_CheckClip__FPf(float*),fptosi(float);
extern "C" unsigned fptoui(float);
extern "C" int abs(int);
struct Display {int width,height,x,y;};extern Display*g_pDisplayInfo;
struct Model {char pad[320];Matrix first;char gap[128];Matrix second;};
struct Actor {char pad[264];Model *models[4];int index;};
struct Effect {char pad[0xcd34];int count;Actor*actors[10];unsigned char types[10];};
extern "C" int CheckLenzFlareDisp__9CEffect3DPfPiT2(Effect*s,float*pos,int*x,int*y){
 Matrix clip,screen;float v[4] __attribute__((aligned(16))),p[4] __attribute__((aligned(16)));
 GetViewClipMatrix__7CCameraR7CMatrix(CSceneManager::m_pCamera,clip);screen=CSceneManager::m_pCamera->matrix;
 sceVu0ApplyMatrix(p,clip.data,pos);sceVu0DivVector(p,p,p[3]);if(g_CheckClip__FPf(p))return 0;
 sceVu0ApplyMatrix(p,screen.data,p);*x=fptoui(p[0]);*y=fptoui(p[1]);
 if(!(*x<g_pDisplayInfo->x-g_pDisplayInfo->width/2||*x>g_pDisplayInfo->x+g_pDisplayInfo->width/2||*y<g_pDisplayInfo->y-g_pDisplayInfo->height/2||*y>g_pDisplayInfo->y+g_pDisplayInfo->height/2)){
 for(int i=0;i<s->count;i++){
  Matrix world;
  if(s->types[i]==0)world=s->actors[i]->models[s->actors[i]->index]->second;
  else world=s->actors[i]->models[s->actors[i]->index]->first;
  sceVu0CopyVector(v,world.data[3]);sceVu0ApplyMatrix(v,clip.data,v);sceVu0DivVector(v,v,v[3]);
  if(!g_CheckClip__FPf(v)){
   sceVu0ApplyMatrix(v,screen.data,v);
   int dx=abs(*x-fptosi(v[0]));
   int dy=abs(*y-fptosi(v[1]));
   if(!(s->types[i]?dx<100:dx<30))continue;
   if(dy>=50)continue;
   return dy-20<0?0:dy-20;
  }
 }
 return 32;
 }
 return 0;
}
