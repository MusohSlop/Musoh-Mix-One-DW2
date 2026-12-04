typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
s32 GetVertexNum__C9CClothObj(const void *self) { return *(const s32 *)((const u8 *)*(void *const *)((const u8 *)self + 0x70) + 0x10); }
void SetAccel__10CPlaneObj2ff(void *self, float x, float y) { *(float *)((u8 *)self + 0x80) = x; *(float *)((u8 *)self + 0x84) = y; }
void *__Q28CTexture7SRegEnv(void *self) { *(void **)((u8 *)self + 0x60) = 0; *(void **)((u8 *)self + 0x68) = 0; return self; }
#else
s32 GetVertexNum__C9CClothObj(const void *self) { return *(const s32 *)((const u8 *)*(void *const *)((const u8 *)self + 0x60) + 0x10); }
void SetAccel__10CPlaneObj2ff(void *self, float x, float y) { *(float *)((u8 *)self + 0x6c) = x; *(float *)((u8 *)self + 0x70) = y; }
void *__Q28CTexture7SRegEnv(void *self) { *(s32 *)((u8 *)self + 0x60) = 0; *(s32 *)((u8 *)self + 0x64) = 0; return self; }
#endif
float GetMass__14CEulerClothObjUi(const void *self, u32 index) { (void)self; (void)index; return 1.0f; }
float GetCylinderLength__C24CCylinderCollisionObject(const void *self) { return *(const float *)((const u8 *)*(void *const *)((const u8 *)self + 0x248) + 0x10); }
void SetAmbientColor__13CLightManagerfff(void *self, float r, float g, float b) { *(float *)((u8 *)self + 0x90) = r; *(float *)((u8 *)self + 0x94) = g; *(float *)((u8 *)self + 0x98) = b; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
float GetRadius__C24CCylinderCollisionObjectUi(const void *self, u32 index) { self = (const u8 *)self + (index << 2); return *(const float *)((const u8 *)self + 0x258); }
void *__7CWinDib(void *self) { *(void **)((u8 *)self + 0x428) = 0; return self; }
void *GetRightWeapon__9CHumanObj(void *self) { void *weapon = (u8 *)self + 0x1b0; return *((u8 *)weapon + 0x56) ? weapon : 0; }
void *GetLeftWeapon__9CHumanObj(void *self) { void *weapon = (u8 *)self + 0x340; return *((u8 *)weapon + 0x56) ? weapon : 0; }
void *GetTexture__15CTextureManageri(void *self, s32 index) { self = (u8 *)self + ((u32)index << 3); return *(void **)self; }
#else
float GetRadius__C24CCylinderCollisionObjectUi(const void *self, u32 index) { self = (const u8 *)self + (index << 2); return *(const float *)((const u8 *)self + 0x250); }
void *__7CWinDib(void *self) { *(s32 *)((u8 *)self + 0x428) = 0; return self; }
void *GetRightWeapon__9CHumanObj(void *self) { void *weapon = (u8 *)self + 0x150; return *((u8 *)weapon + 0x56) ? weapon : 0; }
void *GetLeftWeapon__9CHumanObj(void *self) { void *weapon = (u8 *)self + 0x290; return *((u8 *)weapon + 0x56) ? weapon : 0; }
void *GetTexture__15CTextureManageri(void *self, s32 index) { self = (u8 *)self + ((u32)index << 2); return *(void **)self; }
#endif
void *GetTexInfo__8CTexture(void *self) { return (u8 *)*(void **)self + 0x10; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void Attach__13CBaseModelObjP13CBaseModelObji(void *self, void *parent, s32 index) { *(void **)((u8 *)self + 0xf0) = parent; *(s32 *)((u8 *)self + 0xf8) = index; }
void SetSmokeColor__9CEffect3DUcUcUc(void *self, u8 r, u8 g, u8 b) { *((u8 *)self + 0x8010) = r; *((u8 *)self + 0x8011) = g; *((u8 *)self + 0x8012) = b; }
#else
void Attach__13CBaseModelObjP13CBaseModelObji(void *self, void *parent, s32 index) { *(void **)((u8 *)self + 0xe0) = parent; *(s32 *)((u8 *)self + 0xe4) = index; }
void SetSmokeColor__9CEffect3DUcUcUc(void *self, u8 r, u8 g, u8 b) { *((u8 *)self + 0x7d80) = r; *((u8 *)self + 0x7d81) = g; *((u8 *)self + 0x7d82) = b; }
#endif
