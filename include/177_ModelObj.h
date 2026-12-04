#ifndef DW2_177_MODELOBJ_H
#define DW2_177_MODELOBJ_H
/* ModelObj.cpp (TU 177): CModelData / CBaseModelObj layouts used by this TU's units.
   One definition for every 177 unit (include/178_ModelObj.h belongs to TU 178 and keeps its own).
   Field names are descriptive; offsets from the instructions. */

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "dw2_fileptr.h"
typedef unsigned int UI80 __attribute__((mode(TI)));
#else
typedef unsigned int UI80 __attribute__((mode(TI)));
#endif

struct CMatrix { float m[4][4]; };

extern "C" void Unit__7CMatrix(CMatrix *);

/* Skeleton node record of the model file (0x40+ bytes). */
struct SNodeData {
    int qwc;
    unsigned short parent;              /* 0x04 */
    unsigned short base;                /* 0x06 */
    unsigned short targets, shapes;
    int vertices;
    float scale[3];                     /* 0x10 */
    char pad1c[4];
    float rotate[3];                    /* 0x20 */
    char pad2c[4];
    float translate[3];                 /* 0x30 */
};

struct SShapeData;
struct SEnvelopeData;

/* CModelData::SSkeletonObj, 0x90 bytes. */
struct SSkeletonObj {
    CMatrix matrix;                     /* 0x00 */
    CMatrix inverse;                    /* 0x40 */
    SNodeData *node;                    /* 0x80 */
    void *targets;
    SShapeData *shape;
    SEnvelopeData *envelope;
    SSkeletonObj() {
        Unit__7CMatrix(&matrix); Unit__7CMatrix(&inverse);
        node=0; targets=0; shape=0; envelope=0;
    }
};

struct SShapeData {
    CMatrix *matrices;
    int node;
    SShapeData() { matrices=0; node=0; }
    ~SShapeData() { delete[] matrices; }
};

struct SBlendVertex { float position[4], normal[4]; };
struct SEnvelopeData {
    CMatrix matrix;
    int node;
    SBlendVertex *source, *output;
    SEnvelopeData() { Unit__7CMatrix(&matrix); node=0; output=0; source=0; }
} __attribute__((aligned(16)));

struct STargetData { int node, count; };

/* Model file header. */
struct SModelHeader {
    char pad0[0xc];
    unsigned char fixed;                /* 0x0c: nodes independent of their parents */
    char pad0d[3];
    int node_count;                     /* 0x10 */
    unsigned int node_offset;
    char pad18[0x10];
    int prim_count;                     /* 0x28 */
    unsigned int prim_offset;
    int color_count, color_offset, material_count, material_offset;
    int alpha_color_count, alpha_color_offset, alpha_material_count, alpha_material_offset;
};

/* 0x30 bytes. header and the raw model block share the first word (Create(UI80 *data, int) keeps the
   block there): SetBaseFrame's header load never moves above float stores while self->model does, i.e.
   the header member is read through a union (alias set 0). */
class CModelData {
public:
    struct SPrimData {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a prim record keeps its 16 bytes as the file has them (the model block holds prim_count of them
   in a row, and CModelData::Create relocates them in place); its packet word keeps the packet's offset from the
   word itself (include/dw2_fileptr.h, DW2_REL32_IN) and reads and converts like the pointer */
        DW2_REL32_IN(unsigned int, 0) packet;
#else
        unsigned int *packet;
#endif
        unsigned int qwc;
        union {
            unsigned int key;
            struct { unsigned short flags, node; } fields;
        } state;
        unsigned short material, texture;
    };

    union {
        SModelHeader *header;           /* 0x00 */
        UI80 *data;
    };
    SPrimData *prims;                   /* 0x04 */
    SSkeletonObj *skeleton;             /* 0x08 */
    SShapeData *shapeData;
    SEnvelopeData *envelopeData;
    SBlendVertex *vertexData;
    int envelopeCount;                 /* 0x18 */
    int vertexCount, shapeCount, skinnedCount;
    int useFog;                         /* 0x28 */
    char pad2c[4];

    struct SVertex {
        float position[4], normal[4], uv[2];
        unsigned char color[4];
    };
    void ModifyVertex(bool read, int primitive, int vertex, SVertex &value);
    bool Create(int textureBase);
    bool InitEnvelope();
    void CalcL2GMatrix();
    void SetUseFog(bool b);
    int GetNodeCount() { return header->node_count; }
    int GetPrimCount() const { return header->prim_count; }
    SSkeletonObj *GetSkeleton(int i) { return &skeleton[i]; }
};

