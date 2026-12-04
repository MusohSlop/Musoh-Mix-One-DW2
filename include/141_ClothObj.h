#ifndef DW2_141_CLOTHOBJ_H
#define DW2_141_CLOTHOBJ_H
/* ClothObj.cpp: CClothData / CClothObj layout from the original accesses (ctor 0x2e5688,
   GetCurrentFixedVertex 0x2e5188, Update 0x2e63a0, dtor, AddChunk, CalcNormalVector). */
extern "C" {
void *memalign(unsigned int align, unsigned int size);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memset(void *p, int c, __SIZE_TYPE__ n);
#else
void *memset(void *p, int c, unsigned int n);
#endif
void sceVu0CopyVector(float *dst, float *src);
void sceVu0CopyMatrix(float (*dst)[4], float (*src)[4]);
void sceVu0MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4]);
void sceVu0SubVector(float *v0, float *v1, float *v2);
void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
}

typedef float FVECTOR4[4];
typedef float FMATRIX4[4][4];

#define SCE_VIF1_SET_UNPACK(vuaddr, num, cmd, irq) \
    ((unsigned int)(vuaddr) | ((unsigned int)(num) << 16) | ((unsigned int)(0x60 | (cmd)) << 24) | ((unsigned int)(irq) << 31))

inline void *operator new(unsigned int, void *p) throw() { return p; }

class __attribute__((aligned(16))) CVector {
public:
    float v[4];
    CVector() { Unit(); }
    CVector(const CVector &src) { sceVu0CopyVector(v, (CVector &)src); }
    void Unit();
    operator FVECTOR4 &();
    CVector &operator*=(float f);
    CVector &operator+=(const CVector &src);
    CVector &operator-=(const CVector &src);
    CVector &operator/=(float f);
};

class CMatrix {
public:
    float m[4][4];
    CMatrix() { Unit(); }
    void Unit();
    void Inverse();
    operator FMATRIX4 &();
    CMatrix &operator*=(const CMatrix &src);
    CMatrix &operator=(CMatrix &src) { sceVu0CopyMatrix(m, src); return *this; }
};

class CVector3N {
public:
    CVector *m_data;            /* 0x00 */
    CVector *m_end;             /* 0x04 */
    int m_count;                /* 0x08 */
    CVector3N(int n, const CVector &init) : m_count(n)
    {
        if (n > 0) {
            m_data = (CVector *)memalign(16, n * sizeof(CVector));
            for (int i = 0; i < n; i++)
                new (&m_data[i]) CVector(init);
            m_end = m_data + n;
        }
    }
    ~CVector3N();
    CVector &operator[](unsigned int i) { return m_data[i]; }
};

namespace CUt {
template <class T, int N> class CPtrArray2 {
public:
    T *m_item[N];
    int m_count;
    T **m_begin;
    T **m_end;
    T **&Begin() { m_begin = m_item; return m_begin; }
    T **&End() { m_end = m_item + m_count; return m_end; }
    CPtrArray2() { memset(m_item, 0, sizeof(m_item)); m_count = 0; }
    ~CPtrArray2();
    void Add(T *p) { m_item[m_count++] = p; }
};
}

struct SPacketVertex { float x, y, z; };

struct SClothFlag {
    unsigned char fixedPosition : 1, fixedNormal : 1, pad : 6;
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC: the cloth record's pointer words stay 4 bytes on x86-64 (offsets: the record's from the record, a packet's
   from the packet; CClothData::Create, slot_D298), read and stored as the pointers they are (dw2_fileptr.h) */
struct SClothTex {
    DW2_REL32_IN(unsigned int, 0x00) addr; /* 0x00 */
    unsigned int size;          /* 0x04 */
    char pad8[6];
    unsigned short texture;     /* 0x0e */
    int VertexCount() const
    {
        int n = addr[1] & 0x7fff;
        if (!n)
            n = addr[4] & 0x7fff;
        return n;
    }
};
#else
struct SClothTex {
    unsigned int *addr;         /* 0x00 */
    unsigned int size;          /* 0x04 */
    char pad8[6];
    unsigned short texture;     /* 0x0e */
    int VertexCount() const
    {
        int n = addr[1] & 0x7fff;
        if (!n)
            n = addr[4] & 0x7fff;
        return n;
    }
};
#endif

struct SCollisionObjData { char data[0x60]; };

class CCollisionObject {
public:
    static CCollisionObject *CreateCollisionObject(const SCollisionObjData &data);
    virtual ~CCollisionObject();
};

