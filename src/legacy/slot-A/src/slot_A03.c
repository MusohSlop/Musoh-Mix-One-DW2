typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct { long long a, b; } Vec16;
#define PUSH(name, mask) s32 name(const void *self) { return (*(const s32 *)((const u8 *)self+0x120)&(mask)) && !(*(const s32 *)((const u8 *)self+0x12c)&(mask)); }
PUSH(IsPushShikaku__6CKzPad,0x80)
PUSH(IsPushSelect__6CKzPad,0x100)
PUSH(IsPushSankaku__6CKzPad,0x10)
PUSH(IsPushBatsu__6CKzPad,0x40)
PUSH(IsPushL1__6CKzPad,4)
PUSH(IsPushMaru__6CKzPad,0x20)
PUSH(IsPushR2__6CKzPad,2)
s32 IsPushL2__6CKzPad(const void *self) { s32 result=0; if (*(const s32 *)((const u8 *)self+0x120)&1) result=(*(const s32 *)((const u8 *)self+0x12c)^1)&1; return result; }
PUSH(IsPushR1__6CKzPad,8)
PUSH(IsPushStart__6CKzPad,0x800)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void AttachHorse__9CHumanObjP9CHorseObj(void *self, void *horse) { *(void **)((u8 *)self+0x4d0)=horse; *(s32 *)((u8 *)self+0xf8)=1; *(void **)((u8 *)self+0xf0)=horse; }
#else
void AttachHorse__9CHumanObjP9CHorseObj(void *self, void *horse) { *(void **)((u8 *)self+0x3d0)=horse; *(s32 *)((u8 *)self+0xe4)=1; *(void **)((u8 *)self+0xe0)=horse; }
#endif
#define ARRAY16(name,off) void *name(const void *self,u32 index) { self=(const u8 *)self+(off); return &(*(Vec16 *const *)self)[index]; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
ARRAY16(GetPosition__C9CClothObjUi,0x100b0)
ARRAY16(GetPosition__9CClothObjUi,0x100b0)
ARRAY16(GetVelocity__C9CClothObjUi,0x100e0)
ARRAY16(GetVelocity__9CClothObjUi,0x100e0)
ARRAY16(GetNormal__C9CClothObjUi,0x100c8)
ARRAY16(GetNormal__9CClothObjUi,0x100c8)
ARRAY16(GetForce__C14CEulerClothObji,0x18140)
ARRAY16(GetForce__14CEulerClothObji,0x18140)
#else
ARRAY16(GetPosition__C9CClothObjUi,0x8080)
ARRAY16(GetPosition__9CClothObjUi,0x8080)
ARRAY16(GetVelocity__C9CClothObjUi,0x8098)
ARRAY16(GetVelocity__9CClothObjUi,0x8098)
ARRAY16(GetNormal__C9CClothObjUi,0x808c)
ARRAY16(GetNormal__9CClothObjUi,0x808c)
ARRAY16(GetForce__C14CEulerClothObji,0xc0d0)
ARRAY16(GetForce__14CEulerClothObji,0xc0d0)
#endif
#define SETVEC(name,off) void name(void *self,u32 index,const Vec16 *v) { Vec16 *base; self=(u8 *)self+(off); base=*(Vec16 **)self; base+=index; *base=*v; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
SETVEC(SetPosition__9CClothObjUiRC7CVector,0x100b0)
SETVEC(SetVelocity__9CClothObjUiRC7CVector,0x100e0)
SETVEC(SetNormal__9CClothObjUiRC7CVector,0x100c8)
SETVEC(SetForce__14CEulerClothObjiRC7CVector,0x18140)
void SetWind__23CEulerGlobalInteractionRC7CVector(void *self,const Vec16 *v) { *(Vec16 *)((u8 *)self+0x20)=*v; }
void AttachCloth__9CHumanObjP9CClothObj(void *self,void *cloth) { struct Fields { u8 pad[0x4d8]; void *cloth[4]; s32 count; }; struct Fields *p=(struct Fields *)self; p->cloth[p->count++]=cloth; }
void *__Q213CBaseModelObj11SMotionInfo(void *self) { *(void **)self=0; *(s32 *)((u8 *)self+16)=0; *(s32 *)((u8 *)self+12)=0; *(s32 *)((u8 *)self+8)=0; return self; }
#else
SETVEC(SetPosition__9CClothObjUiRC7CVector,0x8080)
SETVEC(SetVelocity__9CClothObjUiRC7CVector,0x8098)
SETVEC(SetNormal__9CClothObjUiRC7CVector,0x808c)
SETVEC(SetForce__14CEulerClothObjiRC7CVector,0xc0d0)
void SetWind__23CEulerGlobalInteractionRC7CVector(void *self,const Vec16 *v) { *(Vec16 *)((u8 *)self+0x10)=*v; }
void AttachCloth__9CHumanObjP9CClothObj(void *self,void *cloth) { struct Fields { u8 pad[0x3d4]; void *cloth[4]; s32 count; }; struct Fields *p=(struct Fields *)self; p->cloth[p->count++]=cloth; }
void *__Q213CBaseModelObj11SMotionInfo(void *self) { *(s32 *)self=0; *(s32 *)((u8 *)self+12)=0; *(s32 *)((u8 *)self+8)=0; *(s32 *)((u8 *)self+4)=0; return self; }
#endif
void *__Q26CKzPad5SInfo(void *self) { *(s32 *)self=0; *(s32 *)((u8 *)self+4)=0; *((u8 *)self+11)=0; *((u8 *)self+10)=0; *((u8 *)self+9)=0; *((u8 *)self+8)=0; return self; }
void Translate__8CBaseObjfff(void *self,float x,float y,float z) { float *v=(float *)((u8 *)self+0x40); v[0]=x; v[1]=y; v[2]=z; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void SetLoadColor__9CEffect2DUcUcUcUc(void *self,u8 r,u8 g,u8 b,u8 a) { *((u8 *)self+0x88)=r; *((u8 *)self+0x89)=g; *((u8 *)self+0x8a)=b; *((u8 *)self+0x8b)=a; }
float GetSquareOfRadius__C24CCylinderCollisionObjectUi(const void *self,u32 i) { float r; self=(const u8 *)self+(i<<2); r=*(const float *)((const u8 *)self+0x258); return r*r; }
#else
void SetLoadColor__9CEffect2DUcUcUcUc(void *self,u8 r,u8 g,u8 b,u8 a) { *((u8 *)self+0x78)=r; *((u8 *)self+0x79)=g; *((u8 *)self+0x7a)=b; *((u8 *)self+0x7b)=a; }
float GetSquareOfRadius__C24CCylinderCollisionObjectUi(const void *self,u32 i) { float r; self=(const u8 *)self+(i<<2); r=*(const float *)((const u8 *)self+0x250); return r*r; }
#endif
s32 GetFileSize__Q22FU5CFile(const void *self) { const s32 *p=*(const s32 *const *)((const u8 *)self+0x20); if (p) return *((const s32 *)self+1); return 0; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void SetFade__9CEffect2Di(void *self,s32 mode) { *(s32 *)((u8 *)self+0x98)=mode; if(mode==4) *(s32 *)((u8 *)self+0x94)=255; else *(s32 *)((u8 *)self+0x94)=168; }
#else
void SetFade__9CEffect2Di(void *self,s32 mode) { *(s32 *)((u8 *)self+0x88)=mode; if(mode==4) *(s32 *)((u8 *)self+0x84)=255; else *(s32 *)((u8 *)self+0x84)=168; }
#endif
