/* Candidate C reconstructed from named ELF functions; exactness is checker-owned. */
typedef signed int s32;
typedef unsigned char u8;
typedef signed short s16;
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
