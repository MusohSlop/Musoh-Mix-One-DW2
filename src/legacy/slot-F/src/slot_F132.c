/* Inferred sheet argument order uses the same EE register ABI as earlier independently reconstructed callers. */
typedef unsigned char u8;typedef unsigned long long u64;
typedef struct{u64 words[4],tag,flag;u8 pad[96];}Env;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct{u8 pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Env env[2];u8 pad1[144];float f[12];short state[56];void(*update)(void*);void(*draw)(void*);}Sheet;
#else
typedef struct{u8 pad[16];Env env[2];u8 pad1[144];float f[12];short state[56];void(*update)(void*);void(*draw)(void*);}Sheet;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*getList(int);extern void set_sheet_obj(void*,void*,u64,int,float,float),set_fire(void*),set_smoke(void*),set_smoke_loop(void*),draw_sheet(void*);extern u64 FIRE1_TEX,SMOKE1_TEX;extern int rand(void);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void*getList(int);extern void set_sheet_obj(void*,void*,float,float,u64,int),set_fire(void*),set_smoke(void*),set_smoke_loop(void*),draw_sheet(void*);extern u64 FIRE1_TEX,SMOKE1_TEX;extern int rand(void);
#endif
static inline void Alpha(Sheet*s){unsigned i=0;Env*p=s->env;s->state[5]=0;for(;i<2;i++,p++){if(p->flag)p->tag=636;else p->tag=620;}}
extern u64 RAMPIKA_TEX;extern void set_rambuPIKA(void*);
static inline void Pika(void*pos){Sheet*s=getList(2);if(s){set_sheet_obj(s,pos,200,200,RAMPIKA_TEX,128);Alpha(s);s->f[8]=2;s->f[9]=2;s->f[10]=2;s->f[11]=1;s->f[0]=0.001953125f;s->f[1]=0.50390625f;s->f[2]=0.001953125f;s->f[3]=0.99609375f;s->f[4]=0.248046875f;s->f[5]=0.50390625f;s->f[6]=0.248046875f;s->f[7]=0.99609375f;s->update=set_rambuPIKA;s->draw=draw_sheet;}}

typedef float Vector[4] __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20 on x86-64 */
typedef struct{u8 pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned short time,type;u8 pad1[12];Vector pos;}Effect;
#else
typedef struct{u8 pad[16];unsigned short time,type;u8 pad1[12];Vector pos;}Effect;
#endif
extern void GetViewRot(float*),rambu_poli(void*,int),init_rambuWA(void*,void*,int),UnlinkList(void*);
void set_effect_rambu_light(Effect*e){Vector rot={1.57079637f,0,0,1},view;GetViewRot(view);rot[1]=view[1]+1.57079637f;if(rot[1]>3.14159274f)rot[1]-=6.28318548f;else if(rot[1]<-3.14159274f)rot[1]+=6.28318548f;switch(e->time){case 1:rot[0]+=0.52359879f;Pika(e->pos);rambu_poli(e->pos,e->type);init_rambuWA(e->pos,rot,e->type);break;case 5:rot[0]-=0.52359879f;init_rambuWA(e->pos,rot,e->type);UnlinkList(e);return;}e->time++;}
