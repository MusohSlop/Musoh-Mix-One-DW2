extern void __builtin_delete(void*),__builtin_vec_delete(void*);
extern void Clear__10CModelData(void*),Clear__11CMotionData(void*),Clear__13CSceneManager(void*);
extern char _vt$13CSceneManager[];
void _$_10CModelData(void*s,int flags){Clear__10CModelData(s);if(flags&1)__builtin_delete(s);}
void _$_13CSceneManager(void*s,int flags){*(void**)s=_vt$13CSceneManager;Clear__13CSceneManager(s);if(flags&1)__builtin_delete(s);}
void _$_Q210CModelData12SSkeletonObj(void*s,int flags){if(*(void**)s)__builtin_vec_delete(*(void**)s);if(flags&1)__builtin_delete(s);}
extern void MEMFREE(void*);
typedef struct {void *data;int borrowed;} Motion;
void Clear__11CMotionData(void*s){Motion*m=s;if(!m->borrowed&&m->data){MEMFREE(m->data);m->data=0;}}
extern void Update__13CBaseModelObj(void*),UpdateEnvelope__14CLightModelObj(void*);
void Update__14CLightModelObj(void*s){Update__13CBaseModelObj(s);if(*(int*)((char*)s+284))UpdateEnvelope__14CLightModelObj(s);}
extern void FreeAll__H2ZUI80i4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*),DeleteAll__H2Z8CTexturei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*);
