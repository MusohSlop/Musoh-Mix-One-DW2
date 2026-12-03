typedef unsigned char u8;typedef unsigned long long u64;
typedef struct{u64 words[4],tag,flag;u8 pad[96];}Env;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct{u8 pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Env env[2];u8 pad1[144];float f[12];short state[56];void(*update)(void*);void(*draw)(void*);}Sheet;
#else
typedef struct{u8 pad[16];Env env[2];u8 pad1[144];float f[12];short state[56];void(*update)(void*);void(*draw)(void*);}Sheet;
#endif
extern void*getList(int);extern void set_sheet_obj(void*,void*,u64,int,float,float),set_fire(void*),set_smoke(void*),set_smoke_loop(void*),draw_sheet(void*);extern u64 FIRE1_TEX,SMOKE1_TEX;extern int rand(void);
static inline void Alpha(Sheet*s){unsigned i=0;Env*p=s->env;s->state[5]=0;for(;i<2;i++,p++){if(p->flag)p->tag=636;else p->tag=620;}}
void init_fire(void*pos){Sheet*s=getList(2);if(s){set_sheet_obj(s,pos,FIRE1_TEX,80,100,100);Alpha(s);s->state[0]=2;s->state[10]=0;s->state[11]=0;s->state[12]=32;s->state[13]=0;s->state[14]=0;s->state[16]=32;s->state[15]=32;s->update=set_fire;s->draw=draw_sheet;}}
void init_smoke_loop(void*pos){Sheet*s=getList(2);if(s){set_sheet_obj(s,pos,SMOKE1_TEX,80,500,500);Alpha(s);s->state[1]=1;s->state[0]=2;s->state[10]=0;s->state[11]=0;s->state[12]=32;s->state[13]=0;s->state[14]=0;s->state[16]=32;s->state[15]=32;s->update=set_smoke_loop;s->draw=draw_sheet;}}
void init_smoke(void*pos){Sheet*s=getList(2);if(s){float size=rand()*(1.0f/2147483648.0f)*20.0f+200.0f;set_sheet_obj(s,pos,SMOKE1_TEX,80,size,size);Alpha(s);s->state[0]=2;s->state[10]=32;s->state[11]=32;s->state[12]=64;s->state[13]=0;s->state[14]=0;s->state[16]=32;s->state[15]=32;s->update=set_smoke;s->draw=draw_sheet;}}
