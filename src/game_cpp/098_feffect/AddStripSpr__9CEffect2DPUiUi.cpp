#include "098_feffect.h"

/* CEffect2D::AddStripSpr: the frame buffer redrawn as 32 strips of a 33x17 vertex grid whose interior
   vertices wobble by m_aDefocus. Rewritten from the asm (wave 6, big3c). */
unsigned int *CEffect2D::AddStripSpr(unsigned int *pkt, unsigned int addr)
{
    unsigned int alpha[33][17];
    unsigned int uv[33][17][2];
    float xy[33][17][2];
    unsigned int z;
    unsigned long long *p;
    int i, j;

    for (i = 0; i < 33; i++) {
        for (j = 0; j < 17; j++) {
            unsigned int a;

            uv[i][j][0] = i * ((int)g_pDisplayInfo->width / 32);
            uv[i][j][1] = j * ((int)g_pDisplayInfo->height / 16);
            if (j == 0 || j == 16 || i == 0 || i == 32) {
                if (i == 0) {
                    xy[i][j][0] = (float)(uv[i][j][0] + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2)) - 2.0f;
                    xy[i][j][1] = (float)(uv[i][j][1] + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2));
                } else {
                    xy[i][j][0] = (float)(uv[i][j][0] + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2));
                    xy[i][j][1] = (float)(uv[i][j][1] + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2));
                }
            } else if (m_aDefocus[i][j] < 4.0f) {
                xy[i][j][0] = (float)(uv[i][j][0] + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2)) + m_aDefocus[i][j];
                xy[i][j][1] = (float)(uv[i][j][1] + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2)) + m_aDefocus[i][j] / 3.0f;
            } else {
                xy[i][j][0] = (float)(uv[i][j][0] + (g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2)) + 8.0f - m_aDefocus[i][j];
                xy[i][j][1] = (float)(uv[i][j][1] + (g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2)) + 2.6666667f - m_aDefocus[i][j] / 3.0f;
            }
            a = j * 30;
            if (a > 128)
                a = 128;
            alpha[i][j] = a;
        }
    }
    for (i = 0; i < 33; i++) {
        for (j = 0; j < 17; j++) {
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
    for (i = 0; i < 32; i++) {
        *pkt++ = 0x10000067;
        *pkt++ = 0;
        *pkt++ = 0x13000000;
        *pkt++ = 0x50000067;
        p = (unsigned long long *)pkt;
        p[0] = 0x30aa400000008022ULL;
        p[1] = 0x431;
        pkt = (unsigned int *)(p + 2);
        for (j = 0; j < 17; j++) {
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = alpha[i][j];
            *pkt++ = uv[i][j][0] << 4;
            *pkt++ = uv[i][j][1] << 4;
            *pkt++ = 0;
            *pkt++ = 0;
            *pkt++ = (unsigned int)xy[i][j][0] << 4;
            *pkt++ = ((unsigned int)xy[i][j][1] << 4) - _nHalfOffset;
            *pkt++ = z;
            *pkt++ = 0;
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = 128;
            *pkt++ = alpha[i + 1][j];
            *pkt++ = uv[i + 1][j][0] << 4;
            *pkt++ = uv[i + 1][j][1] << 4;
            *pkt++ = 0;
            *pkt++ = 0;
            *pkt++ = (unsigned int)xy[i + 1][j][0] << 4;
            *pkt++ = ((unsigned int)xy[i + 1][j][1] << 4) - _nHalfOffset;
            pkt[0] = z;
            pkt[1] = 0;
            pkt += 2;
        }
    }
    return pkt;
}
