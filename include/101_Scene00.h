#ifndef DW2_101_SCENE00_H
#define DW2_101_SCENE00_H
/* Scene00.cpp (TU 101): the opening scene. Engine classes as far as Scene00 uses them; the model
   object hierarchy and CHumanObj come from ModelObj.h / HumanObj.h (178/158 headers). */
#include "158_HumanObj.h"

extern "C" {
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int DisableIntc(int cause);
int EnableIntc(int cause);
void FlushCache(int mode);
int sceGsSyncPath(int mode, unsigned short timeout);
int rand(void);
}

void Trace(const char *format, ...);
int GetLeaderArea(int id);
int OnHandleVSync(int cause);

namespace CU {
template <class T, int N> class CPtrArray {
public:
    T *m_items[N];
    int m_num;
    T *operator[](int index) const { return m_items[index]; }
    void Add(T *item) { m_items[m_num++] = item; }
};
}

struct _SOpeningInfo {
    int pad00[0xa0 / 4];
    int leader;                         /* 0xa0 */
    int pada4[(0xd0 - 0xa4) / 4];
    int bAltSoldier;                    /* 0xd0 */
};

struct STextureHeader {
    char pad0[8];
    short width;                        /* 0x08 */
    short height;                       /* 0x0a */
};

struct CTexture {
    STextureHeader *header;
};

class CTextureManager {
public:
    CU::CPtrArray<CTexture, 4096> m_textures;   /* 0x0000 */
    char pad4004[8];
    CU::CPtrArray<void, 4096> m_files;          /* 0x400c */
    char pad8010[8];
    short m_current, m_frame, m_context, m_bank, m_buffer[2], m_depth[2];
                                                /* vtable 0x8028 */
    virtual ~CTextureManager();
    virtual void Init(int width, int height);
    virtual void Clear();
    virtual int AddTextureFromFTX(UI80 *data);
    virtual int AddTextureFromDIB(const char *name);
    void FixTexture(int index);
};

class CMotionHeader {
public:
    char pad0[0x1c];
    int frameNum;                       /* 0x1c */
};

class CMotionData {
public:
    CMotionHeader *m_pHeader;
    int pad4;
    CMotionData() : m_pHeader(0) {}
    void Create(UI80 *data);
};

class CClothData {
public:
    static CClothData *CreateFlagData(int width, int height, float sizeX, float sizeY, int texture, bool fix);
    static CClothData *CreateFromSDF(UI80 *data, int flags);
    void SetTextureID(unsigned int texture);
};

class CClothObj : public CBaseObj {
public:
    CClothObj(int material);
    void Activate(bool active);
};

struct SEulerClothDefs {
    char pad[0x4c];
};

class CEulerClothObj : public CClothObj {
public:
    char pad60[0x10100 - 0x60];
    CEulerClothObj(const CClothData &data, const CBaseModelObj *owner, const SEulerClothDefs &defs);
    void SetWind(const CVector &wind);
};

class CHorseObj : public CLightModelObj {
public:
    SMotionInfo2 motion2;               /* 0x140 */

    virtual ~CHorseObj();
    CHorseObj(CModelData *data, int material) : CLightModelObj(data, 0, material)
    {
        SetVisible(false);
        SetActive(false);
    }
};

struct SColor {
    unsigned char r, g, b, a;
};

struct SDisplayInfo {
    int pad0[2];
    int offsetX;                        /* 0x08 */
    int offsetY;                        /* 0x0c */
};
extern SDisplayInfo *g_pDisplayInfo;

class CSprite {
public:
    struct SSpritePacket {              /* 0x70 bytes */
        char pad00[0x10];
        int u, v;                       /* 0x10 */
        char pad18[8];
        int color0[4];                  /* 0x20 */
        char pad30[0x10];
        int width, height;              /* 0x40 */
        char pad48[8];
        int color1[4];                  /* 0x50 */
        char pad60[0x10];
        SSpritePacket();
    };
    SSpritePacket m_packet[2];          /* 0x00 */
    float m_x, m_y;                     /* 0xe0 */
    float m_width, m_height;            /* 0xe8 */
    int m_mode;                         /* 0xf0 */
    int m_active;                       /* 0xf4 */
    int m_bVisible;                     /* 0xf8 */
    int padfc;

    CSprite(float x, float y, float width, float height)
    {
        m_active = 0;
        m_mode = 4;
        m_width = width;
        m_bVisible = 1;
        m_height = height;
        m_x = x + g_pDisplayInfo->offsetX;
        m_y = y + g_pDisplayInfo->offsetY;
    }
    void MakePacket();
    void ChangeActiveBuff();
};

class CSpriteManager {
public:
    CU::CPtrArray<void, 4096> m_textures;       /* 0x0000 */
    char pad4004[8];
    CU::CPtrArray<CSprite, 4096> m_sprites;     /* 0x400c */
};

class CSceneManager {
public:
    static CTextureManager *m_pTexManager;
    static CSpriteManager *m_pSpriteManager;
    static CU::CPtrArray<CModelData, 512> m_modelArray;
    static CU::CPtrArray<CMotionData, 512> m_motionArray;
    static CU::CPtrArray<CBaseObj, 512> m_objArray;
};

class CBaseScene {
public:
    static const _SOpeningInfo *m_pOpeningInfo;
    static CU::CPtrArray<CClothData, 4096> m_clothDataArray;
    static CU::CPtrArray<CHumanObj, 4096> m_leaderArray;
    static CU::CPtrArray<CHorseObj, 4096> m_horseArray;
    static CU::CPtrArray<CHumanObj, 4096> m_soldierArray;
    static CU::CPtrArray<CClothObj, 4096> m_clothArray;
};

class CScene00 : public CBaseScene {
public:
    void SetupObjects();
};

namespace SR {
void CreateStage();
}

struct SSdfInfo {
    int offset;                         /* sector */
    int size;                           /* sectors */
};

extern int bUseTexture[];
extern int bUseModel[];
extern int bUseMotion[];
extern SSdfInfo g_sdfTexInfo[];
extern SSdfInfo g_sdfModelInfo[];
extern SSdfInfo g_sdfMotionInfo[];
extern SSdfInfo g_sdfUserDataInfo[];
extern void *g_pArena;
extern void *g_pCurrentArena;

#endif
