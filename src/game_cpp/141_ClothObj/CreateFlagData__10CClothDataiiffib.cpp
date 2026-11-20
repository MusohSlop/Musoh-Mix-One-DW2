/* ClothObj.cpp: CClothData::CreateFlagData(int w, int h, float width, float height, int tex, bool vertical).
   Builds a w x h flag mesh in one memalign block: header (5 qw), fixed flags, neighbour quads,
   positions, normals, per-row chunk descriptors and per-row VIF/GIF strip packets. */

extern "C" void *memalign(unsigned int, unsigned int);
extern "C" void *memset(void *, int, unsigned int);

struct CVector {
    float x, y, z, w;
};

struct SClothQuad {
    int v[4];
};

struct SFlagStripHeader {
    unsigned int vif[4];
    unsigned int gif[4];
};

struct SClothChunk {
    SFlagStripHeader *packet;
    int qwc;
    unsigned short reserved[3];
    unsigned short texture;
};

class CClothData {
public:
    int m_type;                 /* 0x00 */
    int m_pad4;
    int m_8, m_c;               /* 0x08 */
    int m_count;                /* 0x10 */
    int m_14;                   /* 0x14 */
    int m_18, m_1c;             /* 0x18 */
    int m_20;                   /* 0x20 */
    float m_dx, m_dy;           /* 0x24 */
    unsigned char *m_flags;     /* 0x2c */
    SClothQuad *m_quads;        /* 0x30 */
    CVector *m_pos;             /* 0x34 */
    CVector *m_normal;          /* 0x38 */
    CVector *m_pos0;            /* 0x3c */
    SClothChunk *m_chunks;      /* 0x40 */
    int m_44;                   /* 0x44 */
    static CClothData *CreateFlagData(int w, int h, float width, float height, int tex, bool vertical);
};

enum {
    QwordBytes = 16,
    FlagHeaderQwords = (sizeof(CClothData) + QwordBytes - 1) / QwordBytes,
    StripHeaderQwords = sizeof(SFlagStripHeader) / QwordBytes,
    StripVertexQwords = sizeof(CVector) / QwordBytes + sizeof(unsigned int[4]) / QwordBytes,
    VifUnpackV4_32 = 0x6c000000,
    VifTops = 0x8000,
    GifEnd = 0x8000,
    GifSt = 2,
    GifRgbaq = 1,
    GifXyzf2 = 4,
    GifVertexRegisters = GifSt | (GifRgbaq << 4) | (GifXyzf2 << 8)
};

static inline void AdvanceQwords(unsigned char *&p, int count)
{
    p += count * QwordBytes;
}

static inline int FlagDataQwords(int w, int h)
{
    int n = w * h;
    int qwc = 2 * w * StripVertexQwords + StripHeaderQwords;
    int flagq = (n + 15) / 16;
    int rows = h - 1;
    int header_and_strip_words = rows * (qwc + (w + 1) / 2) + FlagHeaderQwords;
    int flag_and_quad_words = flagq + n;
    int vector_and_chunk_words = n * 2 + rows;
    return (header_and_strip_words + flag_and_quad_words) + vector_and_chunk_words;
}

CClothData *CClothData::CreateFlagData(int w, int h, float width, float height, int tex, bool vertical)
{
    int n = w * h;
    int hdr = FlagHeaderQwords;
    int qwc = 2 * w * StripVertexQwords + StripHeaderQwords;
    int flagq = (n + 15) / 16;
    int row, col, k;
    unsigned char *p;
    CClothData *d;
    int np = n, nq = n, nv = n;
    int rows = h - 1;

    d = (CClothData *)memalign(QwordBytes, FlagDataQwords(w, h) * QwordBytes);
    int nc = rows;
    d->m_type = 2;
    d->m_8 = 0;
    d->m_c = 0;
    d->m_count = nv;
    d->m_14 = 100;
    if (vertical) {
        d->m_18 = 0;
        d->m_1c = rows;
    } else {
        d->m_18 = rows;
        d->m_1c = 0;
    }
    p = (unsigned char *)d + hdr * QwordBytes;
    d->m_flags = p;
    d->m_20 = 0;
    AdvanceQwords(p, flagq);
    d->m_dx = (width) / ((float)w);
    d->m_dy = (height) / ((float)h);
    memset(d->m_flags, 0, flagq * QwordBytes);
    d->m_flags[0] = 1;
    d->m_flags[(h - 1) * w] = 1;

    d->m_quads = (SClothQuad *)p;
    k = 0;
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            SClothQuad *q = &d->m_quads[k];
            q->v[0] = col != 0 ? k - 1 : -1;
            q->v[1] = col != w - 1 ? k + 1 : -1;
            q->v[2] = row != 0 ? k - w : -1;
            q->v[3] = row != h - 1 ? k + w : -1;
            k++;
        }
    }
    AdvanceQwords(p, nq);
    d->m_pos0 = (CVector *)p;
    d->m_pos = (CVector *)p;
    k = 0;
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            CVector *v = &d->m_pos[k];
            v->y = (height * (float)row) / ((float)(h - 1));
            v->z = 0.0f;
            v->w = 1.0f;
            v->x = (width * (float)col) / ((float)(w - 1));
            k++;
        }
    }
    AdvanceQwords(p, np);
    d->m_normal = (CVector *)p;
    k = 0;
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            CVector *v = &d->m_normal[k];
            v->x = 0.0f;
            v->y = 0.0f;
            v->z = 1.0f;
            v->w = 0.0f;
            k++;
        }
    }
    AdvanceQwords(p, nv);
    d->m_chunks = (SClothChunk *)p;
    AdvanceQwords(p, nc);
    SClothChunk *c = d->m_chunks;
    for (row = 0; row < rows; row++) {
        SClothChunk *cur = c++;
        SFlagStripHeader *pkt = (SFlagStripHeader *)p;
        float *uv;
        unsigned int *col4;
        int *idx;
        cur->qwc = qwc;
        pkt->gif[1] = vertical ? 0x302e4000 : 0x300e4000;
        cur->texture = tex;
        cur->reserved[0] = 0;
        cur->reserved[1] = 0;
        cur->reserved[2] = 0;
        cur->packet = pkt;
        pkt->vif[0] = 0;
        pkt->vif[1] = 0;
        pkt->vif[2] = 0;
        pkt->vif[3] = VifUnpackV4_32 | VifTops | ((w * 2 * StripVertexQwords + 1) << 16);
        pkt->gif[0] = (w * 2) | GifEnd;
        pkt->gif[2] = GifVertexRegisters;
        pkt->gif[3] = 0;
        uv = (float *)(pkt + 1);
        for (col = 0; col < w; col++) {
            float u = (float)col / (float)(w - 1);
            *uv++ = u;
            *uv++ = (float)row / (float)(h - 1);
            *uv++ = 0.0f;
            *uv++ = 0.0f;
            *uv++ = u;
            *uv++ = (float)(row + 1) / (float)(h - 1);
            *uv++ = 0.0f;
            *uv++ = 0.0f;
        }
        col4 = (unsigned int *)uv;
        for (k = 0; k < w * 2; k++) {
            *col4++ = 128;
            *col4++ = 128;
            *col4++ = 128;
            *col4++ = 128;
        }
        idx = (int *)col4;
        for (col = 0; col < w; col++) {
            *idx++ = row * w + col;
            *idx++ = (row + 1) * w + col;
        }
        if (w & 1) {
            *idx++ = 0;
            *idx++ = 0;
        }
        p = (unsigned char *)idx;
    }
    d->m_44 = 0;
    return d;
}
