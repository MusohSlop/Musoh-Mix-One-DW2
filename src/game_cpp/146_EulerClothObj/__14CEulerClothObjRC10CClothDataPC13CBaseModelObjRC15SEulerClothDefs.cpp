/* CEulerClothObj::CEulerClothObj(const CClothData &, const CBaseModelObj *, const SEulerClothDefs &) (0x2e9730).
 * Written from the asm (wave6/big2c); layouts from the exact destructor (slot_F120) and Create*Interaction units. */
extern "C" {
void *memalign(unsigned, unsigned);
void *memset(void *, int, unsigned);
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

static inline SDegree FullFreedom()
{
    CVector direction(0.0f, 0.0f, 0.0f);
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
    CDiagonalHalfProjectionMatrix3N(int n, const SDegree &init = FullFreedom())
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

struct CClothData {
    char pad0[16];
    unsigned int count;         /* 0x10 */
    char pad14[0x24 - 0x14];
    float width, height;        /* 0x24 */
    unsigned char *flags;       /* 0x2c */
    int (*links)[4];            /* 0x30 */
    unsigned int Count() const { return count; }
};
class CBaseModelObj;
struct SEulerClothDefs {
    float gravity, drag, damping, stretch, compress, bending, shearing, scale;
    int calcPerFrame;           /* 0x20 */
    int iterations;             /* 0x24 */
    bool flat;                  /* 0x28 */
    int collision;              /* 0x2c */
};

class CCollisionObject {
public:
    char pad0[0x24c];
    virtual ~CCollisionObject();
    virtual void Tick();
    virtual void Unknown16();
    virtual void Unknown24();
    virtual void SetRadius(float);
};

class CEulerInteraction {
public:
    virtual ~CEulerInteraction();
};

class CEulerClothObj;
class CEulerGlobalInteraction : public CEulerInteraction {
public:
    float drag, damping;
    CVector wind, gravity;
    CEulerGlobalInteraction(float d, float k, const CVector &g, const CVector &w)
        : drag(d), damping(k), wind(w), gravity(g)
    {
    }
    virtual ~CEulerGlobalInteraction();
    virtual void Calculate(CEulerClothObj &);
};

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

class CEulerClothObj : public CClothObj {
public:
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
        float radius = (data->width * data->width + data->height * data->height) * 0.5f;
        for (CCollisionObject **p = collisions.begin(); p != collisions.end(); p++)
            (*p)->SetRadius(radius);
    }
    ZeroClear__9CVector3N(&force);
    interactions.Append(new CEulerGlobalInteraction(
        defs.drag - defs.damping, defs.damping, CVector(0.0f, defs.gravity * 980.0f, 0.0f, 0.0f),
        CVector(0.0f, 0.0f, 0.0f, 0.0f)));
    for (unsigned int i = 0; i < data->Count(); i++) {
        if (data->flags[i] & 1)
            degree[i].freedom = 0;
        if (defs.stretch != 0.0f) {
            CreateVertexConnection(i, data->links[i][0], defs.stretch);
            CreateVertexConnection(i, data->links[i][1], defs.stretch);
        }
        if (defs.compress != 0.0f) {
            CreateVertexConnection(i, data->links[i][2], defs.compress);
            CreateVertexConnection(i, data->links[i][3], defs.compress);
        }
        if (((data->flags[i] >> 1) & 1) && defs.bending != 0.0f) {
            CreateFixedNormalInteraction(i, data->links[i][0], data->links[i][1], data->links[i][2],
                                         data->links[i][3], defs.bending);
            CreateFixedNormalInteraction(i, data->links[i][2], data->links[i][3], data->links[i][1],
                                         data->links[i][0], defs.bending);
        } else if (defs.bending != 0.0f) {
            CreateBendingStress(i, data->links[i][0], data->links[i][1], defs.bending, defs.flat);
            CreateBendingStress(i, data->links[i][2], data->links[i][3], defs.bending, defs.flat);
        }
        if (defs.shearing != 0.0f)
            CreateShearingStress(i, data->links[i][0], data->links[i][1], data->links[i][2], data->links[i][3],
                                 defs.shearing);
    }
    scale = defs.scale;
}
