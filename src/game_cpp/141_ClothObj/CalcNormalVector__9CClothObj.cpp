/* CClothObj::CalcNormalVector(): per-particle normals from the quad of neighbour particles
   (VU0 software pipeline, 3 iterations of latency; normals land through a 4-entry ring). */
#include "ee_macros.h"

class CVector {
public:
    float x, y, z, w;
    void Unit();
};

struct SClothFlag {
    unsigned char fixedPosition : 1, fixedNormal : 1, pad : 6;
};

struct SClothQuad {
    int v[4];
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC: the record's pointer words stay 4 bytes on x86-64 (offsets from the record: slot_D298, 141_ClothObj.h) */
class CClothData {
public:
    char m_pad0[0x10];
    unsigned int m_count;       /* 0x10 */
    char m_pad14[0x18];
    DW2_REL32_IN(SClothFlag, 0x2c) m_flags; /* 0x2c */
    DW2_REL32_IN(SClothQuad, 0x30) m_quads; /* 0x30 */
    unsigned int Count() const { return m_count; }
    int FixedNormal(unsigned int i) const { return m_flags[i].fixedNormal; }
    int Quad(unsigned int i, int k) const { return m_quads[i].v[k]; }
};
#else
class CClothData {
public:
    char m_pad0[0x10];
    unsigned int m_count;       /* 0x10 */
    char m_pad14[0x18];
    SClothFlag *m_flags;        /* 0x2c */
    SClothQuad *m_quads;        /* 0x30 */
    unsigned int Count() const { return m_count; }
    int FixedNormal(unsigned int i) const { return m_flags[i].fixedNormal; }
    int Quad(unsigned int i, int k) const { return m_quads[i].v[k]; }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CVector3N {               /* PC: the end pointer at 0x04 and the count at 0x08 (141_ClothObj.h) */
public:
    CVector *m_data, *m_end;
    int m_count;
    CVector &operator[](unsigned int i) { return m_data[i]; }
};
#else
class CVector3N {
public:
    CVector *m_data;
    int m_count, m_pad;
    CVector &operator[](unsigned int i) { return m_data[i]; }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char m_pad0[92]; void *dw2_p5c;
    char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); const CClothData *m_data;   /* 0x60 */
    char m_pad64[0]; void *dw2_p64[4097]; char dw2_m_pad64_4068[4]; void *dw2_p406c[4098]; char dw2_m_pad64_8074[4]; void *dw2_p8078[2];
    CVector3N m_pos;            /* 0x8080 */
    CVector3N m_normal;         /* 0x808c */
    void CalcNormalVector();
};
#else
class CClothObj {
public:
    char m_pad0[0x60];
    const CClothData *m_data;   /* 0x60 */
    char m_pad64[0x8080 - 0x64];
    CVector3N m_pos;            /* 0x8080 */
    CVector3N m_normal;         /* 0x808c */
    void CalcNormalVector();
};
#endif

void CClothObj::CalcNormalVector()
{
    CVector dummy;
    unsigned int i, k;

    dummy.Unit();
    CVector *ring[4] = { &dummy, &dummy, &dummy, &dummy };
    unsigned int n = m_data->Count();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the pipeline's registers in a local (port/include/ee_macros_native.h) */
    dw2n_normal_pipe pipe;
    dw2n_normal_pipe_init(&pipe);
#else
    EE_VU0_NORMAL_PIPE_INIT();
#endif
    k = 0;
    for (i = 0; i < n; i++) {
        CVector *p0, *p1, *p2, *p3;
        int q0, q1, q2, q3;
        if (m_data->FixedNormal(i))
            continue;
        q0 = m_data->Quad(i, 0);
        q1 = m_data->Quad(i, 1);
        q2 = m_data->Quad(i, 2);
        q3 = m_data->Quad(i, 3);
        if (q0 != -1) {
            p0 = &m_pos[q0];
            if (q1 != -1)
                p1 = &m_pos[q1];
            else
                p1 = &m_pos[i];
        } else {
            p0 = &m_pos[i];
            if (q1 == q0)
                continue;
            p1 = &m_pos[q1];
        }
        if (q2 != -1) {
            p2 = &m_pos[q2];
            if (q3 != -1)
                p3 = &m_pos[q3];
            else
                p3 = &m_pos[i];
        } else {
            p2 = &m_pos[i];
            if (q3 == q2)
                continue;
            p3 = &m_pos[q3];
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        dw2n_normal_pipe_step(&pipe, ring[k & 3], p0, p1, p2, p3);
#else
        EE_VU0_NORMAL_PIPE_STEP(ring[k & 3], p0, p1, p2, p3);
#endif
        ring[(k + 3) & 3] = &m_normal[i];
        k++;
    }
    for (i = k + 3; k < i; k++)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        dw2n_normal_pipe_step(&pipe, ring[k & 3], 0, 0, 0, 0);
#else
        EE_VU0_NORMAL_PIPE_DRAIN(ring[k & 3]);
#endif
}
