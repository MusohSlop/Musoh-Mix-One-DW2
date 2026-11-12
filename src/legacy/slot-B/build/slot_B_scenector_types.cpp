extern "C" char _vt$13CSceneManager[];
class CCamera;class CLightManager;class CTextureManager;class CSpriteManager;class CSdfReader;
class CSceneManager{void*dispatch;public:static CCamera*m_pCamera;static CLightManager*m_pLightManager;static CTextureManager*m_pTexManager;static CSpriteManager*m_pSpriteManager;static CSdfReader*m_pSceneReader;CSceneManager();};
CSceneManager::CSceneManager():dispatch(_vt$13CSceneManager){m_pCamera=0;m_pLightManager=0;m_pTexManager=0;m_pSpriteManager=0;m_pSceneReader=0;}
