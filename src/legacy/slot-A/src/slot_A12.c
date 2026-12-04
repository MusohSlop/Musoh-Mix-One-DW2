typedef signed int s32;
typedef unsigned char u8;
extern s32 GdEnDispFlag,GdEnNameID,GdEnUnitID,GdEnGroupeID;
extern s32 g_nFadeIn,g_nFadeOut,g_nFadeStep;
extern s32 _nHalfOffset,_nActiveBuff;
extern u8 CrystalManage[];
extern void *_10CBaseScene$m_leaderArray[];
void GDISP_ClearEnemy(void) {if(GdEnDispFlag){GdEnNameID=256;GdEnUnitID=9;GdEnGroupeID=255;}GdEnDispFlag=0;}
void SetFadeIn__Fi(s32 n) {g_nFadeIn=n;if(n)g_nFadeStep=128/n;}
void SetFadeOut__Fi(s32 n) {g_nFadeOut=n;if(n)g_nFadeStep=128/n;}
void g_SetActiveBuffForEffect__Fii(s32 a,s32 b) {_nHalfOffset=a?0:8;_nActiveBuff=b?0:0x8c000;}
void CRYSTAL_ClearCrystal(s32 index) {*(s32 *)(CrystalManage+(index<<6))=0;}
void *GetLeader__10CBaseScenei(void *self,s32 index) {(void)self;return _10CBaseScene$m_leaderArray[index];}
extern void _$_10CBaseScene(void *,s32);
extern void _$_8CBaseObj(void *,s32);
extern void _$_13CSceneManager(void *,s32);
extern void _$_8CScene09(void *,s32);
#define DESTRUCTOR(name,table,off,parent) extern u8 table[]; void name(void *self,s32 flags) {*(void **)((u8 *)self+off)=table;parent(self,flags);}
DESTRUCTOR(_$_8CScene04,_vt$8CScene04,0,_$_10CBaseScene)
DESTRUCTOR(_$_8CScene01,_vt$8CScene01,0,_$_10CBaseScene)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj's vtable pointer at 0x60 on x86-64 (CLocus, CEffect3D, CEffect2D) */
DESTRUCTOR(_$_6CLocus,_vt$6CLocus,0x60,_$_8CBaseObj)
#else
DESTRUCTOR(_$_6CLocus,_vt$6CLocus,0x5c,_$_8CBaseObj)
#endif
DESTRUCTOR(_$_8CScene08,_vt$8CScene08,0,_$_10CBaseScene)
DESTRUCTOR(_$_8CScene03,_vt$8CScene03,0,_$_10CBaseScene)
DESTRUCTOR(_$_8CScene10,_vt$8CScene10,0,_$_8CScene09)
DESTRUCTOR(_$_8CScene00,_vt$8CScene00,0,_$_10CBaseScene)
DESTRUCTOR(_$_8CScene06,_vt$8CScene06,0,_$_10CBaseScene)
DESTRUCTOR(_$_8CScene07,_vt$8CScene07,0,_$_10CBaseScene)
DESTRUCTOR(_$_8CScene02,_vt$8CScene02,0,_$_10CBaseScene)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
DESTRUCTOR(_$_9CEffect3D,_vt$9CEffect3D,0x60,_$_8CBaseObj)
#else
DESTRUCTOR(_$_9CEffect3D,_vt$9CEffect3D,0x5c,_$_8CBaseObj)
#endif
DESTRUCTOR(_$_8CScene05,_vt$8CScene05,0,_$_10CBaseScene)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
DESTRUCTOR(_$_9CEffect2D,_vt$9CEffect2D,0x60,_$_8CBaseObj)
#else
DESTRUCTOR(_$_9CEffect2D,_vt$9CEffect2D,0x5c,_$_8CBaseObj)
#endif
