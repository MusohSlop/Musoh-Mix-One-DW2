/* ClothObj.cpp: CClothData::CreateFlagData(int w, int h, float width, float height, int tex, bool vertical).
   Builds a w x h flag mesh in one memalign block: header (5 qw), fixed flags, neighbour quads,
   positions, normals, per-i chunk descriptors and per-i VIF/GIF strip packets. */

extern "C" void *memalign(unsigned int, unsigned int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void *, int, __SIZE_TYPE__);
#else
extern "C" void *memset(void *, int, unsigned int);
#endif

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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
#include "dw2_native.h"
/* PC: the record's pointer words stay 4 bytes on x86-64, offsets from the record (a chunk's from the chunk), as
   CClothData::Create keeps them (slot_D298; 141_ClothObj.h's view) */
struct SClothChunk {
    DW2_REL32_IN(SFlagStripHeader, 0x00) packet;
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
    DW2_REL32_IN(unsigned char, 0x2c) m_flags; /* 0x2c */
    DW2_REL32_IN(SClothQuad, 0x30) m_quads;    /* 0x30 */
    DW2_REL32_IN(CVector, 0x34) m_pos;         /* 0x34 */
    DW2_REL32_IN(CVector, 0x38) m_normal;      /* 0x38 */
    DW2_REL32_IN(CVector, 0x3c) m_pos0;        /* 0x3c */
    DW2_REL32_IN(SClothChunk, 0x40) m_chunks;  /* 0x40 */
    DW2_REL32_IN(char, 0x44) m_44;             /* 0x44: the collision data pointer (141_ClothObj.h), set to 0 here */
    static CClothData *CreateFlagData(int w, int h, float width, float height, int tex, bool vertical);
};
#else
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
#endif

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
    int i, j, k;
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
    d->m_dx = width / w;
    d->m_dy = height / h;
    memset(d->m_flags, 0, flagq * QwordBytes);
    p += flagq * QwordBytes;
    d->m_flags[0] = 1;
    d->m_flags[(h - 1) * w] = 1;

    d->m_quads = (SClothQuad *)p;
    k = 0;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            SClothQuad *q = &d->m_quads[k];
            q->v[0] = j != 0 ? k - 1 : -1;
            q->v[1] = j != w - 1 ? k + 1 : -1;
            q->v[2] = i != 0 ? k - w : -1;
            q->v[3] = i != h - 1 ? k + w : -1;
            k++;
        }
    }
    p += nq * QwordBytes;
    d->m_pos0 = (CVector *)p;
    d->m_pos = (CVector *)p;
    k = 0;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            CVector *v = &d->m_pos[k];
            v->x = (width * (float)j) / ((float)(w - 1));
            v->y = (height * (float)i) / ((float)(h - 1));
            v->z = 0.0f;
            v->w = 1.0f;
            k++;
        }
    }
    p += np * QwordBytes;
    d->m_normal = (CVector *)p;
    k = 0;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++, k++) {
            CVector *v = &d->m_normal[k];
            v->x = 0.0f;
            v->y = 0.0f;
            v->z = 1.0f;
            v->w = 0.0f;
        }
    }
    p += nv * QwordBytes;
    d->m_chunks = (SClothChunk *)p;
    p += nc * QwordBytes;
    SClothChunk *c = d->m_chunks;
    for (j = 0; j < rows; j++) {
        SFlagStripHeader *pkt = (SFlagStripHeader *)p;
        float *uv;
        unsigned int *col4;
        int *idx;
        c->qwc = qwc;
        c->texture = tex;
        c->reserved[0] = 0;
        c->reserved[1] = 0;
        c->reserved[2] = 0;
        c->packet = pkt;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        {   /* PC: the strip's stream by name (port/include/dw2_native.h) where the PS2 had its UNPACK: the run, the
               texture coordinates and the colours after it, four-word vectors to TOP */
            dw2_stream *s = (dw2_stream *)pkt->vif;
            s->form = DW2_STREAM_V4;
            s->cont = 0;
            s->at = 0;
            s->count = w * 2 * StripVertexQwords + 1;
        }
#else
        pkt->vif[0] = 0;
        pkt->vif[1] = 0;
        pkt->vif[2] = 0;
        pkt->vif[3] = VifUnpackV4_32 | VifTops | ((w * 2 * StripVertexQwords + 1) << 16);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: the strip's run (port/include/dw2_native.h) where the PS2 had its GIF tag: its vertices, a strip
           shaded and textured (fogged when vertical) */
        pkt->gif[0] = w * 2;
        pkt->gif[1] = DW2_RUN_VERTICES_PRIM;
        pkt->gif[2] = vertical ? 0x5c : 0x1c;
        pkt->gif[3] = DW2_RUN_LAST;
#else
        pkt->gif[0] = (w * 2) | GifEnd;
        pkt->gif[1] = vertical ? 0x302e4000 : 0x300e4000;
        pkt->gif[2] = GifVertexRegisters;
        pkt->gif[3] = 0;
#endif
        uv = (float *)(pkt + 1);
        for (i = 0; i < w; i++) {
            float u = (float)i / (float)(w - 1);
            *uv++ = u;
            *uv++ = (float)j / (float)(h - 1);
            *uv++ = 0.0f;
            *uv++ = 0.0f;
            *uv++ = u;
            *uv++ = (float)(j + 1) / (float)(h - 1);
            *uv++ = 0.0f;
            *uv++ = 0.0f;
        }
        col4 = (unsigned int *)uv;
        for (i = 0; i < w * 2; i++) {
            *col4++ = 128;
            *col4++ = 128;
            *col4++ = 128;
            *col4++ = 128;
        }
        idx = (int *)col4;
        for (i = 0; i < w; i++) {
            *idx++ = j * w + i;
            *idx++ = (j + 1) * w + i;
        }
        if (w & 1) {
            *idx++ = 0;
            *idx++ = 0;
        }
        p = (unsigned char *)idx;
        c++;
    }
    d->m_44 = 0;
    return d;
}
