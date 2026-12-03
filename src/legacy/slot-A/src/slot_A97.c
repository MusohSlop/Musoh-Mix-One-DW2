#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef struct {int count;int pad[2];float value;} Ref;
typedef struct {Ref*p;unsigned int flags;} Entry;
typedef struct {int count;Entry entries[1];} Model;
extern void*sceVif1PkReserve(void*,int);
extern void init_env_packet(void*,int,int,int),sceVif1PkRef(void*,void*,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* the blocks drawn without the vector unit (port/src/native_stage.c) */
extern int dw2_native_ref(void*,const void*,unsigned int);
static __inline__ void refs(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;dw2_native_ref(packet,p+1,n);p=p+n+1;}}
#else
static __inline__ void refs(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;sceVif1PkRef(packet,p+1,n,0,0,0);p=p+n+1;}}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): a water record's objects stay the file's offset from Stg_wtrp (init_water_object) */
typedef struct {char pad[24];unsigned int p;unsigned int flags;} Water;
extern char*Stg_wtrp;
void draw_water_object_one(void*packet,Water*water,int mode){Water*p=water+1;int i;if(!mode)p=water;if(!p->flags)return;if(!mode)refs(p->flags&255,DW2_FILE_PTR(Ref,Stg_wtrp,p->p),packet);else for(i=0;i<2;i++,p++)if(p->flags)refs(p->flags&255,DW2_FILE_PTR(Ref,Stg_wtrp,p->p),packet);}
#else
typedef struct {char pad[24];Ref*p;unsigned int flags;} Water;
void draw_water_object_one(void*packet,Water*water,int mode){Water*p=water+1;int i;if(!mode)p=water;if(!p->flags)return;if(!mode)refs(p->flags&255,p->p,packet);else for(i=0;i<2;i++,p++)if(p->flags)refs(p->flags&255,p->p,packet);}
#endif
