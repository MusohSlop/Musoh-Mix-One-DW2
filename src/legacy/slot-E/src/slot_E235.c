#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): an effect-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct {char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned short age,delay;char pad1[12];float position[4];} Effect;
#else
typedef struct {char pad[16];unsigned short age,delay;char pad1[12];float position[4];} Effect;
#endif
extern int rand(void),sceVu0ClipAll(float *,float *,float [4][4],float *,int);
extern float GsWSMATRIX[4][4];
extern void InitSplashFallsSmokeRise(Effect *);
void ExecSplashFalls(Effect *effect) {
 static float minv[4]={0,0,0,64};
 static float maxv[4]={4096,4096,0,5000};
 effect->age++;
 if(sceVu0ClipAll(minv,maxv,GsWSMATRIX,effect->position,1))return;
 if(!effect->delay) {
  InitSplashFallsSmokeRise(effect);
  effect->delay=rand()%4+1;
 }
 effect->delay--;
}
