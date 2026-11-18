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
    int nv = n, nq = n;
    int hdr = FlagHeaderQwords;
    int qwc = 2 * w * StripVertexQwords + StripHeaderQwords;
    int flagq = (n + 15) / 16;
    int rows = h - 1;
    int row, col, k;
    unsigned char *p;
    CClothData *d;

    d = (CClothData *)memalign(QwordBytes, FlagDataQwords(w, h) * QwordBytes);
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
        const bool hasPreviousRow = row != 0;
        const bool hasNextRow = row != h - 1;
        for (col = 0; col < w; col++) {
            SClothQuad *q = &d->m_quads[k];
            q->v[0] = col != 0 ? k - 1 : -1;
            q->v[1] = col != w - 1 ? k + 1 : -1;
            q->v[2] = hasPreviousRow ? k - w : -1;
            q->v[3] = hasNextRow ? k + w : -1;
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
    AdvanceQwords(p, n);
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
    SClothChunk *c = d->m_chunks;
    SFlagStripHeader *pkt = (SFlagStripHeader *)(p + rows * sizeof(SClothChunk));
    for (row = 0; row < rows; row++) {
        float *uv;
        unsigned int lower_z, lower_w;
        unsigned int *col4;
        int *idx;
        c->qwc = qwc;
        pkt->gif[1] = vertical ? 0x302e4000 : 0x300e4000;
        c->texture = tex;
        c->reserved[0] = 0;
        c->reserved[1] = 0;
        c->reserved[2] = 0;
        c->packet = pkt;
        pkt->vif[0] = 0;
        pkt->vif[1] = 0;
        pkt->vif[2] = 0;
        pkt->vif[3] = VifUnpackV4_32 | VifTops | ((w * 2 * StripVertexQwords + 1) << 16);
        pkt->gif[0] = (w * 2) | GifEnd;
        pkt->gif[2] = GifVertexRegisters;
        pkt->gif[3] = 0;
        // Interleaved top and bottom UV vectors use eight float words per column.
        // Field cursors use byte addresses because their final step crosses the section boundary.
        uv = (float *)(pkt + 1);
        lower_z = reinterpret_cast<unsigned int>(uv) + 6 * sizeof(float);
        lower_w = reinterpret_cast<unsigned int>(uv) + 7 * sizeof(float);
        for (col = 0; col < w; col++) {
            float *bottom_end = reinterpret_cast<float *>(lower_w);
            float u;

            bottom_end[-6] = (float)row / (float)rows;
            bottom_end[-5] = 0.0f;
            bottom_end[-4] = 0.0f;
            uv += 8;
            bottom_end[-2] = (float)(row + 1) / (float)rows;
            u = (float)col / (float)(w - 1);
            bottom_end[-3] = u;
            bottom_end[-7] = u;
            *reinterpret_cast<float *>(lower_z) = 0.0f;
            *bottom_end = 0.0f;
            lower_z += 8 * sizeof(float);
            lower_w += 8 * sizeof(float);
        }
        col4 = (unsigned int *)uv;
        {
            unsigned int alpha = reinterpret_cast<unsigned int>(col4) + 3 * sizeof(*col4);
            unsigned int blue = reinterpret_cast<unsigned int>(col4) + 2 * sizeof(*col4);
            int remaining = w * 2;
            if (remaining > 0) {
                do {
                    unsigned int *last = reinterpret_cast<unsigned int *>(alpha);

                    last[-3] = 128;
                    col4 += 4;
                    last[-2] = 128;
                    --remaining;
                    *reinterpret_cast<unsigned int *>(blue) = 128;
                    *last = 128;
                    blue += 4 * sizeof(*col4);
                    alpha += 4 * sizeof(*col4);
                } while (remaining);
            }
        }
        idx = (int *)col4;
        if (w > 0) {
            unsigned int lower_address = reinterpret_cast<unsigned int>(idx) + sizeof(*idx);
            int upper_start = row * w;
            int lower_start = (row + 1) * w;
            for (col = 0; col < w; col++) {
                int *lower = reinterpret_cast<int *>(lower_address);
                lower[-1] = upper_start + col;
                lower[0] = lower_start + col;
                idx += 2;
                lower_address += 2 * sizeof(*idx);
            }
        }
        if (w & 1) {
            *idx++ = 0;
            *idx++ = 0;
        }
        pkt = (SFlagStripHeader *)idx;
        c++;
    }
    d->m_44 = 0;
    return d;
}
