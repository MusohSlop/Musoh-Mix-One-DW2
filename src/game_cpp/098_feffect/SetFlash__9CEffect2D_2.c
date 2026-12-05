/* Candidate C reconstructed from named ELF functions; exactness is checker-owned. */
#include "region.h"
typedef signed int s32;
typedef unsigned char u8;
typedef signed short s16;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the members at their x86-64 offsets (the classes' layouts as the C++ units compile them,
   tools/pc_port/m64_views.py); a pointer member is read and written whole */
#define GETP(name, off) void *name(const void *self) { return *(void *const *)((const u8 *)self + (off)); }
#define SETP(name, off) void name(void *self, void *value) { *(void **)((u8 *)self + (off)) = value; }
#define CLEARP(name, off) void name(void *self) { *(void **)((u8 *)self + (off)) = 0; }
#define GET32(name, off) s32 name(const void *self) { return *(const s32 *)((const u8 *)self + (off)); }
#define SET32(name, off) void name(void *self, s32 value) { *(s32 *)((u8 *)self + (off)) = value; }
#define SET8(name, off) void name(void *self, u8 value) { *((u8 *)self + (off)) = value; }
#define CLEAR32(name, off) void name(void *self) { *(s32 *)((u8 *)self + (off)) = 0; }
GET32(IsActive__C13CBaseModelObj, 0x154)
GETP(GetClothData__C9CClothObj, 0x70)
GET32(GetClothNum__C9CHumanObj, 0x4f8)
SET32(SetActive__13CBaseModelObjb, 0x154)
void SetTextureID__8CBaseObji(void *self, s32 value) { *(s16 *)((u8 *)self + 0x54) = (s16)value; }
GETP(GetMotionData__13CBaseModelObj, 0x100)
GETP(GetModelData__13CBaseModelObj, 0x148)
CLEARP(Detach__13CBaseModelObj, 0xf0)
CLEAR32(DetachCloth__9CHumanObj, 0x4f8)
GETP(GetParentObjPtr__C9CClothObj, 0x78)
SET8(SetSmokeAutoMove__9CEffect3DUc, 0x260c)
SET8(SetValid__8CBaseObjb, 0x57)
SET32(SetScaleNum__9CEffect2Di, 0x90)
SET32(SetVisible__12CFixModelObjb, 0x48)
GETP(GetEnvPrimTable__14CLightModelObj, 0x170)
SET8(SetVisible__8CBaseObjb, 0x56)
SETP(SetModelData__13CBaseModelObjP10CModelData, 0x148)
SET32(SetScissoring__12CFixModelObjb, 0x4c)
SET32(SetCurrentFrame__13CBaseModelObji, 0x110)
SET8(SetShadowing__8CBaseObjb, 0x58)
GET32(GetTexNum__15CTextureManager, 0x8000)
SETP(SetModelData__12CFixModelObjP10CModelData, 0x40)
SET32(SetTextureID__13CFixModelObj2i, 0x60)
GETP(GetModelData__12CFixModelObj, 0x40)
GET32(IsAlias__10CSdfReader, 0x8)
SET8(SetSparkType__9CEffect3DUc, 0x2600)
s32 GetTextureID__C8CBaseObj(const void *self) { return *(const s16 *)((const u8 *)self + 0x54); }
GET32(IsVisible__C12CFixModelObj, 0x48)
GET32(IsScissoring__12CFixModelObj, 0x4c)
#define RETURN_SELF(name) void *name(void *self) { return self; }
#define RETURN_ARG(name) void *name(void *self, void *arg) { (void)self; return arg; }
#define NOOP(name) void name(void *self) { (void)self; }
#define ADDRESS(name, off) void *name(void *self) { return (u8 *)self + (off); }
#define BOOL8(name, off) s32 name(const void *self) { return *((const u8 *)self + (off)) != 0; }
RETURN_ARG(AddChunkNormalPacket__9CEffect2DPUiP15CTextureManager)
NOOP(Finish__8CScene00)
RETURN_SELF(AddChunk__2CSPUiP9CModelObjPQ210CModelData9SPrimDatai)
void ChangeActiveBuff__7CSprite(void *self) { *(s32 *)((u8 *)self + 0xf4) ^= 1; }
s32 IsInitialized__8CScene00(const void *self) { return *(const s32 *)((const u8 *)self + 8) == 3; }
RETURN_SELF(__opRA3_f__7CVector)
RETURN_ARG(AddChunkNormalPacket__9CEffect3DPUiP15CTextureManager)
GET32(IsActive__C9CClothObj, 0x100fc)
BOOL8(IsValid__C8CBaseObj, 0x57)
BOOL8(IsShadowing__C8CBaseObj, 0x58)
RETURN_ARG(AddChunkAlphaPacket__9CHumanObjPUiP15CTextureManager)
ADDRESS(GetTransVector__8CBaseObj, 0x40)
#if DW2_REGION >= DW2_REGION_EU
void SetFlash__9CEffect2D(void *self) { *((u8 *)self + 0x8f) = 0x5f; }
#else
void SetFlash__9CEffect2D(void *self) { *((u8 *)self + 0x8f) = 0x60; }
#endif
SET32(SetSunDisp__9CEffect3Di, 0xd070)
void AddScale__8CBaseObjf(void *self, float value) { *(float *)((u8 *)self + 0x50) += value; }
RETURN_ARG(AddChunkNormalPacket__6CLocusPUiP15CTextureManager)
ADDRESS(GetMotionInfo__13CBaseModelObj, 0x100)
RETURN_ARG(AddChunkShadowPacket__8CBaseObjPUiPA3_f)
BOOL8(IsVisible__C8CBaseObj, 0x56)
NOOP(Close__Q22FU5CFile)
void ClearFade__9CEffect2D(void *self) { *(s32 *)((u8 *)self + 0x94) = -1; }
RETURN_SELF(GetRotMatrix__8CBaseObj)
SET32(SetCalcPerFrame__14CEulerClothObji, 0x20188)
RETURN_SELF(__opRA3_A3_f__7CMatrix)
s32 GetActiveBuff__15CTextureManager(const void *self) { return *(const s16 *)((const u8 *)self + 0x10034); }
ADDRESS(GetMotionInfo2__9CHumanObj, 0x190)
BOOL8(GetVisible__C8CBaseObj, 0x56)
GET32(GetEffectTexNum__13CM2TexManager, 0x1004c)
RETURN_SELF(GetMatrix__12CFixModelObj)
RETURN_ARG(AddChunkAlphaPacket__10CPlaneObj2PUiP15CTextureManager)
RETURN_ARG(AddChunkAlphaPacket__9CEffect2DPUiP15CTextureManager)
void Scale__8CBaseObjf(void *self, float value) { *(float *)((u8 *)self + 0x50) = value; }
GET32(GetCalcPerFrame__C14CEulerClothObj, 0x20188)
NOOP(CheckConsistency__9CClothObj)
GET32(GetRefTexID__13CM2TexManager, 0x10048)
ADDRESS(GetRootMotionInfo__9CHorseObj, 0x190)
float GetScale__C8CBaseObj(const void *self) { return *(const float *)((const u8 *)self + 0x50); }
#else
#define GET32(name, off) s32 name(const void *self) { return *(const s32 *)((const u8 *)self + (off)); }
#define SET32(name, off) void name(void *self, s32 value) { *(s32 *)((u8 *)self + (off)) = value; }
#define SET8(name, off) void name(void *self, u8 value) { *((u8 *)self + (off)) = value; }
#define CLEAR32(name, off) void name(void *self) { *(s32 *)((u8 *)self + (off)) = 0; }
GET32(IsActive__C13CBaseModelObj, 0x11c)
GET32(GetClothData__C9CClothObj, 0x60)
GET32(GetClothNum__C9CHumanObj, 0x3e4)
SET32(SetActive__13CBaseModelObjb, 0x11c)
void SetTextureID__8CBaseObji(void *self, s32 value) { *(s16 *)((u8 *)self + 0x54) = (s16)value; }
GET32(GetMotionData__13CBaseModelObj, 0xe8)
GET32(GetModelData__13CBaseModelObj, 0x114)
CLEAR32(Detach__13CBaseModelObj, 0xe0)
CLEAR32(DetachCloth__9CHumanObj, 0x3e4)
GET32(GetParentObjPtr__C9CClothObj, 0x64)
SET8(SetSmokeAutoMove__9CEffect3DUc, 0x25fc)
SET8(SetValid__8CBaseObjb, 0x57)
SET32(SetScaleNum__9CEffect2Di, 0x80)
SET32(SetVisible__12CFixModelObjb, 0x44)
GET32(GetEnvPrimTable__14CLightModelObj, 0x130)
SET8(SetVisible__8CBaseObjb, 0x56)
SET32(SetModelData__13CBaseModelObjP10CModelData, 0x114)
SET32(SetScissoring__12CFixModelObjb, 0x48)
SET32(SetCurrentFrame__13CBaseModelObji, 0xf4)
SET8(SetShadowing__8CBaseObjb, 0x58)
GET32(GetTexNum__15CTextureManager, 0x4000)
SET32(SetModelData__12CFixModelObjP10CModelData, 0x40)
SET32(SetTextureID__13CFixModelObj2i, 0x50)
GET32(GetModelData__12CFixModelObj, 0x40)
GET32(IsAlias__10CSdfReader, 0x4)
SET8(SetSparkType__9CEffect3DUc, 0x25f0)
s32 GetTextureID__C8CBaseObj(const void *self) { return *(const s16 *)((const u8 *)self + 0x54); }
GET32(IsVisible__C12CFixModelObj, 0x44)
GET32(IsScissoring__12CFixModelObj, 0x48)
#define RETURN_SELF(name) void *name(void *self) { return self; }
#define RETURN_ARG(name) void *name(void *self, void *arg) { (void)self; return arg; }
#define NOOP(name) void name(void *self) { (void)self; }
#define ADDRESS(name, off) void *name(void *self) { return (u8 *)self + (off); }
#define BOOL8(name, off) s32 name(const void *self) { return *((const u8 *)self + (off)) != 0; }
RETURN_ARG(AddChunkNormalPacket__9CEffect2DPUiP15CTextureManager)
NOOP(Finish__8CScene00)
RETURN_SELF(AddChunk__2CSPUiP9CModelObjPQ210CModelData9SPrimDatai)
void ChangeActiveBuff__7CSprite(void *self) { *(s32 *)((u8 *)self + 0xf4) ^= 1; }
s32 IsInitialized__8CScene00(const void *self) { return *(const s32 *)((const u8 *)self + 4) == 3; }
RETURN_SELF(__opRA3_f__7CVector)
RETURN_ARG(AddChunkNormalPacket__9CEffect3DPUiP15CTextureManager)
GET32(IsActive__C9CClothObj, 0x80a8)
BOOL8(IsValid__C8CBaseObj, 0x57)
BOOL8(IsShadowing__C8CBaseObj, 0x58)
RETURN_ARG(AddChunkAlphaPacket__9CHumanObjPUiP15CTextureManager)
ADDRESS(GetTransVector__8CBaseObj, 0x40)
/* EU (SLES_500.57): the flash alpha falls 5 a frame (Update__9CEffect2D), so it starts at 95, a multiple of 5 (US/JP 96, step 4). */
#if DW2_REGION >= DW2_REGION_EU
void SetFlash__9CEffect2D(void *self) { *((u8 *)self + 0x7f) = 0x5f; }
#elif DW2_REGION >= DW2_REGION_US
void SetFlash__9CEffect2D(void *self) { *((u8 *)self + 0x7f) = 0x60; }
#else
void SetFlash__9CEffect2D(void *self) { *((u8 *)self + 0x7f) = 0x60; }
#endif
SET32(SetSunDisp__9CEffect3Di, 0xcd30)
void AddScale__8CBaseObjf(void *self, float value) { *(float *)((u8 *)self + 0x50) += value; }
RETURN_ARG(AddChunkNormalPacket__6CLocusPUiP15CTextureManager)
ADDRESS(GetMotionInfo__13CBaseModelObj, 0xe8)
RETURN_ARG(AddChunkShadowPacket__8CBaseObjPUiPA3_f)
BOOL8(IsVisible__C8CBaseObj, 0x56)
NOOP(Close__Q22FU5CFile)
void ClearFade__9CEffect2D(void *self) { *(s32 *)((u8 *)self + 0x84) = -1; }
RETURN_SELF(GetRotMatrix__8CBaseObj)
SET32(SetCalcPerFrame__14CEulerClothObji, 0x100f4)
RETURN_SELF(__opRA3_A3_f__7CMatrix)
s32 GetActiveBuff__15CTextureManager(const void *self) { return *(const s16 *)((const u8 *)self + 0x801c); }
ADDRESS(GetMotionInfo2__9CHumanObj, 0x140)
BOOL8(GetVisible__C8CBaseObj, 0x56)
GET32(GetEffectTexNum__13CM2TexManager, 0x8030)
RETURN_SELF(GetMatrix__12CFixModelObj)
RETURN_ARG(AddChunkAlphaPacket__10CPlaneObj2PUiP15CTextureManager)
RETURN_ARG(AddChunkAlphaPacket__9CEffect2DPUiP15CTextureManager)
void Scale__8CBaseObjf(void *self, float value) { *(float *)((u8 *)self + 0x50) = value; }
GET32(GetCalcPerFrame__C14CEulerClothObj, 0x100f4)
NOOP(CheckConsistency__9CClothObj)
GET32(GetRefTexID__13CM2TexManager, 0x802c)
ADDRESS(GetRootMotionInfo__9CHorseObj, 0x140)
float GetScale__C8CBaseObj(const void *self) { return *(const float *)((const u8 *)self + 0x50); }
#endif
