/* Scene00.cpp: CScene00::SetupObjects loads the textures, models, motions and cloth data of the
   opening from the arena, then builds the leaders, horses, soldiers, cloth, stage and sprite.
   Self-contained copy of include/178_ModelObj.h, 158_HumanObj.h and 101_Scene00.h with the corrected
   declarations (InitEnvelope and CModelData::Create return a value, the CModelData header is a union
   member, CPtrArray accessors, the CSprite constructor that fills both packets). */
/* ModelObj.h (TU 178): CBaseObj -> CBaseModelObj -> CLightModelObj -> CModelObj.
   The constructors are inline: HumanObj.h (CHumanObj ctor) inlines them, and this TU emits
   the out-of-line copies (0x2f7020, 0x2f6a40, 0x2f6668). Layout from the instructions;
   old g++ places the vtable pointer after the members of the first polymorphic class (0x5c).
   Field names are descriptive. */
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#pragma interface

extern "C" void exit(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *CreateFromSDF__10CClothDataPUI80i(void *, void *, int);   /* as defined (154_GrayOut; the record's address) */
#endif
extern float g_fPI;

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
    CVector() { Unit(); }
    CVector(float vx, float vy, float vz, float vw) { x = vx; y = vy; z = vz; w = vw; }
    void Set(float vx, float vy, float vz) { x = vx; y = vy; z = vz; }
    void Unit();
};

struct SModelHeader {
    char pad0[0x10];
    int node_count;                     /* 0x10 */
};

struct SModelInfo {
    char pad0[0xe];
    unsigned short texture;             /* 0x0e: base texture ID */
};

typedef unsigned int UI80 __attribute__((mode(TI)));

/* 0x30 bytes (new CModelData in Scene00 SetupObjects). */
class CModelData {
public:
    union {
        UI80 *data;
        SModelHeader *header;           /* 0x00 */
    };
    SModelInfo *info;                   /* 0x04 */
    void *field08;
    void *field0c;
    void *field10;
    void *field14;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int field18, field1c, field20;      /* PC: counts (CModelData::Create), not pointers */
#else
    void *field18;
    void *field1c;
    void *field20;
#endif
    char pad24[0xc];
    int GetNodeNum() { return header->node_count; }
    CModelData()
    {
        header = 0;
        field08 = 0;
        field10 = 0;
        field18 = 0;
        field20 = 0;
        field0c = 0;
        field14 = 0;
    }
    bool Create(UI80 *data, int textureBase);
};

class CMotionData;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CMatrix root;                       /* 0x00 */
    CVector position;                   /* 0x40 */
    float scale;                        /* 0x50 */
    short texture;                      /* 0x54 */
    unsigned char visible;              /* 0x56 */
    unsigned char active;               /* 0x57 */
    unsigned char flags;                /* 0x58 */
    char padding[3];
                                        /* vtable 0x5c */
    virtual ~CBaseObj();
    CBaseObj(int material) : position(0, 0, 0, 1)
    {
        scale = 1;
        texture = material;
        visible = 1;
        active = 1;
        flags = 0;
    }
    CMatrix &GetMatrix() { return root; }
    void SetVisible(bool b) { visible = b; }
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
};
#else
class CBaseObj {
public:
    CMatrix root;                       /* 0x00 */
    CVector position;                   /* 0x40 */
    float scale;                        /* 0x50 */
    short texture;                      /* 0x54 */
    unsigned char visible;              /* 0x56 */
    unsigned char active;               /* 0x57 */
    unsigned char flags;                /* 0x58 */
    char padding[3];
                                        /* vtable 0x5c */
    virtual ~CBaseObj();
    CBaseObj(int material) : position(0, 0, 0, 1)
    {
        scale = 1;
        texture = material;
        visible = 1;
        active = 1;
        flags = 0;
    }
    CMatrix &GetMatrix() { return root; }
    void SetVisible(bool b) { visible = b; }
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
};
#endif

