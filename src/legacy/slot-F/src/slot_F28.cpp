class CCamera{char pad[464];public:virtual ~CCamera();};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTextureManager{char pad[0]; void *dw2_p0[4096]; char dw2_pad_4000[4]; void *dw2_p4004[4098]; char dw2_pad_800c[4]; void *dw2_p8010[2]; char dw2_pad_8018[16];public:virtual ~CTextureManager();};
#else
class CTextureManager{char pad[0x8028];public:virtual ~CTextureManager();};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CSdfReader{char pad[0]; void *dw2_p0; char dw2_pad_4[4];public:virtual ~CSdfReader();};
#else
class CSdfReader{char pad[8];public:virtual ~CSdfReader();};
#endif
class CLightManager{public:~CLightManager();};
class CSpriteManager{public:~CSpriteManager();};
extern "C" {extern CCamera *_13CSceneManager$m_pCamera;extern CTextureManager *_13CSceneManager$m_pTexManager;extern CSdfReader *_13CSceneManager$m_pSceneReader;extern CLightManager *_13CSceneManager$m_pLightManager;extern CSpriteManager *_13CSceneManager$m_pSpriteManager;extern char _13CSceneManager$m_modelArray[2060],_13CSceneManager$m_motionArray[2060],_13CSceneManager$m_objArray[2060];void DeleteAll__H2Z10CModelDatai512__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*),DeleteAll__H2Z11CMotionDatai512__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*),DeleteAll__H2Z8CBaseObji512__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*);}
extern "C" void Clear__13CSceneManager(void*s){DeleteAll__H2Z10CModelDatai512__2CURQ22CUt9CPtrArray2ZX01iY11_v(_13CSceneManager$m_modelArray);DeleteAll__H2Z11CMotionDatai512__2CURQ22CUt9CPtrArray2ZX01iY11_v(_13CSceneManager$m_motionArray);DeleteAll__H2Z8CBaseObji512__2CURQ22CUt9CPtrArray2ZX01iY11_v(_13CSceneManager$m_objArray);delete _13CSceneManager$m_pLightManager;delete _13CSceneManager$m_pCamera;delete _13CSceneManager$m_pTexManager;delete _13CSceneManager$m_pSpriteManager;delete _13CSceneManager$m_pSceneReader;_13CSceneManager$m_pTexManager=0;_13CSceneManager$m_pLightManager=0;_13CSceneManager$m_pCamera=0;_13CSceneManager$m_pSpriteManager=0;_13CSceneManager$m_pSceneReader=0;}
