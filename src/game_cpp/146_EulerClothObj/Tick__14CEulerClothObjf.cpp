/* CEulerClothObj::Tick(float) (0x2ea488). Written from the asm (wave6/big2d); layouts from the ctor draft.
 * The two VU0 blocks of the constraint switch (freedom 1: v = d * (d . v); freedom 2: half projection
 * v -= d * (d . v) when the MAC flags of d . v are set) use the no-memory-clobber forms
 * EE_VU0_PROJECT_XYZ_NM / EE_VU0_HALF_PROJECT_FLAG_NM / EE_SQC2_VF_NM (ee_macros.h, wave 6 big2e/big2f):
 * the original keeps the Apply count and the force base in registers across them.
 * wave6/big2f: move/hit are declared after the parent block (default ctor -> Unit() with the address
 * substituted, so Unit gets addiu a0,sp,16 directly); their w stores go through pointers, which makes
 * &move/&hit anticipated there so gcse's PRE inserts the 104/108(sp) pseudos before `if (parent)` as in
 * the original. Apply indexes the force vector through operator[] inside its loop, so loop.c hoists
 * &force for MulAdd/ZeroClear and not for Apply (velocity/force spill slots 88/92 as in the original). */
#include "ee_macros.h"

extern "C" {
void *__opRA3_f__7CVector(void *);
void sceVu0CopyVector(void *, void *);
void sceVu0ScaleVectorXYZ(void *, void *, float);
void sceVu0DivVectorXYZ(void *, void *, float);
void ZeroClear__9CVector3N(void *);
}

class CVector {
public:
    float x, y, z, w;
    void Unit();
    CVector() { Unit(); }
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
    CVector &operator[](int i) { return data[i]; }
    void MulAdd(float, const CVector3N &);
    void ZeroClear();
};

class CDiagonalHalfProjectionMatrix3N {
public:
    SDegree *data, *last;
    int count;
    void SetFreedom(int i, int freedom) { SDegree &d = data[i]; d.freedom = freedom; }
    void Set(int i, const CVector &direction, int freedom)
    {
        SDegree &d = data[i];
        d.direction = CVector(direction);
        d.freedom = freedom;
    }
    void Apply(CVector3N &v)
    {
        SDegree *d = data;
        for (unsigned int k = 0; k < (unsigned int)count; k++, d++) {
            CVector *f = &v[k];
            switch (d->freedom) {
            case 0:
                f->x = f->y = f->z = 0.0f;
                break;
            case 2: {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                /* PC: the projection (VF5) and the vector as loaded (VF2) handed over in locals
                   (port/include/ee_macros_native.h) */
                dw2n_q projected, kept;
                if (dw2n_half_project_flag(&projected, &kept, &d->direction, f))
                    dw2n_store(f, &projected);
                else
                    dw2n_store(f, &kept);
#else
                int flag;
                CVector *out = f;
                EE_VU0_HALF_PROJECT_FLAG_NM(flag, &d->direction, f);
                if (flag)
                    EE_SQC2_VF_NM(5, out, 0);
                else
                    EE_SQC2_VF_NM(2, out, 0);
#endif
                break;
            }
            case 1:
                EE_VU0_PROJECT_XYZ_NM(&d->direction, f);
                break;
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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC: the record's pointer words stay 4 bytes on x86-64 (offsets from the record: slot_D298, 141_ClothObj.h) */
struct CClothData {
    char pad0[16];
    int count;                  /* 0x10 */
    char pad14[0x2c - 0x14];
    DW2_REL32_IN(unsigned char, 0x2c) flags; /* 0x2c */
};
#else
struct CClothData {
    char pad0[16];
    int count;                  /* 0x10 */
    char pad14[0x2c - 0x14];
    unsigned char *flags;       /* 0x2c */
};
#endif
class CBaseModelObj;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CCollisionObject {
public:
    char pad0[584]; void *dw2_p248;
    virtual ~CCollisionObject();
    virtual void Unknown16();
    virtual void Unknown24();
    virtual int Collide(CVector &, CVector &, CVector &, float);
    virtual void SetRadius(float);
    void Tick();
    void vu0LoadMatrix();
    void SetNextFrame(const CBaseModelObj &, int);
};
#else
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
#endif

class CEulerClothObj;
class CEulerInteraction {
public:
    virtual ~CEulerInteraction();
    virtual void Calculate(CEulerClothObj &);
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the two primitive arrays of 141_ClothObj.h typed, so the pointers have their 64-bit size; the object
   16-aligned as every view of it is (CBaseObj) */
struct dw2_ClothPrims { void *items[4096]; int count; void **first, **after; };
class CClothRoot { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char pad0[92];
    virtual ~CClothRoot();      /* vptr 0x5c */
};
class CClothObj : public CClothRoot {
public:
    CClothData *data;           /* 0x60 */
    CBaseModelObj *parent;      /* 0x64 */
    dw2_ClothPrims dw2_prims[2];                        /* 0x68, 0x4074 */
    CVector3N position;         /* 0x8080 */
    CVector3N normal;           /* 0x808c */
    CVector3N velocity;         /* 0x8098 */
    char pad80a4[0x80b4 - 0x80a4];
    int collision;              /* 0x80b4 */
    CU::CPtrArray<CCollisionObject, 4096> collisions;  /* 0x80b8 */
    char pad[0xc0d0 - 0xc0c4];
    void CalcNormalVector();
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
    void Tick(float);
};

void CEulerClothObj::Tick(float time)
{
    int count = data->count;
    int i;
    float step = time / calcPerFrame;
    CVector zero(0.0f, 0.0f, 0.0f, 0.0f);

    if (parent) {
        for (CCollisionObject **p = collisions.begin(); p != collisions.end(); p++)
            (*p)->SetNextFrame(*parent, calcPerFrame);
    }
    CVector move, hit;
    CVector *pm = &move, *ph = &hit;
    pm->w = ph->w = 0.0f;
    for (int n = 0; n < calcPerFrame; n++) {
        if (collision) {
            for (i = 0; i < count; i++) {
                if (data->flags[i] & 1)
                    continue;
                degree.SetFreedom(i, 3);
            }
            for (CCollisionObject **p = collisions.begin(); p != collisions.end(); p++) {
                (*p)->Tick();
                (*p)->vu0LoadMatrix();
                for (i = 0; i < count; i++) {
                    if (data->flags[i] & 1)
                        continue;
                    sceVu0ScaleVectorXYZ(&move, &velocity[i], step);
                    if ((*p)->Collide(position[i], move, hit, scale)) {
                        sceVu0DivVectorXYZ(&velocity[i], &move, step);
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
            for (i = 0; i < count; i++) {
                if (data->flags[i] & 1)
                    force[i] = zero;
            }
        }
        position.MulAdd(step, velocity);
        velocity.MulAdd(step, force);
        force.ZeroClear();
        CalcNormalVector();
    }
    for (i = 0; i < count; i++) {
        if (data->flags[i] & 1)
            velocity[i] = zero;
    }
}