struct SMatrixSet {                     /* 0xc0 bytes per node */
    CMatrix local, related, world;
};

struct SBaseMatrix {                    /* 0x50 bytes per node */
    CMatrix matrix;
    CVector vector;
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    struct SMotionInfo {
        CMotionData *data;
        int first, last, current;
        SMotionInfo();
    };
    CMatrix currentWorld[2];            /* 0x060 */
    CBaseModelObj *parent;              /* 0x0e0 */
    int parentIndex;                    /* 0x0e4 */
    SMotionInfo motion;                 /* 0x0e8 */
    SMotionInfo previousMotion;         /* 0x0f8 */
    SMatrixSet *matrices[2];            /* 0x108 */
    SBaseMatrix *base;                  /* 0x110 */
    CModelData *model;                  /* 0x114 */
    int current;                        /* 0x118 */
    int activeFlag;                     /* 0x11c */
    int dw2_fog;                        /* 0x120: PC, named so the derived part starts where every view has it */

    virtual ~CBaseModelObj();
    void SetMotion(CMotionData *motionData);
    void SetActive(bool b) { activeFlag = b; }
    CModelData *GetModelData() { return model; }
    CBaseModelObj(CModelData *data, CMotionData *motionData, int material) : CBaseObj(material)
    {
        model = data;
        root.RotateX(g_fPI);
        SetActive(true);
        current = 0;
        parent = 0;
        for (int i = 0; i < 2; i++) {
            matrices[i] = new SMatrixSet[GetModelData()->GetNodeNum()];
            if (!matrices[i])
                exit(0);
        }
        base = new SBaseMatrix[model->GetNodeNum()];
        if (motionData)
            SetMotion(motionData);
    }
};
#else
class CBaseModelObj : public CBaseObj {
public:
    struct SMotionInfo {
        CMotionData *data;
        int first, last, current;
        SMotionInfo();
    };
    CMatrix currentWorld[2];            /* 0x060 */
    CBaseModelObj *parent;              /* 0x0e0 */
    int parentIndex;                    /* 0x0e4 */
    SMotionInfo motion;                 /* 0x0e8 */
    SMotionInfo previousMotion;         /* 0x0f8 */
    SMatrixSet *matrices[2];            /* 0x108 */
    SBaseMatrix *base;                  /* 0x110 */
    CModelData *model;                  /* 0x114 */
    int current;                        /* 0x118 */
    int activeFlag;                     /* 0x11c */

    virtual ~CBaseModelObj();
    void SetMotion(CMotionData *motionData);
    void SetActive(bool b) { activeFlag = b; }
    CModelData *GetModelData() { return model; }
    CBaseModelObj(CModelData *data, CMotionData *motionData, int material) : CBaseObj(material)
    {
        model = data;
        root.RotateX(g_fPI);
        SetActive(true);
        current = 0;
        parent = 0;
        for (int i = 0; i < 2; i++) {
            matrices[i] = new SMatrixSet[GetModelData()->GetNodeNum()];
            if (!matrices[i])
                exit(0);
        }
        base = new SBaseMatrix[model->GetNodeNum()];
        if (motionData)
            SetMotion(motionData);
    }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CLightModelObj : public CBaseModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    class CEnvelopePrim {               /* 0x18 bytes */
    public:
        void *dw2_p0[2]; char pad8[8]; void *dw2_p10[2];   /* PC: the prim, vertex and packet pointers */
        ~CEnvelopePrim();
    };
    char pad124[12];                    /* PC: 0x120 is the base's fog word (CModelData::Create's view) */
    CEnvelopePrim *envPrimTable;        /* 0x130 */
    void *envelope;                     /* 0x134 */
    char pad138[8];

