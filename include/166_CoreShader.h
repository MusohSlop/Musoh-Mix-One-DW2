/* 166_CoreShader.cpp: CS namespace (software clipper/shader for triangle strips). */
#ifndef INCLUDE_166_CORESHADER_H
#define INCLUDE_166_CORESHADER_H

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "dw2_fileptr.h"
typedef unsigned char u8;
#else
typedef unsigned char u8;
#endif
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern "C" {
void sceVu0CopyMatrix(void *, const void *);
void sceVu0InversMatrix(void *, const void *);
void sceVu0MulMatrix(void *, const void *, const void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
void *memcpy(void *, const void *, unsigned int);
#endif
void sceVu0ScaleVector(float *v0, float *v1, float t);
void sceVu0ApplyMatrix(float *v0, float m0[4][4], float *v1);
void sceVu0FTOI0Vector(int *v0, float *v1);
void sceVu0FTOI4Vector(int *v0, float *v1);
float sceVu0InnerProduct(float *v0, float *v1);
void sceVu0ScaleVectorXYZ(float *v0, float *v1, float t);
void sceVu0CopyVector(float *v0, float *v1);
void sceVu0SubVector(float *, const float *, const float *);
float acosf(float), asinf(float), sinf(float), powf(float, float);
}

class CMatrix {
public:
    typedef float Rows[4][4];
    Rows data __attribute__((aligned(16)));
    void Unit();
    operator Rows&();
    CMatrix() { Unit(); }
    CMatrix &operator=(const CMatrix &other) {
        sceVu0CopyMatrix(data, const_cast<CMatrix &>(other));
        return *this;
    }
};

class CVector {
public:
    typedef float Components[4];
    float x, y, z, w;
    operator Components&();
    void Unit();
    void Normalize();
    void Set(float vx, float vy, float vz, float vw) {
        x = vx; y = vy; z = vz; w = vw;
    }
    CVector &operator+=(const CVector &v);
    void operator*=(const CMatrix &m);
    CVector &operator*=(float scale);
};

class CModelData {
public:
    struct SPrimData {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a prim record keeps its 16 bytes as the file has them (the model block holds prim_count of them
   in a row, and CModelData::Create relocates them in place); its packet word keeps the packet's offset from the
   word itself (include/dw2_fileptr.h, DW2_REL32_IN) and reads and converts like the pointer */
        DW2_REL32_IN(u32, 0) data;         /* 0x00 */
#else
        u32 *data;              /* 0x00 */
#endif
        u32 size;               /* 0x04 */
        u16 flags, node, material, texture; /* 0x08..0x0e */
    };
};

/* Fields used by the shader (offsets from the binary). */
class CCamera {
public:
    CVector position;          /* 0x00 */
    char pad10[0x10];
    CMatrix view;              /* 0x20 */
    char pad60[0x40];
    CMatrix screen;            /* 0xa0 */
    char pade0[0x40];
    CMatrix projection;        /* 0x120 */
    float m_matW2S[4][4];       /* 0x160 */
    char pad1[0x1bc - 0x1a0];
    float m_fFogNear;           /* 0x1bc */
    char pad2[0x1cc - 0x1c0];
    float m_fFogScale;          /* 0x1cc */
    u32 *AddChunk(u32 *packet);
};

class CTextureManager {
public:
    u32 *AddChunk(u32 *packet, int texture, int mode);
};
class CLightManager {
public:
    float parallel[3][4];
    float point[3][4];
    CVector color[4];           /* 0x60 */
    CVector *GetColors() { return color; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CFixModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CMatrix world;
};
#else
class CFixModelObj {
public:
    CMatrix world;
};
#endif
struct SDisplayInfo {
    int width, height, x, y;
    float scale, depth;
};
extern SDisplayInfo *g_pDisplayInfo;
void GetClipScreenMatrix(CMatrix &, float, float, float, float, float);

class CSceneManager {
public:
    static CCamera *m_pCamera;
    static CTextureManager *m_pTexManager;
    static CLightManager *m_pLightManager;
};

extern const float g_fEpsilon;
extern const float g_fPI;
void OuterProduct(CVector::Components &, const CVector::Components &, const CVector::Components &);

namespace CS {

/* One clipper vertex: 48 bytes of data copied as a unit, 64-byte stride. */
struct SVertex {
    float color[4];             /* 0x00 */
    float st[4];                /* 0x10 */
    float pos[4];               /* 0x20 */
};
struct SNode {
    SVertex v;
    int done;                   /* 0x30 */
    int pad[3];
};

struct SNodeArray {
    SNode nodes[66];            /* 0x0000 */
    int count;                  /* 0x1080 */
    char tail[12];
    void Reset() { count = 0; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    SNode *Push() { return (SNode *)(count++ * 64 + (__INTPTR_TYPE__)nodes); }
#else
    SNode *Push() { return (SNode *)(count++ * 64 + (int)nodes); }
#endif
};

struct SNodeArraySet {
    SNodeArray arrays[2];       /* 0x0000 */
    SNodeArray *active;         /* 0x2120 */
    SNodeArray *inactive;       /* 0x2124 */
    int unknown;                /* 0x2128 */
    int index;                  /* 0x212c */
    void Reset();
};

struct SPlane {
    int direction;
    int mask;
};
struct SPlanes {
    SPlane planes[6];
    int count;                  /* 0x30 */
    SPlane *Get(int i) { return &planes[i]; }
};
extern SPlanes g_scissorPlane;
extern float g_matL2C[4][4];
extern CMatrix g_matL2W, g_matW2L;
struct SMicroMatrix {
    struct Slot {
        float viewClip[4][4];
        CMatrix clipScreen;
    } slots[2];
    int index;                 /* 0x100 */
    u32 *AddChunk(u32 *packet) {
        memcpy(packet, &slots[index], 128);
        packet += 32;
        index = !index;
        return packet;
    }
};
extern SMicroMatrix g_microMatrix;
extern CVector g_vecLightDir[3];
extern CVector g_vecLightColor[3];
extern CVector g_vecAmbient;

int ClipCheck(SNode *a, SNode *b);
void InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot);
u32 *ScissorTriangle(u32 *packet, u32 prim, SNodeArraySet *set);
int sceVu0ViewVolumeClip(float *out, float m[][4], float *v);
u32 *RenderTriangleScissor(u32 *packet, CModelData::SPrimData *prim);
u32 *AddChunkFixObj(u32 *, CFixModelObj *, CModelData::SPrimData *, int);
u32 *RenderTriangle3(u32 *, CModelData::SPrimData *);

}

#endif