typedef CModelData::SPrimData SPrimData;
class CTextureManager {
public:
    unsigned int *AddChunk(unsigned int *, int, int);
};

struct SMatrixSet { CMatrix local, related, world; };   /* 0xc0 bytes per node */

class CMotionData {
public:
    struct SFrameHeader { int unknown; unsigned int count; int reserved[2]; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a motion keeps its header as the file has it: each frame word (count of them from 0x20) keeps the
   frame's offset from the word itself (include/dw2_fileptr.h, DW2_REL32_IN; CMotionData::Create and Read store
   them so) and reads and converts like the pointer; 0 stays a null pointer */
    struct SHeader { char pad0[32]; DW2_REL32_IN(SFrameHeader, 0) frames[1]; } *header;
#else
    struct SHeader { char pad0[32]; SFrameHeader *frames[1]; } *header;
#endif
};

struct SBaseMatrix { CMatrix matrix; float scale[4]; };

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CMatrix root;
    float position[4];
    float scale;
    short texture;
    unsigned char visible, active, flags;
    char padding[3];
    virtual ~CBaseObj();
    virtual void Update();
    virtual void Render3();
    virtual void Render4();
    virtual void Virtual5();
    virtual void Virtual6();
};
#else
class CBaseObj {
public:
    CMatrix root;
    float position[4];
    float scale;
    short texture;
    unsigned char visible, active, flags;
    char padding[3];
    virtual ~CBaseObj();
    virtual void Update();
    virtual void Render3();
    virtual void Render4();
    virtual void Virtual5();
    virtual void Virtual6();
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    struct SMotionInfo {
        CMotionData *data;
        int first, last, current;
    };
    CMatrix currentWorld[2];           /* 0x060 */
    CBaseModelObj *parent;             /* 0x0e0 */
    int parentIndex;                   /* 0x0e4 */
    SMotionInfo motion, previousMotion;/* 0x0e8,0x0f8 */
    SMatrixSet *matrices[2];            /* 0x108 */
    SBaseMatrix *base;                  /* 0x110 */
    CModelData *model;                  /* 0x114 */
    int current;                        /* 0x118 */
    int activeFlag;                     /* 0x11c */
    int fog;                            /* 0x120 */
    virtual void Update();
    virtual void Virtual7();
    virtual void SetBaseFrame();
    virtual void SetCurrentFrame(CMotionData::SFrameHeader *);
    virtual void SetCurrentFrameNoCalc(CMotionData::SFrameHeader *);
    void SetPrevMatrix();
    unsigned int *AddChunk(unsigned int *, CModelData::SPrimData *, int, CTextureManager *);
    CModelData *GetModel() { return model; }
    SMatrixSet *GetMatrix(int index) { return &matrices[current][index]; }
};
#else
class CBaseModelObj : public CBaseObj {
public:
    struct SMotionInfo {
        CMotionData *data;
        int first, last, current;
    };
    CMatrix currentWorld[2];           /* 0x060 */
    CBaseModelObj *parent;             /* 0x0e0 */
    int parentIndex;                   /* 0x0e4 */
    SMotionInfo motion, previousMotion;/* 0x0e8,0x0f8 */
    SMatrixSet *matrices[2];            /* 0x108 */
    SBaseMatrix *base;                  /* 0x110 */
    CModelData *model;                  /* 0x114 */
    int current;                        /* 0x118 */
    int activeFlag;                     /* 0x11c */
    int fog;                            /* 0x120 */
    virtual void Update();
    virtual void Virtual7();
    virtual void SetBaseFrame();
    virtual void SetCurrentFrame(CMotionData::SFrameHeader *);
    virtual void SetCurrentFrameNoCalc(CMotionData::SFrameHeader *);
    void SetPrevMatrix();
    unsigned int *AddChunk(unsigned int *, CModelData::SPrimData *, int, CTextureManager *);
    CModelData *GetModel() { return model; }
    SMatrixSet *GetMatrix(int index) { return &matrices[current][index]; }
};
#endif

