extern char _vt$13CSceneManager[];
extern void *_13CSceneManager$m_pCamera,*_13CSceneManager$m_pLightManager,*_13CSceneManager$m_pTexManager,*_13CSceneManager$m_pSpriteManager,*_13CSceneManager$m_pSceneReader;
typedef struct{void*items[512];int count,unused[2];} Array;
extern Array _13CSceneManager$m_objArray,_13CSceneManager$m_modelArray,_13CSceneManager$m_motionArray;
extern void _$_Q22CUt9CPtrArray2Z8CBaseObji512(void*,int),_$_Q22CUt9CPtrArray2Z10CModelDatai512(void*,int),_$_Q22CUt9CPtrArray2Z11CMotionDatai512(void*,int);
void _GLOBAL_$D$_13CSceneManager$m_motionArray(void){_$_Q22CUt9CPtrArray2Z8CBaseObji512(&_13CSceneManager$m_objArray,2);_$_Q22CUt9CPtrArray2Z10CModelDatai512(&_13CSceneManager$m_modelArray,2);_$_Q22CUt9CPtrArray2Z11CMotionDatai512(&_13CSceneManager$m_motionArray,2);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void*,int,__SIZE_TYPE__);
#else
extern void *memset(void*,int,unsigned);
#endif
void _GLOBAL_$I$_13CSceneManager$m_motionArray(void){memset(_13CSceneManager$m_motionArray.items,0,2048);_13CSceneManager$m_motionArray.count=0;memset(_13CSceneManager$m_modelArray.items,0,2048);_13CSceneManager$m_modelArray.count=0;memset(_13CSceneManager$m_objArray.items,0,2048);_13CSceneManager$m_objArray.count=0;}
