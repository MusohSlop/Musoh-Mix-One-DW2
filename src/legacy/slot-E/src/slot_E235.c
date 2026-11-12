typedef struct {char pad[16];unsigned short age,delay;char pad1[12];float position[4];} Effect;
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
