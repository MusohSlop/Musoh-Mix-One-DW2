/* 166_CoreShader.cpp: CS namespace (software clipper/shader for triangle strips). */
#ifndef INCLUDE_166_CORESHADER_H
#define INCLUDE_166_CORESHADER_H

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

extern "C" {
void sceVu0ScaleVector(float *v0, float *v1, float t);
void sceVu0ApplyMatrix(float *v0, float m0[4][4], float *v1);
void sceVu0FTOI0Vector(int *v0, float *v1);
void sceVu0FTOI4Vector(int *v0, float *v1);
float sceVu0InnerProduct(float *v0, float *v1);
void sceVu0ScaleVectorXYZ(float *v0, float *v1, float t);
void sceVu0CopyVector(float *v0, float *v1);
}

class CVector {
public:
    float x, y, z, w;
    CVector &operator+=(const CVector &v);
};

class CModelData {
public:
    struct SPrimData {
        u32 *data;              /* 0x00 */
        u32 size;               /* 0x04 */
    };
};

/* Fields used by the shader (offsets from the binary). */
class CCamera {
public:
    char pad0[0x160];
    float m_matW2S[4][4];       /* 0x160 */
    char pad1[0x1bc - 0x1a0];
    float m_fFogNear;           /* 0x1bc */
    char pad2[0x1cc - 0x1c0];
    float m_fFogScale;          /* 0x1cc */
};

class CSceneManager {
public:
    static CCamera *m_pCamera;
};

extern const float g_fEpsilon;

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
    SNode *Push() { return (SNode *)(count++ * 64 + (int)nodes); }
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
extern CVector g_vecLightDir[3];
extern CVector g_vecLightColor[3];
extern CVector g_vecAmbient;

int ClipCheck(SNode *a, SNode *b);
void InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot);
u32 *ScissorTriangle(u32 *packet, u32 prim, SNodeArraySet *set);
int sceVu0ViewVolumeClip(float *out, float m[][4], float *v);
u32 *RenderTriangleScissor(u32 *packet, CModelData::SPrimData *prim);

}

#endif
