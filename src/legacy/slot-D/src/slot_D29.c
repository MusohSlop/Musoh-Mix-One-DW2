extern void *Stg_basep,*Stg_objp,*Stg_free_objp,*Stg_tanip,*Stg_vanip,*Stg_wtrp;
extern void free(void *);
void release_stage(void){free(Stg_basep);if(Stg_objp)free(Stg_objp);if(Stg_free_objp)free(Stg_free_objp);if(Stg_tanip)free(Stg_tanip);if(Stg_vanip)free(Stg_vanip);if(Stg_wtrp)free(Stg_wtrp);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): its list node's pointers named, its data 16-aligned at
   0x20, its callback at 0x80 on x86-64 */
struct Fog29 {unsigned char pad0[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned short count;unsigned char pad1[4];unsigned short param;unsigned char pad2[76];char dw2_pad64[__SIZEOF_POINTER__ == 8 ? 12 : 0];void(*func)(void*);};
#else
struct Fog29 {unsigned char pad0[16];unsigned short count;unsigned char pad1[4];unsigned short param;unsigned char pad2[76];void(*func)(void*);};
#endif
extern struct Fog29 *getList(int);
extern void InitEventFog21(void *),InitEventFog74(void *);
void g_InitEventPolyFog(int type,int parameter){struct Fog29 *p=getList(4);if(p){p->param=parameter;if(type==2)p->func=InitEventFog21;else p->func=InitEventFog74;p->count=1;}}
struct Thunder29 {unsigned char pad[0x204];int a,b;};
extern struct Thunder29 _sThunderInfo;
extern unsigned char _byStgEfctSEID;
extern void msSeOffIdEnv(int,unsigned char);
void g_StopStgEfctAllSE(void){if(_byStgEfctSEID!=255){msSeOffIdEnv(0,_byStgEfctSEID);if(_byStgEfctSEID==10)msSeOffIdEnv(0,_byStgEfctSEID+1);_byStgEfctSEID=255;}if(_sThunderInfo.a){msSeOffIdEnv(0,8);_sThunderInfo.a=0;}if(_sThunderInfo.b){msSeOffIdEnv(0,9);_sThunderInfo.b=0;}}
struct Weapon29 {unsigned char pad0[8];void *base;unsigned char pad1[4];void *model;unsigned char pad2[12];};
extern struct Weapon29 gModelWeapon[25];
void ReleaseWeaponModel(void){int i;struct Weapon29 *p=gModelWeapon;if(p->base)free(p->base);for(i=24;i>=0;i--,p++){if(p->model)free(p->model);}}