    virtual ~CLightModelObj();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char InitEnvelope();   /* as defined: a bool */
#else
    int InitEnvelope();
#endif
    CLightModelObj(CModelData *data, CMotionData *motionData, int material)
        : CBaseModelObj(data, motionData, material)
    {
        envPrimTable = 0;
        envelope = 0;
        InitEnvelope();
    }
};
#else
class CLightModelObj : public CBaseModelObj {
public:
    class CEnvelopePrim {               /* 0x18 bytes */
    public:
        char pad0[0x18];
        ~CEnvelopePrim();
    };
    char pad120[0x10];
    CEnvelopePrim *envPrimTable;        /* 0x130 */
    void *envelope;                     /* 0x134 */
    char pad138[8];

    virtual ~CLightModelObj();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char InitEnvelope();   /* as defined: a bool */
#else
    int InitEnvelope();
#endif
    CLightModelObj(CModelData *data, CMotionData *motionData, int material)
        : CBaseModelObj(data, motionData, material)
    {
        envPrimTable = 0;
        envelope = 0;
        InitEnvelope();
    }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CModelObj : public CLightModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    virtual ~CModelObj();
    CModelObj(CModelData *data, CMotionData *motionData) : CLightModelObj(data, motionData, -1) {}
};
#else
class CModelObj : public CLightModelObj {
public:
    virtual ~CModelObj();
    CModelObj(CModelData *data, CMotionData *motionData) : CLightModelObj(data, motionData, -1) {}
};
#endif

/* HumanObj.h (TU 158): CHumanObj = CLightModelObj body + two weapon CModelObj + cloth list.
   Offsets from the instructions (GetLeftWeapon 0x290, GetRightWeapon 0x150, cloth 0x3d4). */

class CClothObj;

struct SMotionInfo2 {                   /* 0x10 bytes */
    CMotionData *data;
    int first, last, current;
    SMotionInfo2() { data = 0; current = 0; last = 0; first = 0; }
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CHumanObj : public CLightModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    SMotionInfo2 motion2;               /* 0x140 */
    CModelObj rightWeapon;              /* 0x150 */
    CModelObj leftWeapon;               /* 0x290 */
#if __SIZEOF_POINTER__ == 8
    void *field3d0;                     /* 0x4d0 on x86-64: the attached object (CHumanObj::Update reads a pointer
                                           here); zeroed whole, as the PS2 zeroed its 4-byte word */
#else
    int field3d0;                       /* 0x3d0 */
#endif
    CClothObj *cloth[4];                /* 0x3d4 */
    int clothNum;                       /* 0x3e4 */
    int pad3e8[2];                      /* sizeof 0x3f0 (new CHumanObj) */

    virtual ~CHumanObj();
    CHumanObj(CModelData *body, CModelData *weapon, int material);
    void AttachCloth(CClothObj *cloth);
};
#else
class CHumanObj : public CLightModelObj {
public:
    SMotionInfo2 motion2;               /* 0x140 */
    CModelObj rightWeapon;              /* 0x150 */
    CModelObj leftWeapon;               /* 0x290 */
    int field3d0;                       /* 0x3d0 */
    CClothObj *cloth[4];                /* 0x3d4 */
    int clothNum;                       /* 0x3e4 */
    int pad3e8[2];                      /* sizeof 0x3f0 (new CHumanObj) */

    virtual ~CHumanObj();
    CHumanObj(CModelData *body, CModelData *weapon, int material);
    void AttachCloth(CClothObj *cloth);
};
#endif

/* The constructor is inline in HumanObj.h (Scene00 SetupObjects inlines it); the out-of-line
   backup copy (0x2ed390) is built by defining DW2_HUMANOBJ_CTOR_LINKAGE empty. */
