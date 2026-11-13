#include "098_feffect.h"

void CEffect2D::SetFrameBuffEffectInfo(unsigned char no, unsigned char type, int param)
{
    m_aFBType[no] = type;
    m_aFBParam[no] = param;
}
