/* ClothObj.cpp: CClothObj destructor. Layout from the original accesses:
   CBaseObj data 0x5c + vptr, three CU::CPtrArray<...,4096> (0x400c bytes each), three CVector3N. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CVector3N {               /* PC: the array's two pointers and its count (141_ClothObj.h), 64-bit-sized */
public:
    void *m_data, *m_end;
    int m_count;
    ~CVector3N();
};
#else
class CVector3N {
public:
    float x, y, z;
    ~CVector3N();
};
#endif

class CMatrix;
class CTextureManager;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char m_base[0x5c];
    virtual ~CBaseObj();
    virtual void Update() = 0;
    virtual void AddChunkNormalPacket(unsigned int *packet, CTextureManager *texture) = 0;
    virtual void AddChunkAlphaPacket(unsigned int *packet, CTextureManager *texture) = 0;
    virtual void AddChunkShadowPacket(unsigned int *packet, float (*light)[4]) = 0;
    virtual bool ClipTest(CMatrix &matrix);
};
#else
class CBaseObj {
public:
    char m_base[0x5c];
    virtual ~CBaseObj();
    virtual void Update() = 0;
    virtual void AddChunkNormalPacket(unsigned int *packet, CTextureManager *texture) = 0;
    virtual void AddChunkAlphaPacket(unsigned int *packet, CTextureManager *texture) = 0;
    virtual void AddChunkShadowPacket(unsigned int *packet, float (*light)[4]) = 0;
    virtual bool ClipTest(CMatrix &matrix);
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CCollisionObject {
public:
    char m_data[0x248]; void *dw2_p248;     /* PC: the collision data pointer at 0x248 */
    virtual ~CCollisionObject();
};
#else
class CCollisionObject {
public:
    char m_data[0x24c];
    virtual ~CCollisionObject();
};
#endif

namespace CU {
template <class T, int N> class CPtrArray {
public:
    T *m_item[N];
    int m_count;
    T **m_begin;
    T **m_end;
    T **&Begin() { m_begin = m_item; return m_begin; }
    T **&End() { m_end = m_item + m_count; return m_end; }
    void DeleteAll()
    {
        for (T **it = End(); it != Begin();) {
            --it;
            delete *it;
        }
    }
    void RemoveAll()
    {
        int i;
        for (i = 0; i < m_count; i++) {
            m_item[i] = 0;
        }
        m_count = 0;
    }
    ~CPtrArray();
};
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothObj : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    class CClothPrim {
    public:
        ~CClothPrim();
    };
    int m_pad60[0]; void *dw2_p60[2];
    CU::CPtrArray<CClothPrim, 4096> m_prim;           /* 0x68 */
    CU::CPtrArray<CClothPrim, 4096> m_prim2;          /* 0x4074 */
    CVector3N m_v0, m_v1, m_v2;                         /* 0x8080 */
    int m_pad80a4[5];
    CU::CPtrArray<CCollisionObject, 4096> m_collision; /* 0x80b8 */
    /* Vtable slots (0x3b60f8): tf, dtor, Update, AddChunkNormal/Alpha/ShadowPacket, ClipTest, Simulate (pure).
       All overriders take their CBaseObj slot, so declaration order here does not change the layout.
       Update is declared first so this one-function unit references _vt$9CClothObj instead of emitting it:
       in the original TU the vtable is followed by the CCylinderCollisionObject/CCollisionObject vtables and
       only then by the type-name strings, which a single-function object cannot reproduce. */
    virtual void Update();
    virtual ~CClothObj();
    virtual void AddChunkNormalPacket(unsigned int *packet, CTextureManager *texture);
    virtual void AddChunkAlphaPacket(unsigned int *packet, CTextureManager *texture);
    virtual void AddChunkShadowPacket(unsigned int *packet, float (*light)[4]);
    virtual void Simulate(float dt) = 0;
};
#else
class CClothObj : public CBaseObj {
public:
    class CClothPrim {
    public:
        ~CClothPrim();
    };
    int m_pad60[2];
    CU::CPtrArray<CClothPrim, 4096> m_prim;           /* 0x68 */
    CU::CPtrArray<CClothPrim, 4096> m_prim2;          /* 0x4074 */
    CVector3N m_v0, m_v1, m_v2;                         /* 0x8080 */
    int m_pad80a4[5];
    CU::CPtrArray<CCollisionObject, 4096> m_collision; /* 0x80b8 */
    /* Vtable slots (0x3b60f8): tf, dtor, Update, AddChunkNormal/Alpha/ShadowPacket, ClipTest, Simulate (pure).
       All overriders take their CBaseObj slot, so declaration order here does not change the layout.
       Update is declared first so this one-function unit references _vt$9CClothObj instead of emitting it:
       in the original TU the vtable is followed by the CCylinderCollisionObject/CCollisionObject vtables and
       only then by the type-name strings, which a single-function object cannot reproduce. */
    virtual void Update();
    virtual ~CClothObj();
    virtual void AddChunkNormalPacket(unsigned int *packet, CTextureManager *texture);
    virtual void AddChunkAlphaPacket(unsigned int *packet, CTextureManager *texture);
    virtual void AddChunkShadowPacket(unsigned int *packet, float (*light)[4]);
    virtual void Simulate(float dt) = 0;
};
#endif

CClothObj::~CClothObj()
{
    for (CCollisionObject **it = m_collision.End(); it != m_collision.Begin();) {
        --it;
        delete *it;
    }
    m_collision.RemoveAll();
    for (CClothPrim **it = m_prim2.End(); it != m_prim2.Begin();) {
        --it;
        delete *it;
    }
    m_prim2.RemoveAll();
    for (CClothPrim **it = m_prim.End(); it != m_prim.Begin();) {
        --it;
        delete *it;
    }
    m_prim.RemoveAll();
}
