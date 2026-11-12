typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
void SetCollision__9CClothObjb(void *self,s32 enabled) { if(enabled && !*(s32 *)((u8 *)self+0x80b4)) *(s32 *)((u8 *)self+0x80b0)=1; *(s32 *)((u8 *)self+0x80b4)=enabled; }
void *GetTexEnv__15CTextureManageri(void *self,s32 i) { short active=*(short *)((u8 *)self+0x801c); void *tex; self=(u8 *)self+(i<<2);tex=*(void **)self;return (u8 *)tex+0x10+active*112; }
void SetSunColor__9CEffect3DPUc(void *self,const u8 *color) { self=(u8 *)self+0x8000; *((u8 *)self+0x4d6a)=color[0];*((u8 *)self+0x4d6b)=color[1];*((u8 *)self+0x4d6c)=color[2];*((u8 *)self+0x4d6d)=color[3]; }
void AddTranslate__8CBaseObjfff(void *self,float x,float y,float z) { float *v=(float *)((u8 *)self+0x40); v[0]+=x;v[1]+=y;v[2]+=z; }
void Update__10CPlaneObj2(void *self) { s32 i=1; float *p=(float *)((u8 *)self+0x64); do { p[0]+=p[2];if(p[0]>1.0f)p[0]-=1.0f;++p; }while(--i>=0); }
void SetObjectForLenzflare__9CEffect3DP13CBaseModelObjUc(void *self,void *obj,u8 id) { struct Fields { u8 pad[0x4d34];s32 count;void *objects[10];u8 ids[10]; };struct Fields *p=(struct Fields *)((u8 *)self+0x8000);s32 n=p->count;if(n<10){p->objects[n]=obj;p->ids[n]=id;p->count=n+1;} }
void SetSmokeObj__9CEffect3DP13CBaseModelObjUc(void *self,void *obj,u8 id) { struct Item {void *obj;u8 id;u8 pad[75];}; s32 *count=(s32 *)((u8 *)self+0x25f8);struct Item *item=(struct Item *)((u8 *)self+(*count*80+0x7100));item->obj=obj;item->id=id;if(*count<39)++*count;else *count=0; }
