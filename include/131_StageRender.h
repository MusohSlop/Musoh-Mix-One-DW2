/* StageRender.cpp (namespace SR): stage ground/object DMA chains and the stage setup.
   C++ (cc1plus 2.9, -fno-exceptions); functions keep their mangled names via extern "C". */
#ifndef STAGERENDER_131_H
#define STAGERENDER_131_H

typedef unsigned int U;
typedef unsigned char u_char;

extern float g_fPI;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTextureManager {
public:
    char pad0[0]; void *dw2_p0[4096]; char dw2_pad0_4000[4]; void *dw2_p4004[4098]; char dw2_pad0_800c[4]; void *dw2_p8010[2]; char dw2_pad0_8018[16]; void *dw2_p8028; char dw2_pad0_802c[4];
    int m_baseTexture;          /* 0x8030 */
};
#else
class CTextureManager {
public:
    char pad0[0x8030];
    int m_baseTexture;          /* 0x8030 */
};
#endif

class CModelData;

class CVector;

class CMatrix {
public:
    float m[4][4];
    CMatrix() { Unit(); }
    void Unit();
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
    void Translate(const CVector &v);
} __attribute__((aligned(16)));

class CVector {
public:
    float x, y, z, w;
    CVector(float vx, float vy, float vz, float vw) { x = vx; y = vy; z = vz; w = vw; }
    void Set(float vx, float vy, float vz) { x = vx; y = vy; z = vz; }
} __attribute__((aligned(16)));

class CCamera {
public:
    char pad0[444];
    float m_near;               /* 0x1bc */
    char pad1c0[12];
    float m_far;                /* 0x1cc */
};

/* old g++ places the vtable pointer after the members of the first polymorphic class */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CFixModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CMatrix m_matrix;           /* 0x00 */
    CModelData *m_pModel;       /* 0x40 */
    int m_bVisible;             /* 0x44 */
    int m_bChunk;               /* 0x48 */
                                /* vtable 0x4c */
    virtual ~CFixModelObj();
    virtual U *Render(U *, CTextureManager *);
    virtual U *RenderAlpha(U *, CTextureManager *);
    CFixModelObj()
    {
        m_pModel = 0;
        m_bVisible = 1;
        m_bChunk = 0;
        m_matrix.RotateX(g_fPI);
    }
    void SetDefaultMatrix();
};
#else
class CFixModelObj {
public:
    CMatrix m_matrix;           /* 0x00 */
    CModelData *m_pModel;       /* 0x40 */
    int m_bVisible;             /* 0x44 */
    int m_bChunk;               /* 0x48 */
                                /* vtable 0x4c */
    virtual ~CFixModelObj();
    virtual U *Render(U *, CTextureManager *);
    virtual U *RenderAlpha(U *, CTextureManager *);
    CFixModelObj()
    {
        m_pModel = 0;
        m_bVisible = 1;
        m_bChunk = 0;
        m_matrix.RotateX(g_fPI);
    }
    void SetDefaultMatrix();
};
#endif

class CFixModelObj2 : public CFixModelObj {
public:
    int m_texture;              /* 0x50 */
    virtual ~CFixModelObj2();
    CFixModelObj2() { m_texture = 0; }
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CMatrix root;               /* 0x00 */
    CVector position;           /* 0x40 */
    float scale;                /* 0x50 */
    short texture;              /* 0x54 */
    unsigned char visible;      /* 0x56 */
    unsigned char active;       /* 0x57 */
    unsigned char flags;        /* 0x58 */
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
    void SetTexture(int id) { texture = id; }
    void RotateX(float angle);
};
#else
class CBaseObj {
public:
    CMatrix root;               /* 0x00 */
    CVector position;           /* 0x40 */
    float scale;                /* 0x50 */
    short texture;              /* 0x54 */
    unsigned char visible;      /* 0x56 */
    unsigned char active;       /* 0x57 */
    unsigned char flags;        /* 0x58 */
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
    void SetTexture(int id) { texture = id; }
    void RotateX(float angle);
};
#endif

struct CPlaneVertex;