/* model matrices: three CMatrix per joint, the joint matrix is the third */
struct SJointMatrix { CMatrix local, world, joint; };

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char m_pad0[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_m_pad0_60[128]; void *dw2_pe0; char dw2_m_pad0_e4[4]; void *dw2_pe8; char dw2_m_pad0_ec[12]; void *dw2_pf8; char dw2_m_pad0_fc[12];
    SJointMatrix *m_matrices[2];    /* 0x108 */
    char m_pad110[0]; void *dw2_p110; void *dw2_p114;
    int m_current;                  /* 0x118 */
    bool m_active;                  /* 0x11c */
    CMatrix &JointMatrix(int joint) const { return m_matrices[m_current][joint].joint; }
};
#else
class CBaseModelObj {
public:
    char m_pad0[0x108];
    SJointMatrix *m_matrices[2];    /* 0x108 */
    char m_pad110[8];
    int m_current;                  /* 0x118 */
    bool m_active;                  /* 0x11c */
    CMatrix &JointMatrix(int joint) const { return m_matrices[m_current][joint].joint; }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothData {
public:
    char m_pad0[8];
    int m_rootJoint;                /* 0x08 */
    unsigned int m_blockCount;      /* 0x0c */
    unsigned int m_count;           /* 0x10 */
    char m_pad14[4];
    unsigned int m_primCount;       /* 0x18 */
    unsigned int m_primCount2;      /* 0x1c */
    unsigned int m_collisionCount;  /* 0x20 */
    char m_pad24[8];
    DW2_REL32_IN(SClothFlag, 0x2c) m_flags;            /* 0x2c (PC: see SClothTex) */
    DW2_REL32_IN(int, 0x30) m_quads;                   /* 0x30 */
    DW2_REL32_IN(CVector, 0x34) m_basePos;             /* 0x34 */
    DW2_REL32_IN(CVector, 0x38) m_baseNormal;          /* 0x38 */
    DW2_REL32_IN(int, 0x3c) m_weights;                 /* 0x3c */
    DW2_REL32_IN(SClothTex, 0x40) m_tex;               /* 0x40 */
    DW2_REL32_IN(SCollisionObjData, 0x44) m_collision; /* 0x44 */
    unsigned int Count() const { return m_count; }
    SClothTex *Tex(unsigned int i) const { return &m_tex[i]; }
    unsigned int CollisionCount() const { return m_collisionCount; }
    bool IsSkinned() const { return m_blockCount >= 2; }
    int FixedPosition(unsigned int i) const { return m_flags[i].fixedPosition; }
    int FixedNormal(unsigned int i) const { return m_flags[i].fixedNormal; }
    bool GetCurrentFixedVertex(const CBaseModelObj &model, CVector3N &pos, CVector3N &normal, bool local) const;
};
typedef char dw2_size_CClothData[sizeof(CClothData) == 0x48 ? 1 : -1];
#else
class CClothData {
public:
    char m_pad0[8];
    int m_rootJoint;                /* 0x08 */
    unsigned int m_blockCount;      /* 0x0c */
    unsigned int m_count;           /* 0x10 */
    char m_pad14[4];
    unsigned int m_primCount;       /* 0x18 */
    unsigned int m_primCount2;      /* 0x1c */
    unsigned int m_collisionCount;  /* 0x20 */
    char m_pad24[8];
    SClothFlag *m_flags;            /* 0x2c */
    int *m_quads;                   /* 0x30 */
    CVector *m_basePos;             /* 0x34 */
    CVector *m_baseNormal;          /* 0x38 */
    int *m_weights;                 /* 0x3c */
    SClothTex *m_tex;               /* 0x40 */
    SCollisionObjData *m_collision; /* 0x44 */
    unsigned int Count() const { return m_count; }
    SClothTex *Tex(unsigned int i) const { return &m_tex[i]; }
    unsigned int CollisionCount() const { return m_collisionCount; }
    bool IsSkinned() const { return m_blockCount >= 2; }
    int FixedPosition(unsigned int i) const { return m_flags[i].fixedPosition; }
    int FixedNormal(unsigned int i) const { return m_flags[i].fixedNormal; }
    bool GetCurrentFixedVertex(const CBaseModelObj &model, CVector3N &pos, CVector3N &normal, bool local) const;
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CMatrix m_matrix;               /* 0x00 */
    struct SPosition {
        float x, y, z, w;
        void Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    } m_position;                   /* 0x40 */
    float m_scale;                  /* 0x50 */
    short m_texture;                /* 0x54 */
    unsigned char m_active, m_visible, m_flags;
    CBaseObj()
    {
        m_position.Set(0.0f, 0.0f, 0.0f, 1.0f);
        m_scale = 1.0f;
        m_texture = 0;
        m_active = 1;
        m_visible = 1;
        m_flags = 0;
    }
    virtual ~CBaseObj();
    virtual void Update() = 0;
    virtual void Render3() = 0;
    virtual void Render4() = 0;
    virtual void Virtual5();
    virtual void Virtual6();
};
#else
class CBaseObj {
public:
    CMatrix m_matrix;               /* 0x00 */
    struct SPosition {
        float x, y, z, w;
        void Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    } m_position;                   /* 0x40 */
    float m_scale;                  /* 0x50 */
    short m_texture;                /* 0x54 */
    unsigned char m_active, m_visible, m_flags;
    CBaseObj()
    {
        m_position.Set(0.0f, 0.0f, 0.0f, 1.0f);
        m_scale = 1.0f;
        m_texture = 0;
        m_active = 1;
        m_visible = 1;
        m_flags = 0;
    }
    virtual ~CBaseObj();
    virtual void Update() = 0;
    virtual void Render3() = 0;
    virtual void Render4() = 0;
    virtual void Virtual5();
    virtual void Virtual6();
};
#endif

class CClothObj : public CBaseObj {
public:
    class CClothPrim {
    public:
        SClothTex *tex;             /* 0x00 */
        unsigned int *buf[2];       /* 0x04 */
        int qwc;                    /* 0x0c */
        int index;                  /* 0x10 */
        CClothPrim(SClothTex *t) : tex(t), index(0)
        {
            int n = t->VertexCount();
            int q = (n * 6 + 5) / 4;
            qwc = q;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            /* PC: this frame's vertices from word 1 (CLOTH_UPDATE_PACKET), handed to the natives by name
               (dw2_scene_stream in AddChunk): no UNPACK before them, no MSCNT after */
            for (int j = 0; j < 2; j++)
                buf[j] = (unsigned int *)memalign(16, qwc * 16);
#else
            int words = q * 4 - 2;
            int rest = words - n * 6;
            unsigned int vif = SCE_VIF1_SET_UNPACK(n * 2 + 1 | 0x8000, n * 2, 0x08, 0);
            for (int j = 0; j < 2; j++) {
                unsigned int *p = buf[j] = (unsigned int *)memalign(16, qwc * 16);
                p[0] = vif;
                p = &p[n * 6 + 1];
                *p++ = 0x17000000;
                for (int k = 0; k < rest; k++)
                    *p++ = 0;
            }
#endif
        }
        ~CClothPrim();
    };
    const CClothData *m_data;       /* 0x60 */
    const CBaseModelObj *m_parent;  /* 0x64 */
    CUt::CPtrArray2<CClothPrim, 4096> m_prim;            /* 0x68 */
    CUt::CPtrArray2<CClothPrim, 4096> m_prim2;           /* 0x4074 */
    CVector3N m_pos;                /* 0x8080 */
    CVector3N m_normal;             /* 0x808c */
    CVector3N m_prev;               /* 0x8098 */
    float m_scale2;                 /* 0x80a4 */
    bool m_simulate;                /* 0x80a8 */
    int m_frame;                    /* 0x80ac */
    bool m_reset;                   /* 0x80b0 */
    bool m_b80b4;                   /* 0x80b4 */
    CUt::CPtrArray2<CCollisionObject, 4096> m_collision; /* 0x80b8 */
    CClothObj(const CClothData &data, const CBaseModelObj *parent, float scale);
    virtual ~CClothObj();
    virtual void Update();
    virtual void Render3();
    virtual void Render4();
    virtual void Virtual5();
    virtual void Simulate(float dt) = 0;
    void RecoverInitialState();
    void GetLocalToWorldMatrix(CMatrix &matrix) const;
    bool IsVertexFixed(unsigned int i) const;
    bool IsNormalFixed(unsigned int i) const;
    const CVector &GetPosition(unsigned int i) const;
    const CVector &GetNormal(unsigned int i) const;
};

/* packet refresh over one primitive array (written out per array in Update) */
#define CLOTH_PACKET_BEGIN(prims)                                               \
    for (it = (prims).Begin(); it != (prims).End(); it++) {                     \
        CClothPrim *prim = *it;                                                 \
        prim->index = (prim->index + 1) % 2;                                    \
        SClothTex *tex = prim->tex;                                             \
        int n = tex->VertexCount();                                             \
        unsigned int *index = tex->addr + tex->size * 4;
#define CLOTH_PACKET_END }

#define CLOTH_UPDATE_PACKET(prims)                                              \
    CLOTH_PACKET_BEGIN(prims)                                                   \
        float *p = (float *)prim->buf[prim->index];                             \
        p++;                                                                    \
        for (int k = 0; k < n; k++) {                                           \
            const CVector &v = GetPosition(index[k]);                           \
            *p++ = v.v[0]; *p++ = v.v[1]; *p++ = v.v[2];                        \
        }                                                                       \
        for (int k = 0; k < n; k++) {                                           \
            const CVector &v = GetNormal(index[k]);                             \
            *p++ = v.v[0]; *p++ = v.v[1]; *p++ = v.v[2];                        \
        }                                                                       \
    CLOTH_PACKET_END

#define CLOTH_UPDATE_FIXED_PACKET(prims)                                        \
    CLOTH_PACKET_BEGIN(prims)                                                   \
        SPacketVertex *p = (SPacketVertex *)(prim->buf[prim->index] + 1);       \
        for (int k = 0; k < n; k++) {                                           \
            if (IsVertexFixed(index[k]))                                        \
                p[k] = *(const SPacketVertex *)&GetPosition(index[k]);          \
        }                                                                       \
        p += n;                                                                 \
        for (int k = 0; k < n; k++) {                                           \
            if (IsNormalFixed(index[k]))                                        \
                p[k] = *(const SPacketVertex *)&GetNormal(index[k]);            \
        }                                                                       \
    CLOTH_PACKET_END

#endif
