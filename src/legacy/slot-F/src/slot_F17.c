extern void __builtin_delete(void*),__builtin_vec_delete(void*),free(void*);
extern void Clear__15CTextureManager(void*),_$_Q22CUt9CPtrArray2ZUI80i4096(void*,int),_$_Q22CUt9CPtrArray2Z8CTexturei4096(void*,int),_$_8CBaseObj(void*,int);
extern char _vt$15CTextureManager[],_vt$13CBaseModelObj[];
void _$_7CWinDib(void*s,int flags){void*p=*(void**)((char*)s+1064);if(p)free(p);if(flags&1)__builtin_delete(s);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void _$_13CBaseModelObj(void*s,int flags){*(void**)((char*)s+96)=_vt$13CBaseModelObj;if(*(void**)((char*)s+0x130))__builtin_vec_delete(*(void**)((char*)s+0x130));if(*(void**)((char*)s+0x138))__builtin_vec_delete(*(void**)((char*)s+0x138));if(*(void**)((char*)s+0x140))__builtin_vec_delete(*(void**)((char*)s+0x140));_$_8CBaseObj(s,flags);}
void _$_15CTextureManager(void*s,int flags){*(void**)((char*)s+0x10040)=_vt$15CTextureManager;Clear__15CTextureManager(s);_$_Q22CUt9CPtrArray2ZUI80i4096((char*)s+0x8018,2);_$_Q22CUt9CPtrArray2Z8CTexturei4096(s,2);if(flags&1)__builtin_delete(s);}
#else
void _$_13CBaseModelObj(void*s,int flags){*(void**)((char*)s+92)=_vt$13CBaseModelObj;if(*(void**)((char*)s+264))__builtin_vec_delete(*(void**)((char*)s+264));if(*(void**)((char*)s+268))__builtin_vec_delete(*(void**)((char*)s+268));if(*(void**)((char*)s+272))__builtin_vec_delete(*(void**)((char*)s+272));_$_8CBaseObj(s,flags);}
void _$_15CTextureManager(void*s,int flags){*(void**)((char*)s+0x8028)=_vt$15CTextureManager;Clear__15CTextureManager(s);_$_Q22CUt9CPtrArray2ZUI80i4096((char*)s+0x400c,2);_$_Q22CUt9CPtrArray2Z8CTexturei4096(s,2);if(flags&1)__builtin_delete(s);}
#endif
