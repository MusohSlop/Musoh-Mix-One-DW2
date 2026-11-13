#include "098_feffect.h"

void CEffect2D::SetLoadColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    m_LoadColor[0] = r;
    m_LoadColor[1] = g;
    m_LoadColor[2] = b;
    m_LoadColor[3] = a;
}