#ifndef DW2_HUMANOBJ_CTOR_LINKAGE
#define DW2_HUMANOBJ_CTOR_LINKAGE inline
#endif
DW2_HUMANOBJ_CTOR_LINKAGE CHumanObj::CHumanObj(CModelData *body, CModelData *weapon, int material)
    : CLightModelObj(body, 0, material), rightWeapon(weapon, 0), leftWeapon(weapon, 0)
{
    field3d0 = 0;
    rightWeapon.SetActive(false);
    rightWeapon.SetVisible(false);
    leftWeapon.SetActive(false);
    leftWeapon.SetVisible(false);
    rightWeapon.GetMatrix().Unit();
    leftWeapon.GetMatrix().Unit();
    for (int i = 0; i < 4; i++)
        cloth[i] = 0;
    clothNum = 0;
}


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
    T *&Get(int index) { return m_items[index]; }
    T *operator[](int index) { return Get(index); }
    int Add(T *item)
    {
        m_items[m_num++] = item;
        return m_num;
    }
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
    short GetWidth() { return header->width; }
    short GetHeight() { return header->height; }
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTextureManager {
public:
    CU::CPtrArray<CTexture, 4096> m_textures;   /* 0x0000 */
    char pad4004[0]; void *dw2_p4004[2];
    CU::CPtrArray<void, 4096> m_files;          /* 0x400c */
    char pad8010[0]; void *dw2_p8010[2];
    short m_current, m_frame, m_context, m_bank, m_buffer[2], m_depth[2];
                                                /* vtable 0x8028 */
    virtual ~CTextureManager();
    virtual void Init(int width, int height);
    virtual void Clear();
    virtual int AddTextureFromFTX(UI80 *data);
    virtual int AddTextureFromDIB(const char *name);
    void FixTexture(int index);
};
#else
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
#endif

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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothObj : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CClothObj(int material);
    void Activate(bool active);
};
#else
class CClothObj : public CBaseObj {
public:
    CClothObj(int material);
    void Activate(bool active);
};
#endif

struct SEulerClothDefs {
    char pad[0x4c];
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CEulerClothObj : public CClothObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); public:
    char pad60[0]; void *dw2_p60[4098]; char dw2_pad60_4068[4]; void *dw2_p406c[4098]; char dw2_pad60_8074[4]; void *dw2_p8078[4]; char dw2_pad60_8088[4]; void *dw2_p808c[2]; char dw2_pad60_8094[4]; void *dw2_p8098[2]; char dw2_pad60_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad60_80a4[20]; void *dw2_p80b8[4096]; char dw2_pad60_c0b8[4]; void *dw2_pc0bc[2]; char dw2_pad60_c0c4[12]; char dw2_ac0d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_pc0d0[2]; char dw2_pad60_c0d8[4]; void *dw2_pc0dc[2]; char dw2_pad60_c0e4[4]; void *dw2_pc0e8[4096]; char dw2_pad60_100e8[4]; void *dw2_p100ec[2]; char dw2_pad60_100f4[12];
    CEulerClothObj(const CClothData &data, const CBaseModelObj *owner, const SEulerClothDefs &defs);
    void SetWind(const CVector &wind);
};
#else
class CEulerClothObj : public CClothObj {
public:
    char pad60[0x10100 - 0x60];
    CEulerClothObj(const CClothData &data, const CBaseModelObj *owner, const SEulerClothDefs &defs);
    void SetWind(const CVector &wind);
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CHorseObj : public CLightModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    SMotionInfo2 motion2;               /* 0x140 */

    virtual ~CHorseObj();
    CHorseObj(CModelData *data, int material) : CLightModelObj(data, 0, material) {}
};
#else
class CHorseObj : public CLightModelObj {
public:
    SMotionInfo2 motion2;               /* 0x140 */

