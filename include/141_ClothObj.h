#ifndef DW2_141_CLOTHOBJ_H
#define DW2_141_CLOTHOBJ_H
/* ClothObj.cpp: CClothData / CClothObj layout from the original accesses (ctor 0x2e5688,
   GetCurrentFixedVertex 0x2e5188, Update 0x2e63a0, dtor, AddChunk, CalcNormalVector). */
extern "C" {
void *memalign(unsigned int align, unsigned int size);
void *memset(void *p, int c, unsigned int n);
void sceVu0CopyVector(float *dst, float *src);
void sceVu0CopyMatrix(float (*dst)[4], float (*src)[4]);
void sceVu0MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4]);
void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
}

typedef float FVECTOR4[4];
typedef float FMATRIX4[4][4];

#define SCE_VIF1_SET_UNPACK(vuaddr, num, cmd, irq) \
    ((unsigned int)(vuaddr) | ((unsigned int)(num) << 16) | ((unsigned int)(0x60 | (cmd)) << 24) | ((unsigned int)(irq) << 31))

inline void *operator new(unsigned int, void *p) throw() { return p; }

class CVector {
public:
    float v[4];
    CVector() { Unit(); }
    CVector(const CVector &src) { sceVu0CopyVector(v, (CVector &)src); }
    void Unit();
    operator FVECTOR4 &();
    CVector &operator*=(float f);
    CVector &operator+=(const CVector &src);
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
    CPtrArray2() { memset(m_item, 0, sizeof(m_item)); m_count = 0; }
    ~CPtrArray2();
    void Add(T *p) { m_item[m_count++] = p; }
};
}

struct SClothFlag {
    unsigned char fixedPosition : 1, fixedNormal : 1, pad : 6;
};

struct SClothTex {
    unsigned int *addr;         /* 0x00 */
    unsigned int size;          /* 0x04 */
    char pad8[6];
    unsigned short texture;     /* 0x0e */
};

struct SCollisionObjData { char data[0x60]; };

class CCollisionObject {
public:
    static CCollisionObject *CreateCollisionObject(const SCollisionObjData &data);
    virtual ~CCollisionObject();
};

/* model matrices: three CMatrix per joint, the joint matrix is the third */
struct SJointMatrix { CMatrix local, world, joint; };

class CBaseModelObj {
public:
    char m_pad0[0x108];
    SJointMatrix *m_matrices[2];    /* 0x108 */
    char m_pad110[8];
    int m_current;                  /* 0x118 */
    CMatrix &JointMatrix(int joint) const { return m_matrices[m_current][joint].joint; }
};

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
    int FixedPosition(unsigned int i) const { return m_flags[i].fixedPosition; }
    int FixedNormal(unsigned int i) const { return m_flags[i].fixedNormal; }
    bool GetCurrentFixedVertex(const CBaseModelObj &model, CVector3N &pos, CVector3N &normal, bool local) const;
};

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
};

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
            unsigned int *pk = t->addr;
            int n = pk[1] & 0x7fff;
            if (!n)
                n = pk[4] & 0x7fff;
            int q = (n * 6 + 5) / 4;
            qwc = q;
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
    bool m_b80a8;                   /* 0x80a8 */
    int m_80ac;
    bool m_reset;                   /* 0x80b0 */
    bool m_b80b4;                   /* 0x80b4 */
    CUt::CPtrArray2<CCollisionObject, 4096> m_collision; /* 0x80b8 */
    CClothObj(const CClothData &data, const CBaseModelObj *parent, float scale);
    virtual ~CClothObj();
    void Update();
    void CalcNormalVector();
};

#endif
