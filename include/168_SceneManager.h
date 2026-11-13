#ifndef DW2_168_SCENEMANAGER_H
#define DW2_168_SCENEMANAGER_H
/* SceneManager.cpp: the static scene registry (reader, textures, models, motions, objects).
 * Virtual tables from the original .rodata: CSceneManager at 0x3b6db0, CSdfReader at 0x3b6e00
 * (entry 0 is the type-info function, entries are {short delta, short index, void *pfn}). */

typedef unsigned int u32;
typedef unsigned int UI80 __attribute__((mode(TI)));

class CSpriteManager;
class CMotionData;

class CCamera {
public:
    u32 *AddChunk(u32 *packet);
};

/* VU1 light blocks as sent in the scene setup packet (word aligned). */
typedef struct SLightBlock3 {
    float m[12];
} SLightBlock3;
typedef struct SLightBlock4 {
    float m[16];
} SLightBlock4;

class CLightManager {
public:
    SLightBlock3 m_parallel;    /* 0x00 */
    SLightBlock3 m_point;       /* 0x30 */
    SLightBlock4 m_color;       /* 0x60 */
    int m_mode;                 /* 0xa0: 0 parallel, else point lights */
};

class CTextureManager {
public:
    unsigned char m_data[0x8018];
    short m_nLastTexture;       /* 0x8018 */
    short m_pad801a;
    unsigned short m_nBuffer;   /* 0x801c: double-buffer side */
    short m_bFlush;             /* 0x801e */
};

typedef struct sceDmaChan {
    volatile u32 chcr;
} sceDmaChan;
extern "C" sceDmaChan *sceDmaGetChan(int id);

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
