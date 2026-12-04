extern void MEMFREE(void*);
extern int IsAlias__10CSdfReader(void*);
void Clear__10CSdfReader(void*s){if(!IsAlias__10CSdfReader(s)&&*(void**)s){MEMFREE(*(void**)s);*(void**)s=0;}}
extern void Clear__14CSpriteManager(void*),_$_Q22CUt9CPtrArray2Z7CSpritei4096(void*,int),__builtin_delete(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void _$_14CSpriteManager(void*s,int flags){Clear__14CSpriteManager(s);_$_Q22CUt9CPtrArray2Z7CSpritei4096((char*)s+0x8010,2);_$_Q22CUt9CPtrArray2Z7CSpritei4096(s,2);if(flags&1)__builtin_delete(s);}
#else
void _$_14CSpriteManager(void*s,int flags){Clear__14CSpriteManager(s);_$_Q22CUt9CPtrArray2Z7CSpritei4096((char*)s+0x400c,2);_$_Q22CUt9CPtrArray2Z7CSpritei4096(s,2);if(flags&1)__builtin_delete(s);}
#endif
extern void *__opRA3_A3_f__7CMatrix(void*);
extern void sceVu0CopyMatrix(void*,void*),__aml__7CMatrixRC7CMatrix(void*,void*);
void GetViewClipMatrix__7CCameraR7CMatrix(void*s,void*out){sceVu0CopyMatrix(out,__opRA3_A3_f__7CMatrix((char*)s+32));__aml__7CMatrixRC7CMatrix(out,(char*)s+96);}
void GetModelClipMatrix__7CCameraR7CMatrix(void*s,void*out){sceVu0CopyMatrix(out,__opRA3_A3_f__7CMatrix((char*)s+32));__aml__7CMatrixRC7CMatrix(out,(char*)s+224);}
