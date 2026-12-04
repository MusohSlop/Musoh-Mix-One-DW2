extern int *_13CSceneManager$m_pLightManager;
void SetParallelLight__13CSceneManager(void*s){_13CSceneManager$m_pLightManager[40]=0;}
void SetPointLight__13CSceneManager(void*s){_13CSceneManager$m_pLightManager[40]=1;}
extern void DeleteAll__H2Z7CSpritei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*);
void ClearFront__14CSpriteManager(void*s){DeleteAll__H2Z7CSpritei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(s);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void ClearBack__14CSpriteManager(void*s){DeleteAll__H2Z7CSpritei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v((char*)s+32784);}
#else
void ClearBack__14CSpriteManager(void*s){DeleteAll__H2Z7CSpritei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v((char*)s+16396);}
#endif
extern void RotateX__7CMatrixf(void*,float),RotateY__7CMatrixf(void*,float),RotateZ__7CMatrixf(void*,float);
void RotateX__8CBaseObjf(void*s,float f){RotateX__7CMatrixf(s,f);}
void RotateY__8CBaseObjf(void*s,float f){RotateY__7CMatrixf(s,f);}
void RotateZ__8CBaseObjf(void*s,float f){RotateZ__7CMatrixf(s,f);}
extern void sceVu0ScaleVectorXYZ(void*,void*,float);
void ScaleXYZ__7CVectorf(void*s,float f){sceVu0ScaleVectorXYZ(s,s,f);}
extern int sceClose(int);
void Close__2FUi(int fd){sceClose(fd);}
extern void SetMotion__13CBaseModelObjP11CMotionDataii(void*,int**,int,int);
void SetMotion__13CBaseModelObjP11CMotionData(void*s,int**m){SetMotion__13CBaseModelObjP11CMotionDataii(s,m,0,(*m)[7]-1);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memset(void*,int,unsigned);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void InitDeformVertex__10CModelData(unsigned*s){memset(*(void**)((char*)s+40),0,*(unsigned*)((char*)s+52)*32);}
#else
void InitDeformVertex__10CModelData(unsigned*s){memset((void*)s[5],0,s[7]*32);}
#endif
extern char _vt$13CFixModelObj2[],_vt$9CModelObj[];
extern void _$_12CFixModelObj(void*,int),_$_14CLightModelObj(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void _$_13CFixModelObj2(void**s,int flags){s[10]=_vt$13CFixModelObj2;_$_12CFixModelObj(s,flags);}
void _$_9CModelObj(void**s,int flags){s[12]=_vt$9CModelObj;_$_14CLightModelObj(s,flags);}
#else
void _$_13CFixModelObj2(void**s,int flags){s[19]=_vt$13CFixModelObj2;_$_12CFixModelObj(s,flags);}
void _$_9CModelObj(void**s,int flags){s[23]=_vt$9CModelObj;_$_14CLightModelObj(s,flags);}
#endif
