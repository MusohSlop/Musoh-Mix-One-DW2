/* PlaneObj2.cpp: CPlaneObj2::AddChunkNormalPacket (draft) */

extern "C" void sceVu0CopyMatrix(float m0[4][4], float m1[4][4]);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif

struct CVector {
    float x, y, z, w;
};

typedef float Matrix44[4][4];

class CMatrix {
public:
    float m[4][4];
    operator Matrix44 &();
    void Translate(const CVector &v);
};

struct CPlaneVertex {           /* 0x30 bytes */
    CVector pos;                /* 0x00 */
    CVector normal;             /* 0x10 */
    float u, v;                 /* 0x20 */
    unsigned char r, g, b, a;   /* 0x28 */
    int pad;
};

class CPlaneData2 {
public:
    CPlaneVertex *m_vertex;     /* 0x00 */
    int m_rows;                 /* 0x04 */
    int m_cols;                 /* 0x08 */
};

class CTextureManager {
public:
    unsigned int *AddChunk(unsigned int *p, int id, int flag);
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj : public CMatrix { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    CVector m_pos;              /* 0x40 */
    float m_scale;              /* 0x50 */
    short m_texture;            /* 0x54 */
    char pad56[6]; void *dw2_p5c;
    unsigned int *PostsetChunk(unsigned int *p);
};
#else
class CBaseObj : public CMatrix {
public:
    CVector m_pos;              /* 0x40 */
    float m_scale;              /* 0x50 */
    short m_texture;            /* 0x54 */
    char pad56[0x60 - 0x56];
    unsigned int *PostsetChunk(unsigned int *p);
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CPlaneObj2 : public CBaseObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); public:
    CPlaneData2 *m_pData;       /* 0x60 */
    float m_uOffset;            /* 0x64 */
    float m_vOffset;            /* 0x68 */
    unsigned int *AddChunkNormalPacket(unsigned int *p, CTextureManager *tm);
};
#else
class CPlaneObj2 : public CBaseObj {
public:
    CPlaneData2 *m_pData;       /* 0x60 */
    float m_uOffset;            /* 0x64 */
    float m_vOffset;            /* 0x68 */
    unsigned int *AddChunkNormalPacket(unsigned int *p, CTextureManager *tm);
};
#endif

union UL {
    unsigned long ul;
    unsigned int ui[2];
};

enum {
    DmaTagCnt = 0x10000000,
    VifTops = 0x8000,
    VifUnpackV3_32 = 0x68000000,
    VifUnpackV4_32 = 0x6c000000,
    VifUnpackV4_8 = 0x6e000000,
    GifRgbaq = 1,
    GifSt = 2,
    GifXyzf2 = 4,
    GifVertexRegisters = GifSt | (GifRgbaq << 4) | (GifXyzf2 << 8)
};

