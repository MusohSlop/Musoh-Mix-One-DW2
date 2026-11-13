#include "095_plane.h"

void CEffect3D::CreateSun(float *pos)
{
    sceVu0CopyVector(m_SunPos, pos);
    m_fSunSize = 20.0f;
    m_SunColor[0] = 128;
    m_SunColor[1] = 96;
    m_SunColor[2] = 0;
    m_SunColor[3] = 64;
    m_nLenzNum = 0;
    m_nSunDisp = 1;
}
