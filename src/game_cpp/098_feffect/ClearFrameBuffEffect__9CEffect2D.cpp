#include "098_feffect.h"

void CEffect2D::ClearFrameBuffEffect()
{
    int i, j;

    for (i = 0; i < 4; i++) {
        m_aFBType[i] = 0;
        m_aFBParam[i] = 0;
    }
    m_nFrame = 0;
    m_Flash = 0;
    m_LoadColor[0] = 128;
    m_LoadColor[1] = 128;
    m_LoadColor[2] = 128;
    m_LoadColor[3] = 128;
    m_Color2[0] = 255;
    m_Color2[1] = 255;
    m_Color2[2] = 255;
    m_nScaleNum = 1;
    ClearFade();
    for (i = 0; i < CEFFECT2D_DEFOCUS_ROWS; i++) {
        for (j = 0; j < 17; j++)
            m_aDefocus[i][j] = rand() % 8;
    }
}
