typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct { long long a, b; } Vec16;
typedef struct { u8 bytes[192]; } Node;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
#define NODE(name,extra) void *name(const void *self,s32 index) { s32 active=*(const s32 *)((const u8 *)self+0x150); const Node *base; self=(const u8 *)self+(active<<3); base=*(Node *const *)((const u8 *)self+0x130); return (u8 *)&base[index]+extra; }
#else
#define NODE(name,extra) void *name(const void *self,s32 index) { s32 active=*(const s32 *)((const u8 *)self+0x118); const Node *base; self=(const u8 *)self+(active<<2); base=*(Node *const *)((const u8 *)self+0x108); return (u8 *)&base[index]+extra; }
#endif
NODE(GetCurrentMatrix__C13CBaseModelObji,128)
NODE(GetNode__14CLightModelObji,0)
NODE(GetCurrentL2GMatrix__C13CBaseModelObji,0)
float GetScale__C16CCollisionObjectUi(const void *self,u32 i) { const u8 *base=*(const u8 *const *)((const u8 *)self+0x248); base+=(i<<2); return *(const float *)(base+0x10); }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
float GetScale__C24CCylinderCollisionObjectUi(const void *self,u32 i) { if(i==0) return *(const float *)(*(const u8 *const *)((const u8 *)self+0x248)+0x10); { struct Fields { u8 pad[0x258]; float radii[2]; }; return ((const struct Fields *)self)->radii[i-1]; } }
void SetRootMotion__9CHorseObjP11CMotionData(void *self,void *data) { struct Info { void *data; s32 first,last,flag; }; struct Info *p=(struct Info *)((u8 *)self+0x190); const u8 *header=*(const u8 **)data; p->data=data; p->last=*(const s32 *)(header+0x1c)-1; p->first=0; p->flag=0; }
void PutTo__9CClothObjP13CBaseModelObj(void *self,void *obj) { *(void **)((u8 *)self+0x78)=obj; *(s32 *)((u8 *)self+0x10104)=1; }
/* (the cloth record keeps its flags' offset from itself at 0x2c: include/141_ClothObj.h, DW2_REL32_IN) */
s32 IsVertexFixed__C9CClothObjUi(const void *self,u32 i) { const u8 *data=*(const u8 *const *)((const u8 *)self+0x70); const u8 *flags=data+*(const s32 *)(data+0x2c); return flags[i]&1; }
s32 IsNormalFixed__C9CClothObjUi(const void *self,u32 i) { const u8 *data=*(const u8 *const *)((const u8 *)self+0x70); const u8 *flags=data+*(const s32 *)(data+0x2c); return (flags[i]>>1)&1; }
void Free__14CEulerClothObji(void *self,s32 i) { u8 *base; self=(u8 *)self+0x18158; base=*(u8 **)self; base+=(i<<5); *(s32 *)(base+0x10)=3; }
void Fix__14CEulerClothObji(void *self,s32 i) { u8 *base; self=(u8 *)self+0x18158; base=*(u8 **)self; base+=(i<<5); *(s32 *)(base+0x10)=0; }
s32 GetDegreeOfFreedom__C14CEulerClothObji(const void *self,s32 i) { const u8 *base; self=(const u8 *)self+0x18158; base=*(const u8 *const *)self; base+=(i<<5); return *(const s32 *)(base+0x10); }
void *GetRestrictedDirection__C14CEulerClothObji(const void *self,s32 i) { const u8 *base; self=(const u8 *)self+0x18158; base=*(const u8 *const *)self; return (void *)(base+(i<<5)); }
void *GetCurrentG2WMatrix__C13CBaseModelObj(const void *self) { s32 i=*(const s32 *)((const u8 *)self+0x150); return (u8 *)self+0x70+(i<<6); }
void SetWind__14CEulerClothObjRC7CVector(void *self,const Vec16 *v) { u8 *base; self=(u8 *)self+0x18170; base=*(u8 **)self; *(Vec16 *)(base+0x20)=*v; }
void InitChunk__15CTextureManager(void *self) { short *p=(short *)((u8 *)self+0x10018); p[0xc]=-1; p[0xe]^=1; p[0xf]=1; }
#else
float GetScale__C24CCylinderCollisionObjectUi(const void *self,u32 i) { if(i==0) return *(const float *)(*(const u8 *const *)((const u8 *)self+0x248)+0x10); { struct Fields { u8 pad[0x250]; float radii[2]; }; return ((const struct Fields *)self)->radii[i-1]; } }
void SetRootMotion__9CHorseObjP11CMotionData(void *self,void *data) { struct Info { void *data; s32 first,last,flag; }; struct Info *p=(struct Info *)((u8 *)self+0x140); const u8 *header=*(const u8 **)data; p->data=data; p->last=*(const s32 *)(header+0x1c)-1; p->first=0; p->flag=0; }
void PutTo__9CClothObjP13CBaseModelObj(void *self,void *obj) { *(void **)((u8 *)self+0x64)=obj; *(s32 *)((u8 *)self+0x80b0)=1; }
s32 IsVertexFixed__C9CClothObjUi(const void *self,u32 i) { const u8 *data=*(const u8 *const *)((const u8 *)self+0x60); const u8 *flags=*(const u8 *const *)(data+0x2c); return flags[i]&1; }
s32 IsNormalFixed__C9CClothObjUi(const void *self,u32 i) { const u8 *data=*(const u8 *const *)((const u8 *)self+0x60); const u8 *flags=*(const u8 *const *)(data+0x2c); return (flags[i]>>1)&1; }
void Free__14CEulerClothObji(void *self,s32 i) { u8 *base; self=(u8 *)self+0xc0dc; base=*(u8 **)self; base+=(i<<5); *(s32 *)(base+0x10)=3; }
void Fix__14CEulerClothObji(void *self,s32 i) { u8 *base; self=(u8 *)self+0xc0dc; base=*(u8 **)self; base+=(i<<5); *(s32 *)(base+0x10)=0; }
s32 GetDegreeOfFreedom__C14CEulerClothObji(const void *self,s32 i) { const u8 *base; self=(const u8 *)self+0xc0dc; base=*(const u8 *const *)self; base+=(i<<5); return *(const s32 *)(base+0x10); }
void *GetRestrictedDirection__C14CEulerClothObji(const void *self,s32 i) { const u8 *base; self=(const u8 *)self+0xc0dc; base=*(const u8 *const *)self; return (void *)(base+(i<<5)); }
void *GetCurrentG2WMatrix__C13CBaseModelObj(const void *self) { s32 i=*(const s32 *)((const u8 *)self+0x118); return (u8 *)self+0x60+(i<<6); }
void SetWind__14CEulerClothObjRC7CVector(void *self,const Vec16 *v) { u8 *base; self=(u8 *)self+0xc0e8; base=*(u8 **)self; *(Vec16 *)(base+0x10)=*v; }
void InitChunk__15CTextureManager(void *self) { short *p=(short *)((u8 *)self+0x8000); p[0xc]=-1; p[0xe]^=1; p[0xf]=1; }
#endif
void Unit__7CVector(void *self) { float *v=(float *)self; v[0]=0; v[1]=0; v[2]=1; v[3]=1; }
void SetLightColor__13CLightManagerifff(void *self,s32 i,float r,float g,float b) { float *v; self=(u8 *)self+0x60; self=(u8 *)self+(i<<4); v=(float *)self; v[0]=r;v[1]=g;v[2]=b; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void Reset__9CClothObj(void *self) { *(s32 *)((u8 *)self+0x10104)=1; }
void SetFrameBuffEffectInfo__9CEffect2DUcUci(void *self,u8 i,u8 value,s32 info) { struct Fields { u8 pad[0x70]; u8 values[4]; s32 infos[4]; }; struct Fields *p=(struct Fields *)self; p->values[i]=value; p->infos[i]=info; }
void SetInteraction__14CEulerClothObjP17CEulerInteraction(void *self,void *interaction) { struct Fields { void *interactions[4096]; s32 count; }; struct Fields *p; self=(u8 *)self+0x18170; p=(struct Fields *)self; p->interactions[p->count++]=interaction; }
#else
void Reset__9CClothObj(void *self) { *(s32 *)((u8 *)self+0x80b0)=1; }
void SetFrameBuffEffectInfo__9CEffect2DUcUci(void *self,u8 i,u8 value,s32 info) { struct Fields { u8 pad[0x60]; u8 values[4]; s32 infos[4]; }; struct Fields *p=(struct Fields *)self; p->values[i]=value; p->infos[i]=info; }
void SetInteraction__14CEulerClothObjP17CEulerInteraction(void *self,void *interaction) { struct Fields { void *interactions[4096]; s32 count; }; struct Fields *p; self=(u8 *)self+0xc0e8; p=(struct Fields *)self; p->interactions[p->count++]=interaction; }
#endif
