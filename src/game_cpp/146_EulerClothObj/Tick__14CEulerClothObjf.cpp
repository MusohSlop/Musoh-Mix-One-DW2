/* CEulerClothObj::Tick(float) (0x2ea488). Written from the asm (wave6/big2d); layouts from the ctor draft.
 * The two VU0 blocks of the constraint switch (freedom 1: v = d * (d . v); freedom 2: half projection
 * v -= d * (d . v) when the MAC flags of d . v are set) have no macro in ee_macros.h yet: they are written
 * in C here and are requested (see the sidecar). */
extern "C" {
void Unit__7CVector(void *);
void *__opRA3_f__7CVector(void *);
void sceVu0CopyVector(void *, void *);
void sceVu0ScaleVectorXYZ(void *, void *, float);
void sceVu0DivVectorXYZ(void *, void *, float);
void ZeroClear__9CVector3N(void *);
}

class CVector {
public:
    float x, y, z, w;
    CVector() { Unit__7CVector(this); }
    CVector(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    CVector(const CVector &s) { sceVu0CopyVector(this, __opRA3_f__7CVector((void *)&s)); }
} __attribute__((aligned(16)));

struct SDegree {
    CVector direction;
    int freedom;
};

class CVector3N {
public:
    CVector *data, *last;
    int count;
    void MulAdd(float, const CVector3N &);
    void ZeroClear();
};

class CDiagonalHalfProjectionMatrix3N {
public:
    SDegree *data, *last;
    int count;
    void Set(int i, CVector direction, int freedom)
    {
        data[i].direction = direction;
        data[i].freedom = freedom;
    }
    void Apply(CVector3N &v)
    {
        SDegree *d = data;
        CVector *f = v.data;
        for (unsigned int k = 0; k < (unsigned int)count; k++, d++, f++) {
            switch (d->freedom) {
            case 0:
                f->x = 0.0f;
                f->y = 0.0f;
                f->z = 0.0f;
                break;
            case 1: {
                float dot = d->direction.x * f->x + d->direction.y * f->y + d->direction.z * f->z;
                f->x = d->direction.x * dot;
                f->y = d->direction.y * dot;
                f->z = d->direction.z * dot;
                break;
            }
            case 2: {
                float dot = d->direction.x * f->x + d->direction.y * f->y + d->direction.z * f->z;
                if (dot <= 0.0f) {
                    f->x -= d->direction.x * dot;
                    f->y -= d->direction.y * dot;
                    f->z -= d->direction.z * dot;
                }
                break;
            }
            }
        }
    }
};

namespace CU {
template <class T, int N> class CPtrArray {
public:
    T *items[N];
    int count;
    T **first, **after;
    T **begin() { return first = items; }
    T **end() { return after = items + count; }
};
}

struct CClothData {
    char pad0[16];
    int count;                  /* 0x10 */
    char pad14[0x2c - 0x14];
    unsigned char *flags;       /* 0x2c */
};
class CBaseModelObj;

class CCollisionObject {
public:
    char pad0[0x24c];
    virtual ~CCollisionObject();
    virtual void Unknown16();
    virtual void Unknown24();
    virtual int Collide(CVector &, CVector &, CVector &, float);
    virtual void SetRadius(float);
    void Tick();
    void vu0LoadMatrix();
    void SetNextFrame(const CBaseModelObj &, int);
};

class CEulerClothObj;
class CEulerInteraction {
public:
    virtual ~CEulerInteraction();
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
    CBaseModelObj *parent;      /* 0x64 */
    char pad68[0x8080 - 0x68];
    CVector3N position;         /* 0x8080 */
    CVector3N normal;           /* 0x808c */
    CVector3N velocity;         /* 0x8098 */
    char pad80a4[0x80b4 - 0x80a4];
    int collision;              /* 0x80b4 */
    CU::CPtrArray<CCollisionObject, 4096> collisions;  /* 0x80b8 */
    char pad[0xc0d0 - 0x80b8 - sizeof(CU::CPtrArray<CCollisionObject, 4096>)];
    void CalcNormalVector();
};

class CEulerClothObj : public CClothObj {
public:
    CVector3N force;                                    /* 0xc0d0 */
    CDiagonalHalfProjectionMatrix3N degree;             /* 0xc0dc */
    CU::CPtrArray<CEulerInteraction, 4096> interactions;  /* 0xc0e8 */
    int calcPerFrame;                                   /* 0x100f4 */
    float scale;                                        /* 0x100f8 */
    void Tick(float);
};

void CEulerClothObj::Tick(float time)
{
    int count = data->count;
    float step = time / calcPerFrame;
    CVector zero(0.0f, 0.0f, 0.0f, 0.0f);

    if (parent) {
        for (CCollisionObject **p = collisions.begin(); p != collisions.end(); p++)
            (*p)->SetNextFrame(*parent, calcPerFrame);
    }
    CVector move, hit;
    move.w = hit.w = 0.0f;
    for (int n = 0; n < calcPerFrame; n++) {
        if (collision) {
            int i;
            for (i = 0; i < count; i++) {
                if (data->flags[i] & 1)
                    continue;
                degree.data[i].freedom = 3;
            }
            for (CCollisionObject **p = collisions.begin(); p != collisions.end(); p++) {
                (*p)->Tick();
                (*p)->vu0LoadMatrix();
                for (i = 0; i < count; i++) {
                    if (data->flags[i] & 1)
                        continue;
                    sceVu0ScaleVectorXYZ(&move, &velocity.data[i], step);
                    if ((*p)->Collide(position.data[i], move, hit, scale)) {
                        sceVu0DivVectorXYZ(&velocity.data[i], &move, step);
                        degree.Set(i, hit, 2);
                    }
                }
            }
        }
        for (CEulerInteraction **q = interactions.begin(); q != interactions.end(); q++)
            (*q)->Calculate(*this);
        if (collision) {
            degree.Apply(force);
        } else {
            for (int i = 0; i < count; i++) {
                if (data->flags[i] & 1)
                    force.data[i] = zero;
            }
        }
        position.MulAdd(step, velocity);
        velocity.MulAdd(step, force);
        force.ZeroClear();
        CalcNormalVector();
    }
    for (int i = 0; i < count; i++) {
        if (data->flags[i] & 1)
            velocity.data[i] = zero;
    }
}
