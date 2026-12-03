typedef unsigned char u8;typedef unsigned long long u64;
typedef struct{u64 words[4],tag,flag;u8 pad[96];}Env;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct{u8 pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Env env[2];u8 pad1[144];float f[12];short state[56];void(*update)(void*);void(*draw)(void*);}Sheet;
#else
typedef struct{u8 pad[16];Env env[2];u8 pad1[144];float f[12];short state[56];void(*update)(void*);void(*draw)(void*);}Sheet;
#endif
extern void*getList(int);extern void set_sheet_obj(void*,void*,u64,int,float,float),set_fire(void*),set_smoke(void*),set_smoke_loop(void*),draw_sheet(void*);extern u64 FIRE1_TEX,SMOKE1_TEX;extern int rand(void);
static inline void Alpha(Sheet*s){unsigned i=0;Env*p=s->env;s->state[5]=0;for(;i<2;i++,p++){if(p->flag)p->tag=636;else p->tag=620;}}
extern u64 RAMPIKA_TEX;extern void set_rambuPIKA(void*);
void init_rambuPIKA(void*pos){Sheet*s=getList(2);if(s){set_sheet_obj(s,pos,RAMPIKA_TEX,128,200,200);Alpha(s);s->f[8]=2;s->f[9]=2;s->f[10]=2;s->f[11]=1;s->f[0]=0.001953125f;s->f[1]=0.50390625f;s->f[2]=0.001953125f;s->f[3]=0.99609375f;s->f[4]=0.248046875f;s->f[5]=0.50390625f;s->f[6]=0.248046875f;s->f[7]=0.99609375f;s->update=set_rambuPIKA;s->draw=draw_sheet;}}
