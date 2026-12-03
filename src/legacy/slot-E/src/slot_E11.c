typedef unsigned char u8;
extern unsigned int _vt$11CPlaneData2[4],_vt$9CHumanObj[22],_vt$15CTextureManager[12],_vt$13CM2TexManager[12];
extern u8 g_planeObj[],g_planeData[];
extern void Clear__8CGrayOut(void *);
extern void Clear__11CPlaneData2(void *);
extern void __builtin_delete(void *);
extern void _$_9CModelObj(void *,int);
extern void _$_14CLightModelObj(void *,int);
extern void _$_10CPlaneObj2(void *,int);
extern void _$_11CPlaneData2(void *,int);
extern void Activate__9CClothObjb(void *,int);
extern void CreateSpringInteraction__14CEulerClothObjiiff(void *,int,int,float,float);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *,int,__SIZE_TYPE__);
#else
extern void *memset(void *,int,unsigned int);
#endif
void _$_8CGrayOut(void *self,int flags) { Clear__8CGrayOut(self);if(flags&1)__builtin_delete(self); }
void _$_11CPlaneData2(void *self,int flags) { *(void **)((u8 *)self+12)=_vt$11CPlaneData2;Clear__11CPlaneData2(self);if(flags&1)__builtin_delete(self); }
void _$_9CHumanObj(void *self,int flags) { *(void **)((u8 *)self+0x5c)=_vt$9CHumanObj;_$_9CModelObj((u8 *)self+0x290,2);_$_9CModelObj((u8 *)self+0x150,2);_$_14CLightModelObj(self,flags); }
void ActivateCloth__9CHumanObjb(void *self,int active) { int i;for(i=0;i<*(int *)((u8 *)self+0x3e4);i++) Activate__9CClothObjb(*(void **)((u8 *)self+0x3d4+4*i),active); }
void CreateShearingStress__14CEulerClothObjiiiiif(void *self,int a,int b,int c,int d,int e,float stiffness) { CreateSpringInteraction__14CEulerClothObjiiff(self,d,c,stiffness,-1.0f);CreateSpringInteraction__14CEulerClothObjiiff(self,e,c,stiffness,-1.0f); }
void *__13CM2TexManager(void *self) {
    u8 *tail=(u8 *)self+0x8000;
    *(void **)(tail+0x28)=_vt$15CTextureManager;
    memset(self,0,0x4000);
    *(int *)((u8 *)self+0x4000)=0;
    { u8 *second=(u8 *)self+0x400c;
    memset(second,0,0x4000);
    *(int *)(second+0x4000)=0; }
    *(void **)(tail+0x28)=_vt$13CM2TexManager;
    *(short *)(tail+0x22)=0;
    *(short *)(tail+0x20)=0;
    *(int *)(tail+0x2c)=0;
    *(int *)(tail+0x30)=0;
    return self;
}
