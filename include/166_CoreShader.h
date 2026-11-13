/* 166_CoreShader.cpp: CS namespace (software clipper/shader for triangle strips). */
#ifndef INCLUDE_166_CORESHADER_H
#define INCLUDE_166_CORESHADER_H

typedef unsigned int u32;
typedef unsigned long long u64;

extern "C" {
void sceVu0ScaleVector(float *v0, float *v1, float t);
void sceVu0ApplyMatrix(float *v0, float m0[4][4], float *v1);
void sceVu0FTOI0Vector(int *v0, float *v1);
void sceVu0FTOI4Vector(int *v0, float *v1);
}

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
    float pad[4];
};

struct SNodeArray {
    SNode nodes[66];            /* 0x0000 */
    int count;                  /* 0x1080 */
    char tail[12];
    void Reset() { count = 0; }
    SNode *Push() { return &nodes[count++]; }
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
};
extern SPlanes g_scissorPlane;

int ClipCheck(SNode *a, SNode *b);
void InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot);
u32 *ScissorTriangle(u32 *packet, u32 prim, SNodeArraySet *set);

}

#endif
