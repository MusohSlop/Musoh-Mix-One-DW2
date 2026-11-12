typedef unsigned char u8;
typedef struct { long long a,b; } Vector16;
extern Vector16 _23CEulerGlobalInteraction$s_vecWorldWind;
extern int _23CEulerGlobalInteraction$s_bUseWorldWind;
extern unsigned int _vt$16CCollisionObject[12], _vt$17CEulerInteraction[6];
extern unsigned int _vt$9CHorseObj[22], _vt$10CPlaneObj2[14], _vt$13CM2TexManager[12];
extern void __builtin_delete(void *);
extern void _$_14CLightModelObj(void *, int);
extern void _$_8CBaseObj(void *, int);
extern void _$_15CTextureManager(void *, int);
extern void __ami__7CVectorRC7CVector(void *,const void *);
extern void __apl__7CVectorRC7CVector(void *,const void *);
extern void CreateSpringInteraction__14CEulerClothObjiiff(void *,int,int,float,float);
void _$_16CCollisionObject(void *self,int flags) { *(void **)((u8 *)self+0x24c)=_vt$16CCollisionObject;if(flags&1)__builtin_delete(self); }
void _$_17CEulerInteraction(void *self,int flags) { *(void **)self=_vt$17CEulerInteraction;if(flags&1)__builtin_delete(self); }
void _$_9CHorseObj(void *self,int flags) { *(void **)((u8 *)self+0x5c)=_vt$9CHorseObj;_$_14CLightModelObj(self,flags); }
void _$_10CPlaneObj2(void *self,int flags) { *(void **)((u8 *)self+0x5c)=_vt$10CPlaneObj2;_$_8CBaseObj(self,flags); }
void _$_13CM2TexManager(void *self,int flags) { *(void **)((u8 *)self+0x8028)=_vt$13CM2TexManager;_$_15CTextureManager(self,flags); }
void SetWorldWind__23CEulerGlobalInteractionRC7CVector(const Vector16 *wind) { _23CEulerGlobalInteraction$s_vecWorldWind=*wind;_23CEulerGlobalInteraction$s_bUseWorldWind=1; }
void SubForce__14CEulerClothObjiRC7CVector(void *self,int index,const void *force) { self=(u8 *)self+0xc0d0;__ami__7CVectorRC7CVector(&(*(Vector16 **)self)[index],force); }
void AddForce__14CEulerClothObjiRC7CVector(void *self,int index,const void *force) { self=(u8 *)self+0xc0d0;__apl__7CVectorRC7CVector(&(*(Vector16 **)self)[index],force); }
void CreateVertexConnection__14CEulerClothObjiif(void *self,int a,int b,float stiffness) { if(a<b) CreateSpringInteraction__14CEulerClothObjiiff(self,a,b,stiffness,-1.0f); }
