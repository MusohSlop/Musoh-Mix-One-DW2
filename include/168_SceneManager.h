#ifndef DW2_168_SCENEMANAGER_H
#define DW2_168_SCENEMANAGER_H
/* SceneManager.cpp: the static scene registry (reader, textures, models, motions, objects).
 * Virtual tables from the original .rodata: CSceneManager at 0x3b6db0, CSdfReader at 0x3b6e00
 * (entry 0 is the type-info function, entries are {short delta, short index, void *pfn}). */

typedef unsigned int u32;
typedef unsigned int UI80 __attribute__((mode(TI)));

class CSpriteManager;


class CMatrix {
public:
    float m[4][4];
    CMatrix() { Unit(); }
    void Unit();
    void RotateX(float angle);
};

class CVector {
public:
    float x, y, z, w;
    CVector(float vx, float vy, float vz) : x(vx), y(vy), z(vz), w(1.0f) {}
    /* FAKEMATCH: declared void (the real operator returns CVector &). An unused v0 result makes
       local-alloc keep SetLightMotion's SetPoint index out of v0 (s2, 11-19); the mangled name is the same. */
    void operator*=(const CMatrix &matrix);
};

extern float g_fPI;

/* Motion key data (CMotionData::m_pHeader->frames[index]). */
typedef struct SLightKey {
    float vector[3];            /* direction or position */
    unsigned short light;       /* 0x0c: light slot */
    short type;                 /* 0x0e: 4 = parallel */
    float color[3];             /* 0x10 */
} SLightKey;
typedef struct SParallelKey {
    SLightKey key;
    float pad;
} SParallelKey;                 /* 32 bytes */
typedef struct SPointKey {
    SLightKey key;
    float pad[5];
} SPointKey;                    /* 48 bytes */
typedef struct SLightFrame {
    int reserved;
    unsigned int count;         /* 0x04 */
    int pad[2];
    union {
        SParallelKey parallel[1];
        SPointKey point[1];
    } keys;                     /* 0x10 */
} SLightFrame;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a motion keeps its header as the file has it: each frame word (count of them from 0x20) keeps the
   frame's offset from the word itself (include/dw2_fileptr.h, DW2_REL32_IN; CMotionData::Create and Read store
   them so) and reads and converts like the pointer; 0 stays a null pointer */
#include "dw2_fileptr.h"
typedef struct SMotionHeader {
    char pad[32];
    DW2_REL32_IN(void, 0) frames[1];      /* 0x20 */
#else
typedef struct SMotionHeader {
    char pad[32];
    void *frames[1];            /* 0x20 */
#endif
} SMotionHeader;
class CMotionData {
public:
    SMotionHeader *m_pHeader;
};

class CCamera {
public:
    u32 *AddChunk(u32 *packet);
};

/* VU1 light blocks as sent in the scene setup packet (word aligned). */
typedef struct SLightBlock3 {
    float m[3][4];
} SLightBlock3;
typedef struct SLightBlock4 {
    float m[4][4];
    void Set(int index, float r, float g, float b) { float *v=m[index]; v[0]=r; v[1]=g; v[2]=b; }
} SLightBlock4;

class CLightManager {
public:
    SLightBlock3 m_parallel;    /* 0x00 */
    SLightBlock3 m_point;       /* 0x30 */
    SLightBlock4 m_color;       /* 0x60: rows of xyzw per light */
    int m_mode;                 /* 0xa0: 0 parallel, else point lights */

    void SetParallel(int index, float x, float y, float z)
    {
        float *direction = m_parallel.m[0];
        *(index + direction) = -x;
        m_parallel.m[1][index] = -y;
        m_parallel.m[2][index] = -z;
    }
    void SetPoint(int index, float x, float y, float z)
    {
        index[m_point.m][0] = x;
        index[m_point.m][1] = y;
        index[m_point.m][2] = z;
    }
    void SetColor(int index, float r, float g, float b)
    {
        m_color.Set(index, r, g, b);
    }
};

class CTextureManager {
public:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the two pointer arrays as pointers (items, count, begin, end each), as the full views have them, so the
       64-bit offsets agree (m64_views.py) */
    void *dw2_textures[4096]; int dw2_textureCount; void *dw2_textureBegin, *dw2_textureEnd;
    void *dw2_files[4096]; int dw2_fileCount; void *dw2_fileBegin, *dw2_fileEnd;
#else
    unsigned char m_data[0x8018];
#endif
    short m_nLastTexture;       /* 0x8018 */
    short m_pad801a;
    unsigned short m_nBuffer;   /* 0x801c: double-buffer side */
    short m_bFlush;             /* 0x801e */
};

/* SDK eestruct.h CHCR layout, shared in the recovered135/215 declarations. */
typedef struct sceDmaChcr {
    u32 DIR:1, pad1:1, MOD:2, ASP:2, TTE:1, TIE:1, STR:1, pad9:7, TAG:16;
} sceDmaChcr;
typedef struct sceDmaChan {
    sceDmaChcr chcr;
} sceDmaChan;
extern "C" sceDmaChan *sceDmaGetChan(int id);

class CSdfReader {
public:
    /* The SDF data pointer is a union (raw view and byte view of one buffer): its store carries
       alias set 0, as CreateFromSDF's scheduling shows (status/nearmiss_analysis.md). */
    union { UI80 *m_pData; unsigned char *m_pBytes; };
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
    void SetParallelLight();
    void SetPointLight();

    static CSdfReader *m_pSceneReader;
    static CCamera *m_pCamera;
    static CLightManager *m_pLightManager;
    static CSpriteManager *m_pSpriteManager;
    static CTextureManager *m_pTexManager;
};

#endif
