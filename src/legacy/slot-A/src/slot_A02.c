typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
s32 GetVertexNum__C9CClothObj(const void *self) { return *(const s32 *)((const u8 *)*(void *const *)((const u8 *)self + 0x60) + 0x10); }
void SetAccel__10CPlaneObj2ff(void *self, float x, float y) { *(float *)((u8 *)self + 0x6c) = x; *(float *)((u8 *)self + 0x70) = y; }
void *__Q28CTexture7SRegEnv(void *self) { *(s32 *)((u8 *)self + 0x60) = 0; *(s32 *)((u8 *)self + 0x64) = 0; return self; }
float GetMass__14CEulerClothObjUi(const void *self, u32 index) { (void)self; (void)index; return 1.0f; }
float GetCylinderLength__C24CCylinderCollisionObject(const void *self) { return *(const float *)((const u8 *)*(void *const *)((const u8 *)self + 0x248) + 0x10); }
void SetAmbientColor__13CLightManagerfff(void *self, float r, float g, float b) { *(float *)((u8 *)self + 0x90) = r; *(float *)((u8 *)self + 0x94) = g; *(float *)((u8 *)self + 0x98) = b; }
float GetRadius__C24CCylinderCollisionObjectUi(const void *self, u32 index) { self = (const u8 *)self + (index << 2); return *(const float *)((const u8 *)self + 0x250); }
void *__7CWinDib(void *self) { *(s32 *)((u8 *)self + 0x428) = 0; return self; }
void *GetRightWeapon__9CHumanObj(void *self) { void *weapon = (u8 *)self + 0x150; return *((u8 *)weapon + 0x56) ? weapon : 0; }
void *GetLeftWeapon__9CHumanObj(void *self) { void *weapon = (u8 *)self + 0x290; return *((u8 *)weapon + 0x56) ? weapon : 0; }
void *GetTexture__15CTextureManageri(void *self, s32 index) { self = (u8 *)self + ((u32)index << 2); return *(void **)self; }
void *GetTexInfo__8CTexture(void *self) { return (u8 *)*(void **)self + 0x10; }
void Attach__13CBaseModelObjP13CBaseModelObji(void *self, void *parent, s32 index) { *(void **)((u8 *)self + 0xe0) = parent; *(s32 *)((u8 *)self + 0xe4) = index; }
void SetSmokeColor__9CEffect3DUcUcUc(void *self, u8 r, u8 g, u8 b) { *((u8 *)self + 0x7d80) = r; *((u8 *)self + 0x7d81) = g; *((u8 *)self + 0x7d82) = b; }
