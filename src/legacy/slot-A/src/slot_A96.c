#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef struct {int count;int pad[2];float value;} Ref;
typedef struct {Ref*p;unsigned int flags;} Entry;
typedef struct {int count;Entry entries[1];} Model;
extern void*sceVif1PkReserve(void*,int);
extern void init_env_packet(void*,int,int,int),sceVif1PkRef(void*,void*,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int dw2_native_ref(void*,const void*,unsigned int);   /* (the stage natives: port/src/native_stage.c) */
static __inline__ void refs(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;dw2_native_ref(packet,p+1,n);p=p+n+1;}}
#else
static __inline__ void refs(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;sceVif1PkRef(packet,p+1,n,0,0,0);p=p+n+1;}}
#endif
unsigned int draw_free_object_VU1(void*packet,void*env,Model*model){int i,count=model->count;Entry*e=model->entries;unsigned int result=0;float value=0.0f;if(e->flags&0x80000000)result=e->flags>>8;for(i=0;i<count;i++,e++){if(!(e->flags&0x30000000)){Ref*r=e->p;value=r->value;refs(e->flags&255,r,packet);}}*(float*)((char*)env+144)=value;return result;}
