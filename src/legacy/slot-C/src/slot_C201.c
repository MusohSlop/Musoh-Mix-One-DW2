typedef unsigned char u8;
typedef unsigned long long u64;
typedef float Vec[4] __attribute__((aligned(16)));
typedef int IVec[4] __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet {u8 prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_prefix_10[336];Vec position;u8 middle[80];float uv[8];u8 tail[128];void(*update)(struct Sheet*);void(*draw)(struct Sheet*);} Sheet;
#else
typedef struct Sheet {u8 prefix[352];Vec position;u8 middle[80];float uv[8];u8 tail[128];void(*update)(struct Sheet*);void(*draw)(struct Sheet*);} Sheet;
#endif
extern u8 maindata[];
extern u64 SUN_TEX;
extern float GsWSMATRIX[4][4],Fog_inf[6],sun_clip_min[4],sun_clip_max[4];
extern void GetViewPos(float*);
extern int g_GetWeatherType(float*);
extern Sheet*getList(int);
extern void set_sheet_obj(Sheet*,void*,u64,int,float,float);
extern void set_LensFlare(Sheet*),draw_sheet(Sheet*);
extern int sceVu0ClipAll(float*,float*,float (*)[4],float*,int);
extern void sceVu0ApplyMatrix(float*,float (*)[4],float*);
extern void sceVu0ScaleVector(float*,float*,float);
extern void sceVu0FTOI4Vector(int*,float*);
extern void init_LensFlare(float*,int),init_LensFlare_Hex(float*,int);
static inline void Clamp(float*p,float inverse){  p[3]=Fog_inf[4]+Fog_inf[5]*inverse;
  if(p[3]>255.0f)p[3]=255.0f;
  else if(p[3]<0.0f)p[3]=0.0f;}
static inline int* Convert(float*src,int*dst){sceVu0FTOI4Vector(dst,src);return dst;}
void init_sun(void*position){
 Vec view;
 Sheet*s;
 int stage=maindata[0x3e91];
 if(stage==2 || stage==4 || stage==3 || stage==5 || stage==6 || stage==7)return;
 GetViewPos(view);
 switch(g_GetWeatherType(view)){case 1:case 3:case 5:return;}
 s=getList(7);if(!s)return;
 set_sheet_obj(s,position,SUN_TEX,128,700.0f,700.0f);
 s->uv[0]=0.251953125f;s->uv[1]=0.50390625f;
 s->uv[2]=0.251953125f;s->uv[3]=0.99609375f;
 s->uv[4]=0.498046875f;s->uv[5]=0.50390625f;
 s->uv[6]=0.498046875f;s->uv[7]=0.99609375f;
 s->update=set_LensFlare;s->draw=draw_sheet;
 if(sceVu0ClipAll(sun_clip_min,sun_clip_max,GsWSMATRIX,s->position,1))return;
 {
  IVec screen;
  Vec flare;
  Vec projected;
  float inverse;
  flare[0]=0.0f;flare[1]=0.0f;flare[2]=1.0f;flare[3]=1.0f;
  sceVu0ApplyMatrix(projected,GsWSMATRIX,s->position);
  inverse=1.0f/projected[3];
  sceVu0ScaleVector(projected,projected,inverse);
  Clamp(projected,inverse);
  projected[2]*=0.0625f;projected[3]*=0.0625f;
  Convert(projected,screen);
  flare[0]=(float)screen[0]*0.0625f;flare[1]=(float)screen[1]*0.0625f;
  init_LensFlare(flare,0);init_LensFlare(flare,1);init_LensFlare(flare,2);
  init_LensFlare_Hex(flare,0);init_LensFlare_Hex(flare,1);init_LensFlare_Hex(flare,2);init_LensFlare_Hex(flare,3);init_LensFlare_Hex(flare,4);
 }
}
