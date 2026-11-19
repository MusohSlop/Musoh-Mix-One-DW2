#include "098_feffect.h"

struct GifTag { u64 control, registers; };
struct GridTexel { unsigned int u, v; };
struct GridPosition { float x, y; };

enum {
    StripCount = 32,
    StripRows = 17,
    StripVertexCount = StripRows * 2,
    StripRegisterCount = 3,
    StripQwords = sizeof(GifTag) / 16 + StripVertexCount * StripRegisterCount,
    DmaCnt = 0x10000000,
    VifFlusha = 0x13000000,
    VifDirect = 0x50000000,
    GsTriangleStrip = 4,
    GsTexture = 1 << 4,
    GsAlphaBlend = 1 << 6,
    GsFixedUv = 1 << 8,
    GifRgbaq = 1,
    GifUv = 3,
    GifXyzf2 = 4
};

/* The GIF tag loops once per vertex over packed RGBAQ, UV, and XYZF2. */
static const u64 StripTag = StripVertexCount | (1ULL << 15) | (1ULL << 46) |
    ((u64)(GsTriangleStrip | GsTexture | GsAlphaBlend | GsFixedUv) << 47) |
    ((u64)StripRegisterCount << 60);
static const u64 StripRegisters = GifRgbaq | (GifUv << 4) | (GifXyzf2 << 8);

/* Redraw the framebuffer as 32 strips on a 33-by-17 grid with defocused interior vertices. */
unsigned int *CEffect2D::AddStripSpr(unsigned int *pkt, unsigned int addr)
{
    unsigned int alpha[StripCount + 1][StripRows];
    GridTexel uv[StripCount + 1][StripRows];
    GridPosition xy[StripCount + 1][StripRows];
    unsigned int z;
    int i, j;

    for (i = 0; i <= StripCount; i++) {
        for (j = 0; j < StripRows; j++) {
            uv[i][j].u = i * ((int)g_pDisplayInfo->width / 32);
            uv[i][j].v = j * ((int)g_pDisplayInfo->height / 16);
            if (j == 0 || j == StripRows - 1 || i == 0 || i == StripCount) {
                if (i == 0) {
                    xy[i][j].x = (float)(uv[i][j].u + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2)) - 2.0f;
                    xy[i][j].y = (float)(uv[i][j].v + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2));
                } else {
                    xy[i][j].x = (float)(uv[i][j].u + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2));
                    xy[i][j].y = (float)(uv[i][j].v + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2));
                }
            } else if (m_aDefocus[i][j] < 4.0f) {
                xy[i][j].x = (float)(uv[i][j].u + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2)) + m_aDefocus[i][j];
                xy[i][j].y = (float)(uv[i][j].v + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2)) + m_aDefocus[i][j] / 3.0f;
            } else {
                xy[i][j].x = (float)(uv[i][j].u + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2)) + 8.0f - m_aDefocus[i][j];
                xy[i][j].y = (float)(uv[i][j].v + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2)) + 2.6666667f - m_aDefocus[i][j] / 3.0f;
            }
            const unsigned int product = j * 30;
            const bool inRange = product < 129;
            unsigned int a = 128;
            if (inRange)
                a = product;
            alpha[i][j] = a;
        }
    }
    for (i = 0; i <= StripCount; i++) {
        for (j = 0; j < StripRows; j++) {
            if (m_aDefocus[i][j] > 8.0f) {
                m_aDefocus[i][j] = 0;
            } else {
                float add[3] = { 0.3f, 0.5f, 0.8f };
                m_aDefocus[i][j] += add[rand() % 3];
            }
        }
    }
    z = (unsigned int)g_pDisplayInfo->fHeight;
    pkt = SetFrameBuffTexReg(pkt, addr);
    for (i = 0; i < StripCount; i++) {
        *pkt++ = DmaCnt | StripQwords;
        *pkt++ = 0;
        *pkt++ = VifFlusha;
        *pkt++ = VifDirect | StripQwords;
        GifTag *tag = reinterpret_cast<GifTag *>(pkt);
        tag->control = StripTag;
        tag->registers = StripRegisters;
        pkt = reinterpret_cast<unsigned int *>(tag + 1);
        for (j = 0; j < StripRows; j++) {
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = alpha[i][j];
            *pkt++ = uv[i][j].u << 4;
            *pkt++ = uv[i][j].v << 4;
            *pkt++ = 0;
            *pkt++ = 0;
            *pkt++ = (unsigned int)xy[i][j].x << 4;
            *pkt++ = ((unsigned int)xy[i][j].y << 4) - _nHalfOffset;
            *pkt++ = z;
            *pkt++ = 0;
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = alpha[i + 1][j];
            pkt[0] = uv[i + 1][j].u << 4;
            pkt[1] = uv[i + 1][j].v << 4;
            pkt += 2;
            pkt[0] = 0;
            pkt[1] = 0;
            pkt += 2;
            pkt[0] = (unsigned int)xy[i + 1][j].x << 4;
            pkt += 1;
            *pkt++ = ((unsigned int)xy[i + 1][j].y << 4) - _nHalfOffset;
            pkt[0] = z;
            pkt += 1;
            pkt += 1;
            pkt[-1] = 0;
        }
    }
    return pkt;
}
