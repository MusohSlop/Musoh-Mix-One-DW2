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

static inline void AdvanceQwords(unsigned char *&p, int count)
{
    p += count * 16;
}

static inline int FlagDataQwords(int w, int h)
{
    int n = w * h;
    int qwc = w * 4 + 2;
    int flagq = (n + 15) / 16;
    int rows = h - 1;
    return rows * (qwc + (w + 1) / 2) + 5 + (flagq + n) + n * 2 + rows;
}

CClothData *CClothData::CreateFlagData(int w, int h, float width, float height, int tex, bool vertical)
{
    int n = w * h;
    int nv = n, nq = n;
    int hdr = 5;
    int qwc = w * 4 + 2;
    int flagq = (n + 15) / 16;
    int rows = h - 1;
    int row, col, k;
    unsigned char *p;
    CClothData *d;

    d = (CClothData *)memalign(16, FlagDataQwords(w, h) * 16);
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
    p = (unsigned char *)d + hdr * 16;
    d->m_flags = p;
    d->m_20 = 0;
    AdvanceQwords(p, flagq);
    d->m_dx = (width) / ((float)w);
    d->m_dy = (height) / ((float)h);
    memset(d->m_flags, 0, flagq * 16);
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
        CVector *top, *bottom;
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
        pkt->vif[3] = 0x6c008000 | ((w * 4 + 1) << 16);
        pkt->gif[0] = (w * 2) | 0x8000;
        pkt->gif[2] = 0x412;
        pkt->gif[3] = 0;
        // The strip interleaves vertices from the top and bottom rows.
        top = (CVector *)(pkt + 1);
        bottom = top + 1;
        for (col = 0; col < w; col++) {
            top->y = ((float)row) / ((float)rows);
            top->z = 0.0f;
            top->w = 0.0f;
            bottom->y = ((float)(row + 1)) / ((float)rows);
            float u = (float)col / (float)(w - 1);
            bottom->x = u;
            top->x = u;
            bottom->z = 0.0f;
            bottom->w = 0.0f;
            top += 2;
            bottom += 2;
        }
        col4 = (unsigned int *)top;
        for (col = 0; col < w * 2; col++) {
            col4[0] = 128;
            col4[1] = 128;
            col4[2] = 128;
            col4[3] = 128;
            col4 += 4;
        }
        idx = (int *)col4;
        for (col = 0; col < w; col++) {
            idx[0] = row * w + col;
            idx[1] = (row + 1) * w + col;
            idx += 2;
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
