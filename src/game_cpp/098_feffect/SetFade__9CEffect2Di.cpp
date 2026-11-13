#include "098_feffect.h"

void CEffect2D::SetFade(int type)
{
    m_nFadeType = type;
    if (type == 4)
        m_nFade = 255;
    else
        m_nFade = 168;
}
