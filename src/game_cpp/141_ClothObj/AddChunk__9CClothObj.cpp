/* ClothObj.cpp: CClothObj::AddChunk (GIF packet build per cloth primitive). Layout as in the
   CClothObj destructor unit; offsets from the original accesses. */
class CMatrix {
public:
    float m[16];
    CMatrix() { Unit(); }
    void Unit();
};

class CTextureManager {
public:
    unsigned int *AddChunk(unsigned int *packet, int texture, int flag);
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char m_base[0x5c];
    virtual ~CBaseObj();
};
#else
class CBaseObj {
public:
    char m_base[0x5c];
    virtual ~CBaseObj();
};
#endif

namespace CU {
template <class T, int N> class CPtrArray {
public:
    T *m_item[N];
    int m_count;
    T **m_begin;
    T **m_end;
    T **Begin() { m_begin = m_item; return m_begin; }
    T **End() { m_end = m_item + m_count; return m_end; }
};
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
struct CClothTex {
    DW2_REL32_IN(unsigned int, 0x00) addr; /* 0x00 (PC: 4 bytes on x86-64, an offset from the packet: 141_ClothObj.h) */
    unsigned int size;              /* 0x04 */
    char pad8[6];
    unsigned short texture;         /* 0x0e */
};
#else
struct CClothTex {
    void *addr;                     /* 0x00 */
    unsigned int size;              /* 0x04 */
    char pad8[6];
    unsigned short texture;         /* 0x0e */
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothObj : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    class CClothPrim {
    public:
        CClothTex *tex;             /* 0x00 */
        unsigned int *buf[2];       /* 0x04 */
        int qwc;                    /* 0x0c */
        int index;                  /* 0x10 */
    };
    char m_pad60[0]; void *dw2_p60[4098]; char dw2_m_pad60_4068[4]; void *dw2_p406c[4098]; char dw2_m_pad60_8074[4]; void *dw2_p8078[4]; char dw2_m_pad60_8088[4]; void *dw2_p808c[2]; char dw2_m_pad60_8094[4]; void *dw2_p8098[2]; char dw2_m_pad60_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_m_pad60_80a4[4];
    int m_world;                    /* 0x80a8 */
    void GetLocalToWorldMatrix(CMatrix &matrix) const;
    unsigned int *AddChunk(unsigned int *packet, CU::CPtrArray<CClothPrim, 4096> &prims, CTextureManager *manager);
};
#else
class CClothObj : public CBaseObj {
public:
    class CClothPrim {
    public:
        CClothTex *tex;             /* 0x00 */
        unsigned int *buf[2];       /* 0x04 */
        int qwc;                    /* 0x0c */
        int index;                  /* 0x10 */
    };
    char m_pad60[0x80a8 - 0x60];
    int m_world;                    /* 0x80a8 */
    void GetLocalToWorldMatrix(CMatrix &matrix) const;
    unsigned int *AddChunk(unsigned int *packet, CU::CPtrArray<CClothPrim, 4096> &prims, CTextureManager *manager);
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
/* PC: a cloth's vertex count, as CClothPrim's constructor takes it (SClothTex::VertexCount, 141_ClothObj.h) */
static inline unsigned int ClothVertexCount(const CClothTex *t)
{
    unsigned int n = t->addr[1] & 0x7fff;
    return n ? n : t->addr[4] & 0x7fff;
}
#endif

static inline void Put1(unsigned int *&p, unsigned int a) { *p = a; p++; }
static inline void Put2(unsigned int *&p, unsigned int a, unsigned int b) { p[0] = a; p[1] = b; p += 2; }

unsigned int *CClothObj::AddChunk(unsigned int *packet, CU::CPtrArray<CClothPrim, 4096> &prims, CTextureManager *manager)
{
    CMatrix matrix;
    int count = 0;
    int texture = -1;
    CClothPrim **it;

    if (m_world) {
        matrix.Unit();
    } else {
        GetLocalToWorldMatrix(matrix);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the matrix (copied, as it was into the packet), the cloth's texture coordinates and colours and this
       frame's vertices as scene jobs (port/include/dw2_native.h) */
    for (it = prims.Begin(); it != prims.End(); it++) {
        CClothPrim *prim = *it;
        if (prim->tex->texture != texture) {
            texture = prim->tex->texture;
            packet = manager->AddChunk(packet, texture, 0);
        }
        if (count < 2) {
            packet = dw2_scene_mode(packet, 0);
            packet = dw2_scene_matrix(packet, 274, &matrix, 4, 1);
        }
        count++;
        packet = dw2_scene_batch(packet, prim->tex->addr, prim->tex->size);
        {   /* this frame's n positions and n normals (three floats each) to TOP + 2n + 1, then continued */
            unsigned int n = ClothVertexCount(prim->tex);
            packet = dw2_scene_stream(packet, prim->buf[prim->index] + 1, n * 2 + 1, n * 2, DW2_STREAM_V3, 1);
        }
    }
    return packet;
#else
    for (it = prims.Begin(); it != prims.End(); it++) {
        CClothPrim *prim = *it;
        if (prim->tex->texture != texture) {
            texture = prim->tex->texture;
            packet = manager->AddChunk(packet, texture, 0);
        }
        if (count < 2) {
            unsigned int tag = 0x10000000, reg;
            Put2(packet, tag, 0);
            reg = 0x60018111;
            Put1(packet, reg);
            Put1(packet, 0);
            tag |= 4;
            Put2(packet, tag, 0);
            Put1(packet, 0);
            reg = 0x6c048112;
            Put1(packet, reg);
            *(CMatrix *)packet = matrix;
            packet += 16;
        }
        count++;
        packet[0] = (*it)->tex->size | 0x40000000;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        packet[1] = (__UINTPTR_TYPE__)(unsigned int *)(*it)->tex->addr;    /* the DMA path's word (pointers64.md) */
#else
        packet[1] = (unsigned int)(*it)->tex->addr;
#endif
        packet[2] = 0;
        packet[3] = 0;
        {
        unsigned int head = (*it)->qwc, *body = (*it)->buf[(*it)->index];
        packet[4] = head | 0x40000000;
        packet[5] = (unsigned int)body;
        }
        packet[6] = 0;
        packet[7] = 0;
        packet += 8;
    }
    return packet;
#endif
}