    virtual ~CHorseObj();
    CHorseObj(CModelData *data, int material) : CLightModelObj(data, 0, material) {}
};
#endif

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

    CSprite(float x, float y, float w, float h, int width, int height, int mode)
    {
        m_active = 0;
        m_mode = mode;
        m_x = x + g_pDisplayInfo->offsetX;
        m_y = y + g_pDisplayInfo->offsetY;
        m_width = w;
        m_height = h;
        m_bVisible = 1;
        for (int i = 0; i < 2; i++) {
            SSpritePacket *packet = &m_packet[i];

            packet->u = 0;
            packet->v = 0;
            packet->width = width << 4;
            packet->height = height << 4;
            unsigned char color[4] = { 128, 128, 128, 127 };
            for (int j = 0; j < 4; j++) {
                m_packet[i].color0[j] = color[j];
                m_packet[i].color1[j] = color[j];
            }
            MakePacket();
            ChangeActiveBuff();
        }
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
extern unsigned char *g_pArena;
extern unsigned char *g_pCurrentArena;


static const int MODEL2FTX_TABLE[87] __attribute__((section(".rodata.model2ftx"))) = {
    5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34,
    35, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 36, 37, 38, 39, 40, 41,
    42, 43, 1, 44, 45, 37, 46, 38, 39, 47, 48, 40, 49, 50, 41,
    51, 52, 42, 53, 43, 2, 54, 42, 55, 56, 0, 3
};

struct SFlagDefs {
    int width, height;                  /* 0x00 */
    float sizeX, sizeY;                 /* 0x08 */
    float wind[3];                      /* 0x10 */
    float rot[3];                       /* 0x1c */
    float pos[3];                       /* 0x28 */
};
extern SFlagDefs s_flagDefs;

struct SClothDef {                      /* 0x54 bytes */
    int cloth;                          /* index into m_clothDataArray */
    int leader;                         /* index into m_leaderArray */
    SEulerClothDefs defs;
};
extern const SClothDef s_clothDefs[23];

void CScene00::SetupObjects()
{
    int texIndex[57];
    int handler = AddIntcHandler(2, OnHandleVSync, 0);

    g_pCurrentArena = g_pArena;
    for (int i = 0; i < 57; i++) {
        if (bUseTexture[i]) {
            const int &sectors = g_sdfTexInfo[i].size;
            int size = sectors << 11;
            UI80 *data = (UI80 *)g_pCurrentArena;

            texIndex[i] = CSceneManager::m_pTexManager->m_textures.m_num;
            CSceneManager::m_pTexManager->AddTextureFromFTX(data);
            g_pCurrentArena += size;
            Trace("Texture [%d] Index %d\n", i, texIndex[i]);
        }
    }

    for (int i = 0; i < 87; i++) {
        CModelData *model = 0;

        if (bUseModel[i]) {
            UI80 *data = (UI80 *)g_pCurrentArena;
            const int &sectors = g_sdfModelInfo[i].size;
            int size = sectors << 11;

            model = new CModelData;
            model->Create(data, texIndex[MODEL2FTX_TABLE[i]]);
            g_pCurrentArena += size;
            Trace("Model [%d]\n", i);
        }
        CSceneManager::m_modelArray.Add(model);
    }

    for (int i = 0; i < 318; i++) {
        CMotionData *motion = 0;

        if (bUseMotion[i]) {
            UI80 *data = (UI80 *)g_pCurrentArena;
            const int &sectors = g_sdfMotionInfo[i].size;
            int size = sectors << 11;

            motion = new CMotionData;
            motion->Create(data);
            g_pCurrentArena += size;
            Trace("Motion [%d] Frame %d\n", i, motion->m_pHeader->frameNum);
        }
        CSceneManager::m_motionArray.Add(motion);
    }

    const _SOpeningInfo *info = m_pOpeningInfo;
    int flagTexture;

    switch (GetLeaderArea(info->leader)) {
    case 1: flagTexture = 6; break;
    case 2: flagTexture = 14; break;
    case 3: flagTexture = 19; break;
    case 5: flagTexture = 0; break;
    case 4: flagTexture = 2; break;
    case 0:
    default: flagTexture = 5; break;
    }
    CClothData *flagData = CClothData::CreateFlagData(s_flagDefs.width, s_flagDefs.height,
                                                      s_flagDefs.sizeX, s_flagDefs.sizeY, flagTexture, true);
    m_clothDataArray.Add(flagData);
    Trace("nClothDataNum = %d\n", 22);
    for (int i = 0; i < 22; i++) {
        const int &sectors = g_sdfUserDataInfo[i].size;
        int size = sectors << 11;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        m_clothDataArray.Add((CClothData *)CreateFromSDF__10CClothDataPUI80i(g_pCurrentArena, 0, 0));   /* PC: the definition (154_GrayOut) takes three: the arena as its first, as the EE passed it; the third as the port passed it */
#else
        m_clothDataArray.Add(CClothData::CreateFromSDF((UI80 *)g_pCurrentArena, 0));
#endif
        g_pCurrentArena += size;
        Trace("Flag [%d]\n", i);
    }

    for (int i = 0; i < 28; i++) {
        CModelData *model = CSceneManager::m_modelArray[i];

        if (model) {
            SModelInfo *modelInfo = model->info;

            Trace("[LEADER %d] TexID = %d\n", i, modelInfo->texture);
            CHumanObj *leader = new CHumanObj(model, CSceneManager::m_modelArray[31], modelInfo->texture);
            if (!leader) {
                Trace("(CBaseScene::Create) Cannot create leader object.\n");
                return;
            }
            leader->SetVisible(false);
            leader->SetActive(false);
            m_leaderArray.Add(leader);
            CSceneManager::m_objArray.Add(leader);
        } else
            m_leaderArray.Add(0);
    }
    Trace("(CBaseScene::Create) Leader %d ... OK\n", 28);

    for (int i = 0; i < 33; i++) {
        int which = i <= 6 ? 53 : 54;
        CModelData *model = CSceneManager::m_modelArray[which];

        if (model) {
            SModelInfo *modelInfo = model->info;

            Trace("[HORSE %d] TexID = %d\n", i, modelInfo->texture);
            CHorseObj *horse = new CHorseObj(model, modelInfo->texture);
            horse->SetVisible(false);
            horse->SetActive(false);
            m_horseArray.Add(horse);
            CSceneManager::m_objArray.Add(horse);
        } else
            m_horseArray.Add(0);
    }

#if DW2_REGION >= DW2_REGION_EU
    int special = 0; /* FAKEMATCH: see the sidecar eu_note_f1 */
    special = rand() % 16;
#else
    int special = rand() % 16;
#endif
    if (special == 4)
        special++;
#if DW2_REGION >= DW2_REGION_EU
    int type = 0; /* FAKEMATCH: see the sidecar eu_note_f1 */
    type = rand() % 15;
#else
    int type = rand() % 15;
#endif

    for (int i = 0; i < 16; i++) {
        CModelData *model;

        if (info->bAltSoldier)
            model = CSceneManager::m_modelArray[28 + ((i & 1) ^ 1)];
        else {
            switch (type) {
            case 1: case 2: case 3: case 4: case 5:
                {
                    int which = i == special ? 30 : 28 + rand() % 2;
                    model = CSceneManager::m_modelArray[which];
                }
                break;
            case 6: case 7:
                if (i == 4)
                    model = CSceneManager::m_modelArray[28 + rand() % 2];
                else
                    model = CSceneManager::m_modelArray[28 + rand() % 3];
                break;
            default:
                model = CSceneManager::m_modelArray[28 + rand() % 2];
                break;
            }
        }

        if (model) {
            SModelInfo *modelInfo = model->info;
            CHumanObj *soldier = new CHumanObj(model, CSceneManager::m_modelArray[31], modelInfo->texture);
            if (!soldier) {
                Trace("(CBaseScene::Create) Cannot create soldier object.\n");
                return;
            }
            soldier->SetVisible(false);
            soldier->SetActive(false);
            m_soldierArray.Add(soldier);
            CSceneManager::m_objArray.Add(soldier);
        } else
            m_soldierArray.Add(0);
    }
    Trace("(CBaseScene::Create) Soldier %d ... OK\n", 16);

    CEulerClothObj *flag = new CEulerClothObj(*flagData, 0, s_clothDefs[0].defs);
    m_clothArray.Add(flag);
    flag->SetWind(CVector(s_flagDefs.wind[0], s_flagDefs.wind[1], s_flagDefs.wind[2], 0));
    flag->SetVisible(false);
    flag->Activate(false);
    flag->RotateX(s_flagDefs.rot[0]);
    flag->RotateY(s_flagDefs.rot[1]);
    flag->RotateZ(s_flagDefs.rot[2]);
    flag->position.Set(s_flagDefs.pos[0], s_flagDefs.pos[1], s_flagDefs.pos[2]);
    for (int i = 1; i < 23; i++) {
        const SClothDef *def = &s_clothDefs[i];

        int leader = def->leader;

        if (bUseModel[leader] && def->cloth < 23) {
            int data = def->cloth;
            CEulerClothObj *cloth = new CEulerClothObj(*m_clothDataArray[data], m_leaderArray[leader], s_clothDefs[i].defs);
            m_clothDataArray[data]->SetTextureID(m_leaderArray[leader]->texture);
            m_clothArray.Add(cloth);
            m_leaderArray[leader]->AttachCloth(cloth);
        } else
            m_clothArray.Add(0);
    }
    Trace("(CBaseScene::Create) Cloth %d ... OK\n", 23);

    SR::CreateStage();
    Trace("(CBaseScene::Create) Stage ... OK\n");

#if DW2_REGION >= DW2_REGION_EU
    CSpriteManager *spriteManager = 0; /* FAKEMATCH: see the sidecar eu_note_f1 */
    spriteManager = CSceneManager::m_pSpriteManager;
#else
    CSpriteManager *spriteManager = CSceneManager::m_pSpriteManager;
#endif
#if DW2_REGION >= DW2_REGION_EU
    CTexture *texture = 0; /* FAKEMATCH: see the sidecar eu_note_f1 */
    texture = CSceneManager::m_pTexManager->m_textures[1];
#else
    CTexture *texture = CSceneManager::m_pTexManager->m_textures[1];
#endif
#if DW2_REGION >= DW2_REGION_EU
    short width = 0; /* FAKEMATCH: see the sidecar eu_note_f1 */
    width = texture->GetWidth();
#else
    short width = texture->GetWidth();
#endif
#if DW2_REGION >= DW2_REGION_EU
    short height = 0; /* FAKEMATCH: see the sidecar eu_note_f1 */
    height = texture->GetHeight();
#else
    short height = texture->GetHeight();
#endif
    CSprite *sprite = new CSprite(0.0f, 0.0f, 640.0f, 224.0f, width, height, 4);
    spriteManager->m_sprites.Add(sprite);
    CSceneManager::m_pSpriteManager->m_sprites[0]->m_bVisible = 0;
    Trace("(CBaseScene::Create) Sprite ... OK\n");
    Trace("(CBaseScene::Create) Font ... OK\n");

    if (CSceneManager::m_modelArray[30]) {
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[30]]);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0, 0);
#endif
    }
    if (CSceneManager::m_modelArray[28]) {
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[28]]);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0, 0);
#endif
    }
    if (CSceneManager::m_modelArray[29]) {
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[29]]);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0, 0);
#endif
    }
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);
#else
    sceGsSyncPath(0, 0);
#endif
    for (int i = 31; i < 53; i++) {
#if DW2_REGION < DW2_REGION_EU  /* SLES_500.57 only flushes here: no FixTexture in this loop */
        CSceneManager::m_pTexManager->FixTexture(texIndex[MODEL2FTX_TABLE[i]]);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0, 0);
#endif
    }

    DisableIntc(2);
    RemoveIntcHandler(2, handler);
    EnableIntc(2);
}
