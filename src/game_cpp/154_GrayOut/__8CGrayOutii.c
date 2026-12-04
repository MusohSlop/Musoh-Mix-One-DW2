#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* Europe: 50 Hz frame counts */
#else
#define FR(n) (n)
#endif
typedef unsigned char u8;
typedef unsigned int u32;
extern int g_nStageID, g_bVisible;
typedef enum { GRAY_FALSE, GRAY_TRUE } GRAYBOOL;
extern GRAYBOOL bGrayStart;
extern float g_fRotate;
extern u8 g_fogColor[4];
extern u8 g_planeObj[];
extern int _16_GLOBAL_$N$g_pad$g_nVSyncCount;
extern int _23CEulerGlobalInteraction$s_bUseWorldWind;
extern void Update__10CPlaneObj2(void *);
extern void MakeClipMatrix__7CCamera(void *);
extern void sceVu0TransMatrix(void *, const void *, const void *);
extern void sceVu0RotMatrixZ(void *, const void *, float);
extern void sceVu0SubVector(void *, const void *, const void *);
extern void sceVu0AddVector(void *, const void *, const void *);
extern void sceVu0DivVector(void *, const void *, float);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0Normalize(void *, const void *);
extern void sceVu0OuterProduct(void *, const void *, const void *);
extern void Mult__7CMatrixRC7CMatrix(void *, const void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *Create__10CClothDataPUI80i(void *, int, int);   /* the cloth record's address (slot_D298), its texture (an int: the callers pass 0 for data) */
#else
extern int Create__10CClothDataPUI80i(void *, void *, int);
#endif
extern void __builtin_delete(void *);
extern void _$_16CCollisionObject(void *, int);
extern void _$_17CEulerInteraction(void *, int);
extern void _$_t8_CVector1Z7CVector(void *, int);
extern void _$_t8_CVector1Z21CHalfProjectionMatrix(void *, int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif
void FinishStage__2SRv(void) { g_nStageID=-1; }
void SetStageVisible__2SRb(int visible) { g_bVisible=visible; }
void UpdateFloor__2SRv(void) { Update__10CPlaneObj2(g_planeObj); }
void SetFogColor__2SRUcUcUc(u8 r,u8 g,u8 b) { g_fogColor[0]=r;g_fogColor[1]=g;g_fogColor[2]=b; }
int GetPotNum__2SRv(void) { return g_nStageID==55?8:0; }
float GetPotRotate__2SRv(void) { return g_fRotate; }
void Translate__7CMatrixRC7CVector(void *self,const void *v) { sceVu0TransMatrix(self,self,v); }
void RotateZ__7CMatrixf(void *self,float angle) { sceVu0RotMatrixZ(self,self,angle); }
void SetClip__7CCameraff(void *self,float near_clip,float far_clip) { *(float *)((u8 *)self+0x1a8)=near_clip;*(float *)((u8 *)self+0x1ac)=far_clip;MakeClipMatrix__7CCamera(self); }
void SetFov__7CCameraf(void *self,float fov) { *(float *)((u8 *)self+0x1a4)=fov;MakeClipMatrix__7CCamera(self); }
void _$_6CKzPad(void *self,int flags) { if(flags&1) __builtin_delete(self); }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *CreateFromSDF__10CClothDataPUI80i(void *self,void *data,int size) { *(int *)self=0;return Create__10CClothDataPUI80i(self,(int)(__INTPTR_TYPE__)data,size); }
void *CreateFromData__10CClothDataPUI80i(void *self,void *data,int size) { *(int *)self=2;return Create__10CClothDataPUI80i(self,(int)(__INTPTR_TYPE__)data,size); }
#else
int CreateFromSDF__10CClothDataPUI80i(void *self,void *data,int size) { *(int *)self=0;return Create__10CClothDataPUI80i(self,data,size); }
int CreateFromData__10CClothDataPUI80i(void *self,void *data,int size) { *(int *)self=2;return Create__10CClothDataPUI80i(self,data,size); }
#endif
void _$_24CCylinderCollisionObject(void *self,int flags) { _$_16CCollisionObject(self,flags); }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void ZeroClear__9CVector3N(void *self) { memset(*(void **)self,0,*(unsigned int *)((u8 *)self+16)*16); }
#else
void ZeroClear__9CVector3N(void *self) { memset(*(void **)self,0,*(unsigned int *)((u8 *)self+8)*16); }
#endif
void _$_9CVector3N(void *self,int flags) { _$_t8_CVector1Z7CVector(self,flags); }
void __aml__7CMatrixRC7CMatrix(void *self,const void *matrix) { Mult__7CMatrixRC7CMatrix(self,matrix); }
void __ami__7CVectorRC7CVector(void *self,const void *v) { sceVu0SubVector(self,self,v); }
void __apl__7CVectorRC7CVector(void *self,const void *v) { sceVu0AddVector(self,self,v); }
void __adv__7CVectorf(void *self,float divisor) { sceVu0DivVector(self,self,divisor); }
void __aml__7CVectorf(void *self,float scalar) { sceVu0ScaleVector(self,self,scalar); }
void Normalize__7CVector(void *self) { sceVu0Normalize(self,self); }
void _$_28CEulerFixedNormalInteraction(void *self,int flags) { _$_17CEulerInteraction(self,flags); }
void _$_23CEulerSpringInteraction(void *self,int flags) { _$_17CEulerInteraction(self,flags); }
void ClearWorldWind__23CEulerGlobalInteraction(void) { _23CEulerGlobalInteraction$s_bUseWorldWind=0; }
void _$_23CEulerGlobalInteraction(void *self,int flags) { _$_17CEulerInteraction(self,flags); }
void _$_31CDiagonalHalfProjectionMatrix3N(void *self,int flags) { _$_t8_CVector1Z21CHalfProjectionMatrix(self,flags); }
void OuterProduct__FRA3_fRA3_CfT1(void *dest,const void *a,const void *b) { sceVu0OuterProduct(dest,a,b); }
#if DW2_REGION >= DW2_REGION_EU
/* Europe: the scene height is the PAL 256 lines from the start (GrayGetScene no longer sets 224) */
void *__8CGrayOutii(void *self,int a,int b) { int *p=(int *)self;p[0]=a;p[1]=256;p[2]=-1;p[3]=FR(70);p[4]=0;bGrayStart=0;return self; }
#else
void *__8CGrayOutii(void *self,int a,int b) { int *p=(int *)self;p[0]=a;p[1]=b;p[2]=-1;p[3]=70;p[4]=0;bGrayStart=0;return self; }
#endif
int IsGrayStart__8CGrayOut(void *self) { return bGrayStart && *(int *)((u8 *)self+8)==-1; }
