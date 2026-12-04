#ifndef DW2_ENGINE_MODELOBJ_H
#define DW2_ENGINE_MODELOBJ_H
/* Engine model object classes (ModelObj.h, TU 178): layouts recovered from
   SetMotion__13CBaseModelObjP11CMotionDataii; only the members it uses. */

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void *, int, __SIZE_TYPE__);
#else
extern "C" void *memset(void *, int, unsigned int);
#endif

class CVector {
public:
    float x, y, z, w;
    CVector() {}
    CVector(float vx, float vy, float vz, float vw = 0.0f) : x(vx), y(vy), z(vz), w(vw) {}
};

class CMatrix {
public:
    float m[4][4];
    void Scale(float sx, float sy, float sz)
    {
        memset(this, 0, sizeof(*this));
        m[0][0] = sx;
        m[1][1] = sy;
        m[2][2] = sz;
        m[3][3] = 1.0f;
    }
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
    void Translate(const CVector &v);
};

/* Per-node bind pose (pointed to from CModelNode, 0x40 bytes used). */
struct SNodePose {
    char pad0[0x10];
    CVector scale;              /* 0x10 */
    CVector rot;                /* 0x20 */
    CVector trans;              /* 0x30 */
};

struct CModelNode {             /* 0x90 bytes */
    char pad0[0x80];
    SNodePose *pose;            /* 0x80 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    /* PC (64-bit): CModelData::SSkeletonObj, 0xa0 bytes on x86-64: the node pointer, then the targets, shape and
       envelope pointers */
    void *dw2_tail[3];
#else
    char pad84[0x0c];
#endif
};

struct SModelHeader {
    char pad0[0x10];
    int node_count;             /* 0x10 */
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct CModelData {
    SModelHeader *header;       /* 0x00 */
    char pad4[0]; void *dw2_p4;
    CModelNode *nodes;          /* 0x08 */
};
#else
struct CModelData {
    SModelHeader *header;       /* 0x00 */
    char pad4[4];
    CModelNode *nodes;          /* 0x08 */
};
#endif

struct SNodeMatrix {            /* 0x50 bytes */
    CMatrix matrix;             /* 0x00 */
    float scale[4];             /* 0x40 */
};

class CMotionData;

struct SMotionState {
    CMotionData *motion;        /* 0x00 */
    int start;                  /* 0x04 */
    int flag;                   /* 0x08 */
    int frame;                  /* 0x0c */
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char pad0[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad0_60[128]; void *dw2_pe0; char dw2_pad0_e4[4];
    SMotionState m_motion;      /* 0xe8 */
    char padf8[0]; void *dw2_pf8; char dw2_padf8_fc[12]; void *dw2_p108; void *dw2_p10c;
    SNodeMatrix *m_pNodeMatrix; /* 0x110 */
    CModelData *m_pModel;       /* 0x114 */

    void SetMotion(CMotionData *motion, int start, int flag);
};
#else
class CBaseModelObj {
public:
    char pad0[0xe8];
    SMotionState m_motion;      /* 0xe8 */
    char padf8[0x110 - 0xf8];
    SNodeMatrix *m_pNodeMatrix; /* 0x110 */
    CModelData *m_pModel;       /* 0x114 */

    void SetMotion(CMotionData *motion, int start, int flag);
};
#endif

#endif
