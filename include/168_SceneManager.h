#ifndef DW2_168_SCENEMANAGER_H
#define DW2_168_SCENEMANAGER_H
/* SceneManager.cpp: the static scene registry (reader, textures, models, motions, objects).
 * Virtual tables from the original .rodata: CSceneManager at 0x3b6db0, CSdfReader at 0x3b6e00
 * (entry 0 is the type-info function, entries are {short delta, short index, void *pfn}). */

typedef unsigned int u32;
typedef unsigned int UI80 __attribute__((mode(TI)));

class CCamera;
class CLightManager;
class CSpriteManager;
class CTextureManager;
class CMotionData;

class CSdfReader {
public:
    UI80 *m_pData;
    int m_bAlias;
    virtual ~CSdfReader();
    virtual void Clear();
    int IsAlias();
    int Read(const char *name);
    void SetAlias(UI80 *data)
    {
        Clear();
        m_pData = data;
        m_bAlias = 1;
    }
};

class CSceneManager {
public:
    virtual ~CSceneManager();
    virtual void SetDisplayInfo(int width, int height, int x, int y, float ratioX, float ratioY, short flags);
    virtual int Create(short width, short height);
    virtual void Clear();
    virtual int ReadFromSDF(const char *name);
    virtual int CreateFromSDF(UI80 *data);
    virtual void Update();
    virtual u32 *RenderScene(u32 *packet);
    virtual int CreateFromSdfReader();
    u32 *RenderSceneSetup(u32 *packet);
    void SetLightMotion(CMotionData *motion, int index);

    static CSdfReader *m_pSceneReader;
    static CCamera *m_pCamera;
    static CLightManager *m_pLightManager;
    static CSpriteManager *m_pSpriteManager;
    static CTextureManager *m_pTexManager;
};

#endif
