/* ClothObj.cpp: CClothObj destructor. Layout from the original accesses:
   CBaseObj data 0x5c + vptr, three CUt::CPtrArray2<...,4096> (0x400c bytes each), three CVector3N. */
class CVector3N {
public:
    float x, y, z;
    ~CVector3N();
};

class CBaseObj {
public:
    char m_base[0x5c];
    virtual ~CBaseObj();
};

class CCollisionObject {
public:
    char m_data[0x24c];
    virtual ~CCollisionObject();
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
    ~CPtrArray2();
};
}

class CClothObj : public CBaseObj {
public:
    class CClothPrim {
    public:
        ~CClothPrim();
    };
    int m_pad60[2];
    CUt::CPtrArray2<CClothPrim, 4096> m_prim;           /* 0x68 */
    CUt::CPtrArray2<CClothPrim, 4096> m_prim2;          /* 0x4074 */
    CVector3N m_v0, m_v1, m_v2;                         /* 0x8080 */
    int m_pad80a4[5];
    CUt::CPtrArray2<CCollisionObject, 4096> m_collision; /* 0x80b8 */
    virtual ~CClothObj();
};

CClothObj::~CClothObj()
{
    m_collision.DeleteAll();
    m_collision.RemoveAll();
    m_prim2.DeleteAll();
    m_prim2.RemoveAll();
    m_prim.DeleteAll();
    m_prim.RemoveAll();
}
