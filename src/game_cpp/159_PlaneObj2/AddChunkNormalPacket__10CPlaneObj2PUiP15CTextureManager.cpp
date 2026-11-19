/* PlaneObj2.cpp: CPlaneObj2::AddChunkNormalPacket (draft) */

extern "C" void sceVu0CopyMatrix(float m0[4][4], float m1[4][4]);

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

class CBaseObj : public CMatrix {
public:
    CVector m_pos;              /* 0x40 */
    float m_scale;              /* 0x50 */
    short m_texture;            /* 0x54 */
    char pad56[0x60 - 0x56];
    unsigned int *PostsetChunk(unsigned int *p);
};

class CPlaneObj2 : public CBaseObj {
public:
    CPlaneData2 *m_pData;       /* 0x60 */
    float m_uOffset;            /* 0x64 */
    float m_vOffset;            /* 0x68 */
    unsigned int *AddChunkNormalPacket(unsigned int *p, CTextureManager *tm);
};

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
}