class CPlaneData2 {
public:
    CPlaneVertex *m_vertex;     /* 0x00 */
    int m_rows;                 /* 0x04 */
    int m_cols;                 /* 0x08 */
                                /* vtable 0x0c */
    virtual ~CPlaneData2();
    CPlaneData2() { m_vertex = 0; }
    void SetRowColumn(int rows, int cols, float width, float depth);
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CPlaneObj2 : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CPlaneData2 *m_pData;       /* 0x60 */
    float m_u, m_v;             /* 0x64 */
    float m_du, m_dv;           /* 0x6c */
    virtual ~CPlaneObj2();
    CPlaneObj2(CPlaneData2 &data, int material) : CBaseObj(material)
    {
        m_pData = &data;
        m_du = 1.0f / 600.0f;
        m_dv = 1.0f / 600.0f;
        m_u = m_v = 0;
    }
    void SetAccel(float du, float dv) { m_dv = dv; m_du = du; }
};
#else
class CPlaneObj2 : public CBaseObj {
public:
    CPlaneData2 *m_pData;       /* 0x60 */
    float m_u, m_v;             /* 0x64 */
    float m_du, m_dv;           /* 0x6c */
    virtual ~CPlaneObj2();
    CPlaneObj2(CPlaneData2 &data, int material) : CBaseObj(material)
    {
        m_pData = &data;
        m_du = 1.0f / 600.0f;
        m_dv = 1.0f / 600.0f;
        m_u = m_v = 0;
    }
    void SetAccel(float du, float dv) { m_dv = dv; m_du = du; }
};
#endif

/* stage object placement table entry (POSTBL_*): rotation, then translation */
struct SPosTbl {
    float rx, ry, rz;
    float x, y, z;
};

enum OP_TIME { OP_TIME_0 };
enum OP_WEATHER { OP_WEATHER_0 };

template <class T, int N> struct CPtrArray {
    T *m_data[N];
    int m_count;
    T *operator[](int i) { return m_data[i]; }
    void Add(T *p) { m_data[m_count++] = p; }
};

struct SFogColor {
    u_char r, g, b;
    SFogColor(u_char cr, u_char cg, u_char cb) { b = cb; g = cg; r = cr; }
};

extern int g_nStageID, g_bVisible;
extern float g_fRotate;
/* file-static objects of StageRender.cpp (local .bss/.sbss symbols in the original); the unit that
   holds the static initializer defines them */
#ifdef SR_DEFINE_OBJECTS
static SFogColor g_fogColor[1] = { SFogColor(0x80, 0x80, 0x80) };
static CPlaneData2 g_planeData;
static CPlaneObj2 g_planeObj(g_planeData, 0);
#else
/* The isolated render units address the first RGB record directly. */
extern SFogColor g_fogColor;
extern CPlaneData2 g_planeData;
extern CPlaneObj2 g_planeObj;
#endif
extern CPtrArray<CFixModelObj, 4096> _10CBaseScene$m_stageArray;
extern CPtrArray<CModelData, 4096> _13CSceneManager$m_modelArray;
extern CCamera *_13CSceneManager$m_pCamera;
extern CTextureManager *_13CSceneManager$m_pTexManager;
extern "C" {
extern const U FixEngine[], NoLightEngine[];
U *SetupFogColor__2PUPUiUcUcUc(U *, u_char, u_char, u_char);
U *DisableAlphaBlend__2PUPUi(U *);
U *EnableAlphaBlend__2PUPUi(U *);
U *AddChunkNormalPacket__2CSPUiP12CFixModelObj(U *, CFixModelObj *);
}

static inline U *Engine(U *p, const U *engine, U tag) { p[0] = tag; p[1] = (U)engine; p += 2; return p; }

/* VIF/GIF words of one fixed-engine model: MSCAL object pointer, unpack header, end tag */
#define SR_MODEL(p, obj, w2) \
    p[0] = 0x40000004; \
    p[1] = (U)(obj); \
    p += 2; \
    *p++ = (w2); \
    *p++ = 0x6c04000f; \
    p[0] = 0x10000000; \
    p[1] = 0; \
    p += 2; \
    *p++ = 0x14000000; \
    *p++ = 0;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
/* PC (the scenes drawn natively): an object's matrix and its MSCAL 0 as a scene job, in place of SR_MODEL */
#define SR_MODEL_PC(p, obj) p = dw2_scene_object(p, &(obj)->m_matrix);
#endif

#endif