extern "C" void *memalign(unsigned, unsigned);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void *, int, __SIZE_TYPE__);
#else
extern "C" void *memset(void *, int, unsigned);
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CLightModelObj : public CBaseModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    virtual ~CLightModelObj();
    class CEnvelopePrim {
    public:
        SPrimData *prim;
        unsigned int *vertices;
        int count;
        unsigned int qwc;
        unsigned int *packets[2];
        CEnvelopePrim() { memset(this, 0, sizeof(*this)); }
        ~CEnvelopePrim();
        bool Create(SPrimData *source) {
            prim = source;
            count = source->packet[1] & 0x7fff;
            unsigned int words = count * 6;
            int padding = 4 - ((words + 2) & 3);
            if (padding == 4) padding = 0;
            qwc = (unsigned)(words + (padding + 2)) >> 2;
            vertices = source->packet + source->qwc * 4;
            unsigned int unpack = 0x68000000;
            for (int buffer = 0; buffer < 2; buffer++) {
                packets[buffer] = (unsigned int *)memalign(16, qwc * 16);
                if (!packets[buffer]) return false;
                unsigned int *p = packets[buffer];
                *p = (count * 2 + 1) | unpack | ((count << 17) | 0x8000);
                p += count * 6 + 1;
                *p++ = 0x17000000;
                for (int i=0; i<padding; i++) *p++ = 0;
            }
            return true;
        }
    };
    char pad124[0xc];
    CEnvelopePrim *envPrimTable;
    CEnvelopePrim *envelope;
    bool InitEnvelope();
    unsigned int *AddChunkShadowPacket(unsigned int *, float (*)[4]);
    unsigned int *AddChunk(unsigned int *, CModelData::SPrimData *, int, CTextureManager *);
};
#else
class CLightModelObj : public CBaseModelObj {
public:
    virtual ~CLightModelObj();
    class CEnvelopePrim {
    public:
        SPrimData *prim;
        unsigned int *vertices;
        int count;
        unsigned int qwc;
        unsigned int *packets[2];
        CEnvelopePrim() { memset(this, 0, sizeof(*this)); }
        ~CEnvelopePrim();
        bool Create(SPrimData *source) {
            prim = source;
            count = source->packet[1] & 0x7fff;
            unsigned int words = count * 6;
            int padding = 4 - ((words + 2) & 3);
            if (padding == 4) padding = 0;
            qwc = (unsigned)(words + (padding + 2)) >> 2;
            vertices = source->packet + source->qwc * 4;
            unsigned int unpack = 0x68000000;
            for (int buffer = 0; buffer < 2; buffer++) {
                packets[buffer] = (unsigned int *)memalign(16, qwc * 16);
                if (!packets[buffer]) return false;
                unsigned int *p = packets[buffer];
                *p = (count * 2 + 1) | unpack | ((count << 17) | 0x8000);
                p += count * 6 + 1;
                *p++ = 0x17000000;
                for (int i=0; i<padding; i++) *p++ = 0;
            }
            return true;
        }
    };
    char pad124[0xc];
    CEnvelopePrim *envPrimTable;
    CEnvelopePrim *envelope;
    bool InitEnvelope();
    unsigned int *AddChunkShadowPacket(unsigned int *, float (*)[4]);
    unsigned int *AddChunk(unsigned int *, CModelData::SPrimData *, int, CTextureManager *);
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CModelObj : public CLightModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    virtual ~CModelObj();
    unsigned int *AddChunk(unsigned int *, CModelData::SPrimData *, int, CTextureManager *);
};
#else
class CModelObj : public CLightModelObj {
public:
    virtual ~CModelObj();
    unsigned int *AddChunk(unsigned int *, CModelData::SPrimData *, int, CTextureManager *);
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
/* PC, the scenes drawn natively: a batch's state as scene jobs, in place of its uploads to the double buffer: the
   vertex mode (TOP + 273: 1 skinned), the node's matrices at TOP + 274 (n quadwords) and, skinned, the world
   matrix at TOP + 282, all read when the stream gets there, as the DMA read them */
static inline unsigned int *PcBatchState(unsigned int *p, int skinned, const void *node, unsigned int n, const void *world)
{
    p = dw2_scene_mode(p, skinned);
    p = dw2_scene_matrix(p, 274, node, n, 0);
    if (world)
        p = dw2_scene_matrix(p, 282, world, 4, 0);
    return p;
}
#endif

#endif
