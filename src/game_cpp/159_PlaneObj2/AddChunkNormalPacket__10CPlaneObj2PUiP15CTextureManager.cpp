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

unsigned int *CPlaneObj2::AddChunkNormalPacket(unsigned int *p, CTextureManager *tm)
{
    int cols1, n2, n, row, i;
    CPlaneVertex *v0, *v1, *base;

    int head;

    row = 0;
    cols1 = m_pData->m_cols + 1;
    p = tm->AddChunk(p, m_texture, 0);
    n2 = cols1 * 2;
    n = n2 >> 1;
    head = (cols1 * 4 + 1) + (cols1 * 6 + 1);
    for (; row < m_pData->m_rows; row++) {
        p[0] = 0x10000000;
        p[1] = 0;
        p += 2;
        *p++ = 0x60018111;
        *p++ = 0;
        if (row < 2) {
            CMatrix m;

            p[0] = 0x10000004;
            p[1] = 0;
            p += 2;
            *p++ = 0;
            *p++ = 0x6c048112;
            sceVu0CopyMatrix(m, *this);
            m.m[3][3] = m_scale;
            m.Translate(m_pos);
            *(CMatrix *)p = m;
            p += 16;
        }
        p[0] = (head + (n2 + 8 + cols1 * 6) + 3) / 4 | 0x10000000;
        p[1] = 0;
        p += 2;
        *p++ = 0;
        *p++ = 0x6c018000;
        *(unsigned long *)p = (unsigned long)n2 | ((unsigned long)1 << 15) | ((unsigned long)1 << 46)
            | ((unsigned long)0x1c << 47) | ((unsigned long)0 << 58) | ((unsigned long)3 << 60);
        ((unsigned long *)p)[1] = 0x412;
        p += 4;
        *p++ = (cols1 << 17) | 0x64008001;
        base = m_pData->m_vertex + row * n;
        v0 = base;
        v1 = base + n;
        for (i = 0; i < n; i++, v0++, v1++) {
            float uv0[4], uv1[4];

            uv0[0] = v0->u + m_uOffset;
            uv0[1] = v0->v + m_vOffset;
            uv1[0] = v1->u + m_uOffset;
            uv1[1] = v1->v + m_vOffset;
            p[0] = *(unsigned int *)&uv0[0];
            p[1] = *(unsigned int *)&uv0[1];
            p[2] = *(unsigned int *)&uv1[0];
            p[3] = *(unsigned int *)&uv1[1];
            p += 4;
        }
        v0 = base;
        v1 = base + n;
        *p++ = (n2 + 1) | 0x6e000000 | ((n2 << 16) | 0x8000);
        for (i = 0; i < n; i++, v0++, v1++) {
            p[0] = v0->r | (v0->g << 8) | (v0->b << 16) | (v0->a << 24);
            p[1] = v1->r | (v1->g << 8) | (v1->b << 16) | (v1->a << 24);
            p += 2;
        }
        v0 = base;
        v1 = base + n;
        *p++ = (n2 * 2) | 0x68000001 | ((n2 << 17) | 0x8000);
        for (i = 0; i < n; i++, v0++, v1++) {
            p[0] = *(unsigned int *)&v0->pos.x;
            p[1] = *(unsigned int *)&v0->pos.y;
            p[2] = *(unsigned int *)&v0->pos.z;
            p[3] = *(unsigned int *)&v1->pos.x;
            p[4] = *(unsigned int *)&v1->pos.y;
            p[5] = *(unsigned int *)&v1->pos.z;
            p += 6;
        }
        v0 = base;
        v1 = base + n;
        for (i = 0; i < n; i++, v0++, v1++) {
            p[0] = *(unsigned int *)&v0->normal.x;
            p[1] = *(unsigned int *)&v0->normal.y;
            p[2] = *(unsigned int *)&v0->normal.z;
            p[3] = *(unsigned int *)&v1->normal.x;
            p[4] = *(unsigned int *)&v1->normal.y;
            p[5] = *(unsigned int *)&v1->normal.z;
            p += 6;
        }
        p = PostsetChunk(p);
    }
    return p;
}
