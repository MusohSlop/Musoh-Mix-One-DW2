/* CEulerClothObj::CEulerClothObj(const CClothData &, const CBaseModelObj *, const SEulerClothDefs &) (0x2e9730).
 * Written from the asm (wave6/big2c); layouts from the exact destructor (slot_F120) and Create*Interaction units. */
extern "C" {
void *memalign(unsigned, unsigned);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memset(void *, int, __SIZE_TYPE__);
#else
void *memset(void *, int, unsigned);
#endif
void Unit__7CVector(void *);
void *__opRA3_f__7CVector(void *);
void sceVu0CopyVector(void *, void *);
void ZeroClear__9CVector3N(void *);
}
inline void *operator new(unsigned, void *p) throw() { return p; }

class CVector {
public:
    float x, y, z, w;
    CVector() { Unit__7CVector(this); }
    CVector(float a, float b, float c) : x(a), y(b), z(c), w(1.0f) {}
    CVector(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    CVector(const CVector &s) { sceVu0CopyVector(this, __opRA3_f__7CVector((void *)&s)); }
} __attribute__((aligned(16)));

struct SDegree {
    CVector direction;
    int freedom;
    SDegree(CVector v, int f) : direction(v), freedom(f) {}
};

static inline SDegree FullFreedom(const CVector &direction)
{
    return SDegree(direction, 3);
}

class CVector3N {
public:
    CVector *data, *last;
    int count;
    CVector3N(int n, const CVector &init = CVector())
    {
        count = n;
        if (n > 0) {
            data = (CVector *)memalign(16, n * sizeof(CVector));
            for (int i = 0; i < n; i++)
                new (&data[i]) CVector(init);
            last = data + n;
        }
    }
};

class CDiagonalHalfProjectionMatrix3N {
public:
    SDegree *data, *last;
    int count;
    SDegree &operator[](unsigned int i) { return data[i]; }
    CDiagonalHalfProjectionMatrix3N(int n, const SDegree &init = FullFreedom(CVector(0.0f, 0.0f, 0.0f)))
    {
        count = n;
        if (n > 0) {
            data = (SDegree *)memalign(16, n * sizeof(SDegree));
            for (int i = 0; i < n; i++)
                new (&data[i]) SDegree(init);
            last = data + n;
        }
    }
};

namespace CU {
template <class T, int N> class CPtrArray {
public:
    T *items[N];
    int count;
    T **first, **after;
    CPtrArray() { memset(items, 0, sizeof(items)); count = 0; }
    T **begin() { return first = items; }
    T **end() { return after = items + count; }
    void Append(T *p) { items[count++] = p; }
};
}

struct ClothNeighbors {
    int left, right, previousRow, nextRow;
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC: the record's pointer words stay 4 bytes on x86-64 (offsets from the record: slot_D298, 141_ClothObj.h) */
struct CClothData {
    char pad0[16];
    unsigned int count;         /* 0x10 */
    char pad14[0x24 - 0x14];
    float spacingX, spacingY;  /* 0x24 */
    DW2_REL32_IN(unsigned char, 0x2c) flags;   /* 0x2c */
    DW2_REL32_IN(ClothNeighbors, 0x30) links;  /* 0x30 */
    unsigned int Count() const { return count; }
};
#else
struct CClothData {
    char pad0[16];
    unsigned int count;         /* 0x10 */
    char pad14[0x24 - 0x14];
    float spacingX, spacingY;  /* 0x24 */
    unsigned char *flags;       /* 0x2c */
    ClothNeighbors *links;      /* 0x30 */
    unsigned int Count() const { return count; }
};
#endif
class CBaseModelObj;
struct SEulerClothDefs {
    float gravity, drag, damping, stretch, compress, bending, shearing, scale;
    int calcPerFrame;           /* 0x20 */
    int iterations;             /* 0x24 */
    bool flat;                  /* 0x28 */
    enum ECollision { NO_COLLISION, COLLISION } collision;  /* 0x2c: 0/1 in s_clothDefs */
};

typedef float CollisionMatrix[4][4];
struct SCollisionObjData;

class CCollisionObject {
    CollisionMatrix m_local[2];
    CollisionMatrix m_localInverse[2];
    CollisionMatrix m_world[2];
    CollisionMatrix m_inverse[2];
    CollisionMatrix m_target;
    int m_frames, m_current;
    const SCollisionObjData *m_data;    /* 0x248 */

public:
    virtual ~CCollisionObject();
    virtual float GetScale(unsigned int axis) const;
    virtual void CheckConsistencyInInitialState(CVector &position) = 0;
    virtual bool CollideWithParticle(CVector &position, CVector &velocity, CVector &normal, float damping) = 0;
    virtual void CorrectScale(float scale) = 0;
};

class CEulerInteraction {
public:
    virtual ~CEulerInteraction();
};

class CEulerClothObj;
class CEulerGlobalInteraction : public CEulerInteraction {
public:
    float drag, damping;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    float dw2_pad0c;            /* PC: the word at 0x0c named, so the 64-bit layout keeps it before the 16-aligned wind */
#endif
    CVector wind, gravity;
    CEulerGlobalInteraction(const CVector &g, float d, float k, CVector w)
        : drag(d - k), damping(k), wind(w), gravity(g)
    {
    }
    virtual ~CEulerGlobalInteraction();
    virtual void Calculate(CEulerClothObj &);
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the members 141_ClothObj.h names between 0x64 and 0x80b8 (the parent, the two primitive arrays, the three
   vector arrays), so the pointers have their 64-bit size; the object 16-aligned as every view of it is (CBaseObj) */
struct dw2_ClothPrims { void *items[4096]; int count; void **first, **after; };
struct dw2_ClothVectors { void *data, *last; int count; };
class CClothRoot { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char pad0[92];
    virtual ~CClothRoot();      /* vptr 0x5c */
};
class CClothObj : public CClothRoot {
public:
    CClothData *data;           /* 0x60 */
    const CBaseModelObj *dw2_parent;                    /* 0x64 */
    dw2_ClothPrims dw2_prims[2];                        /* 0x68, 0x4074 */
    dw2_ClothVectors dw2_vectors[3];                    /* 0x8080 */
    char pad80a4[0x80b8 - 0x80a4];
    CU::CPtrArray<CCollisionObject, 4096> collisions;  /* 0x80b8 */
    char pad[0xc0d0 - 0xc0c4];
    CClothObj(const CClothData &, const CBaseModelObj *, float);
};
#else
class CClothRoot {
public:
    char pad0[92];
    virtual ~CClothRoot();      /* vptr 0x5c */
};
class CClothObj : public CClothRoot {
public:
    CClothData *data;           /* 0x60 */
    char pad64[0x80b8 - 100];
    CU::CPtrArray<CCollisionObject, 4096> collisions;  /* 0x80b8 */
    char pad[0xc0d0 - 0x80b8 - sizeof(CU::CPtrArray<CCollisionObject, 4096>)];
    CClothObj(const CClothData &, const CBaseModelObj *, float);
};
#endif

class CEulerClothObj : public CClothObj {
public:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char dw2_ac0d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
#endif
    CVector3N force;                                    /* 0xc0d0 */
    CDiagonalHalfProjectionMatrix3N degree;             /* 0xc0dc */
    CU::CPtrArray<CEulerInteraction, 4096> interactions;  /* 0xc0e8 */
    int calcPerFrame;                                   /* 0x100f4 */
    float scale;                                        /* 0x100f8 */
    CEulerClothObj(const CClothData &, const CBaseModelObj *, const SEulerClothDefs &);
    virtual ~CEulerClothObj();
    void CreateVertexConnection(int, int, float);
    void CreateFixedNormalInteraction(int, int, int, int, int, float);
    void CreateBendingStress(int, int, int, float, bool);
    void CreateShearingStress(int, int, int, int, int, float);
};

CEulerClothObj::CEulerClothObj(const CClothData &cloth, const CBaseModelObj *parent, const SEulerClothDefs &defs)
    : CClothObj(cloth, parent, 1.0f / defs.iterations), force(cloth.Count()), degree(cloth.Count())
{
    int collision = defs.collision;
    calcPerFrame = defs.calcPerFrame;
    if (collision) {
        float spacingX = data->spacingX;
        float spacingY = data->spacingY;
        float collisionScale = (spacingX * spacingX + spacingY * spacingY) * 0.5f;
        for (CCollisionObject **p = collisions.begin(); p != collisions.end(); p++)
            (*p)->CorrectScale(collisionScale);
    }
    ZeroClear__9CVector3N(&force);
    interactions.Append(new CEulerGlobalInteraction(
        CVector(0.0f, defs.gravity * 980.0f, 0.0f, 0.0f), defs.drag, defs.damping,
        CVector(0.0f, 0.0f, 0.0f, 0.0f)));
    for (unsigned int i = 0; i < data->Count(); i++) {
        if (data->flags[i] & 1)
            degree[i].freedom = 0;
        if (defs.stretch != 0.0f) {
            CreateVertexConnection(i, data->links[i].left, defs.stretch);
            CreateVertexConnection(i, data->links[i].right, defs.stretch);
        }
        if (defs.compress != 0.0f) {
            CreateVertexConnection(i, data->links[i].previousRow, defs.compress);
            CreateVertexConnection(i, data->links[i].nextRow, defs.compress);
        }
        if (((data->flags[i] >> 1) & 1) && defs.bending != 0.0f) {
            CreateFixedNormalInteraction(i, data->links[i].left, data->links[i].right, data->links[i].previousRow,
                                         data->links[i].nextRow, defs.bending);
            CreateFixedNormalInteraction(i, data->links[i].previousRow, data->links[i].nextRow, data->links[i].right,
                                         data->links[i].left, defs.bending);
        } else if (defs.bending != 0.0f) {
            CreateBendingStress(i, data->links[i].left, data->links[i].right, defs.bending, defs.flat);
            CreateBendingStress(i, data->links[i].previousRow, data->links[i].nextRow, defs.bending, defs.flat);
        }
        if (defs.shearing != 0.0f)
            CreateShearingStress(i, data->links[i].left, data->links[i].right, data->links[i].previousRow, data->links[i].nextRow,
                                 defs.shearing);
    }
    scale = defs.scale;
}
