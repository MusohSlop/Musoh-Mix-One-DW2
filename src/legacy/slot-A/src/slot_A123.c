#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#include "dw2_native.h"
#endif
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef struct {int count;int pad[2];float value;} Ref;
typedef struct {unsigned int p;unsigned int flags;} Entry;
typedef struct {int count;Entry entries[1];} Model;
extern void*sceVif1PkReserve(void*,int);
extern void init_env_packet(void*,void*,int,int),sceVif1PkRef(void*,void*,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* the blocks drawn without the vector unit (port/src/native_stage.c) */
extern int dw2_native_ref(void*,const void*,unsigned int);
static __inline__ void refs(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;dw2_native_ref(packet,p+1,n);p=p+n+1;}}
#else
static __inline__ void refs(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;sceVif1PkRef(packet,p+1,n,0,0,0);p=p+n+1;}}
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union{u128 q;unsigned int w[4];}Quad;
extern char gVif1Packet[64],Brief_stgenv[96];extern Model*Stg_brief_objp;extern void sceVu0CopyMatrix(void*,void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void draw_briefing_stage(void*matrix,void*light,void*color){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;Model*m=Stg_brief_objp;Entry*e=m->entries;char*env=d2_reserve(packet,76);Quad*q;init_env_packet(env,matrix,0,0);*(unsigned int*)(env+288)=DW2_STAGE_BASE/* (the briefing map's program, by name: dw2_native.h) */;refs(e->flags&255,(Ref*)((char*)m+(int)e->p)/* (64-bit: the entry keeps its offset from the list, init_free_model_data) */,packet);sceVu0CopyMatrix(env+96,light);sceVu0CopyMatrix(env+224,color);*(float*)(env+144)=128.0f;(void)q;d2s_ref_zbuff(packet,Brief_stgenv);}  /* PC: the depth reset as the renderer's draws */
#else
void draw_briefing_stage(void*matrix,void*light,void*color){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;Model*m=Stg_brief_objp;Entry*e=m->entries;char*env=sceVif1PkReserve(packet,76);Quad*q;init_env_packet(env,matrix,0,0);*(unsigned int*)(env+288)=0x14000380;refs(e->flags&255,(Ref*)e->p,packet);sceVu0CopyMatrix(env+96,light);sceVu0CopyMatrix(env+224,color);*(float*)(env+144)=128.0f;q=sceVif1PkReserve(packet,4);q->q=(u128){0};q->w[0]=0x30000006;q->w[1]=(unsigned int)Brief_stgenv;}
#endif
