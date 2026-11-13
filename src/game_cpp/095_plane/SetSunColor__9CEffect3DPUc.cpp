#include "095_plane.h"

void CEffect3D::SetSunColor(unsigned char *color)
{
    m_SunColor[0] = color[0];
    m_SunColor[1] = color[1];
    m_SunColor[2] = color[2];
    m_SunColor[3] = color[3];
}