unsigned int *CPlaneObj2::AddChunkNormalPacket(unsigned int *p, CTextureManager *tm)
{
    int cols1, n2, n, row, i;
    int uv, vec, col;
    CPlaneVertex *v0, *v1, *base;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {
        /* PC: each row as a scene job: the vertex mode, the matrix (the first two rows; copied, as it was into the
           packet) and the row's batch built as the program reads it at TOP (in the frame's room), each quadword as the PS2's unpacks
           wrote it: the GIF tag; the texture coordinates (V2: u v u v); the colours (V4-8, signed); the positions,
           then the normals (V3: w 0) */
        cols1 = m_pData->m_cols + 1;
        p = tm->AddChunk(p, m_texture, 0);
        n2 = cols1 * 2;
        n = n2 >> 1;
        for (row = 0; row < m_pData->m_rows; row++) {
            unsigned int *image = (unsigned int *)dw2_scene_room(1 + 4 * n2), *q = image;
            if (!image)
                return p;
            p = dw2_scene_mode(p, 0);
            if (row < 2) {
                CMatrix m;
                sceVu0CopyMatrix(m.m, *this);
                m.m[3][3] = m_scale;
                m.Translate(m_pos);
                p = dw2_scene_matrix(p, 274, &m, 4, 1);
            }
            {
                unsigned long nloop = (unsigned long)n2 | ((unsigned long)1 << 15);
                unsigned long tag = nloop | ((unsigned long)1 << 46) | ((unsigned long)0x1c << 47) | ((unsigned long)3 << 60);
                q[0] = (unsigned int)tag;
                q[1] = (unsigned int)(tag >> 32);
                q[2] = GifVertexRegisters;
                q[3] = 0;
                q += 4;
            }
            base = m_pData->m_vertex + row * n;
            for (i = 0, v0 = base, v1 = base + n; i < n; i++, v0++, v1++) {
                float uv0[2], uv1[2];
                uv0[0] = v0->u + m_uOffset;
                uv0[1] = v0->v + m_vOffset;
                uv1[0] = v1->u + m_uOffset;
                uv1[1] = v1->v + m_vOffset;
                q[0] = q[2] = *(unsigned int *)&uv0[0];
                q[1] = q[3] = *(unsigned int *)&uv0[1];
                q[4] = q[6] = *(unsigned int *)&uv1[0];
                q[5] = q[7] = *(unsigned int *)&uv1[1];
                q += 8;
            }
            for (i = 0, v0 = base, v1 = base + n; i < n; i++, v0++, v1++) {
                q[0] = (int)(signed char)v0->r; q[1] = (int)(signed char)v0->g;
                q[2] = (int)(signed char)v0->b; q[3] = (int)(signed char)v0->a;
                q[4] = (int)(signed char)v1->r; q[5] = (int)(signed char)v1->g;
                q[6] = (int)(signed char)v1->b; q[7] = (int)(signed char)v1->a;
                q += 8;
            }
            for (i = 0, v0 = base, v1 = base + n; i < n; i++, v0++, v1++) {
                q[0] = *(unsigned int *)&v0->pos.x; q[1] = *(unsigned int *)&v0->pos.y;
                q[2] = *(unsigned int *)&v0->pos.z; q[3] = 0;
                q[4] = *(unsigned int *)&v1->pos.x; q[5] = *(unsigned int *)&v1->pos.y;
                q[6] = *(unsigned int *)&v1->pos.z; q[7] = 0;
                q += 8;
            }
            for (i = 0, v0 = base, v1 = base + n; i < n; i++, v0++, v1++) {
                q[0] = *(unsigned int *)&v0->normal.x; q[1] = *(unsigned int *)&v0->normal.y;
                q[2] = *(unsigned int *)&v0->normal.z; q[3] = 0;
                q[4] = *(unsigned int *)&v1->normal.x; q[5] = *(unsigned int *)&v1->normal.y;
                q[6] = *(unsigned int *)&v1->normal.z; q[7] = 0;
                q += 8;
            }
            p = dw2_scene_image(p, image, 1 + 4 * n2);
        }
        return p;
    }
    return p;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else

    cols1 = m_pData->m_cols + 1;
    row = 0;
    p = tm->AddChunk(p, m_texture, 0);
    n2 = cols1 * 2;
    n = n2 >> 1;
    for (; row < m_pData->m_rows; row++) {
        p[1] = 0;
        p[0] = DmaTagCnt;
        p += 2;
        *p++ = 0x60018111;
        *p++ = 0;
        if (row < 2) {
            CMatrix m;

            p[1] = 0;
            p[0] = DmaTagCnt | (sizeof(CMatrix) / 16);
            p += 2;
            *p++ = 0;
            *p++ = VifUnpackV4_32 | ((sizeof(CMatrix) / 16) << 16) | VifTops | 0x112;
            sceVu0CopyMatrix(m.m, *this);
            m.m[3][3] = m_scale;
            m.Translate(m_pos);
            *(CMatrix *)p = m;
            p += 16;
        }
        unsigned long nloop;
        p[0] = (((uv = n2 * 2 + 1) + (col = (nloop = (unsigned long)n2 | ((unsigned long)1 << 15), n2 + 8))) + ((vec = n2 * 3 + 1) + (n2 * 3 + 3))) / 4 | DmaTagCnt;
        p[1] = 0;
        p += 2;
        *p++ = 0;
        *p++ = VifUnpackV4_32 | (1 << 16) | VifTops;
        ((UL *)p)->ul = nloop | ((unsigned long)1 << 46)
            | ((unsigned long)0x1c << 47) | ((unsigned long)0 << 58) | ((unsigned long)3 << 60);
        ((UL *)p)[1].ul = GifVertexRegisters;
        p += 4;
        *p++ = (cols1 << 17) | 0x64008001;
        v0 = m_pData->m_vertex + row * n;
        v1 = v0 + n;
        base = v0;
        for (i = 0; i < n; i++, v0++, v1++) {
            float uv0[4], uv1[4];

            uv0[0] = v0->u + m_uOffset;
            uv0[1] = v0->v + m_vOffset;
            uv1[0] = v1->u + m_uOffset;
            uv1[1] = v1->v + m_vOffset;
            *p++ = *(unsigned int *)&uv0[0];
            *p++ = *(unsigned int *)&uv0[1];
            *p++ = *(unsigned int *)&uv1[0];
            *p++ = *(unsigned int *)&uv1[1];
        }
        const unsigned int colorLength = (unsigned int)n2 << 16;
        const unsigned int colorAddress = n2 + 1;
        v0 = base;
        v1 = base + n;
        unsigned int colorBot = colorAddress | VifUnpackV4_8;
        unsigned int colorTop = colorLength | VifTops;
        *p++ = colorBot | colorTop;
        for (i = 0; i < n; i++, v0++, v1++) {
            *p++ = v0->r | ((unsigned int)v0->g << 8) |
                   ((unsigned int)v0->b << 16) | ((unsigned int)v0->a << 24);
            *p++ = v1->r | ((unsigned int)v1->g << 8) |
                   ((unsigned int)v1->b << 16) | ((unsigned int)v1->a << 24);
        }
        const unsigned int vectorLength = (unsigned int)n2 << 17;
        v0 = base;
        unsigned int vectorTop = vectorLength | VifTops;
        const unsigned int vectorAddress = (unsigned int)n2 * 2;
        unsigned int vectorBot = vectorAddress | (VifUnpackV3_32 | 1);
        v1 = base + n;
        *p++ = vectorBot | vectorTop;
        for (i = 0; i < n; i++, v0++, v1++) {
            *p++ = *(unsigned int *)&v0->pos.x;
            *p++ = *(unsigned int *)&v0->pos.y;
            *p++ = *(unsigned int *)&v0->pos.z;
            *p++ = *(unsigned int *)&v1->pos.x;
            *p++ = *(unsigned int *)&v1->pos.y;
            *p++ = *(unsigned int *)&v1->pos.z;
        }
        v0 = base;
        v1 = base + n;
        for (i = 0; i < n; i++, v0++, v1++) {
            const CVector &first = v0->normal;
            const CVector &second = v1->normal;
            *p++ = *(const unsigned int *)&first.x;
            *p++ = *(const unsigned int *)&first.y;
            *p++ = *(const unsigned int *)&first.z;
            *p++ = *(const unsigned int *)&second.x;
            *p++ = *(const unsigned int *)&second.y;
            *p++ = *(const unsigned int *)&second.z;
        }
        p = PostsetChunk(p);
    }
    return p;
#endif
}
