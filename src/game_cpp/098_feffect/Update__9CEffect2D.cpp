#include "098_feffect.h"

void CEffect2D::Update()
{
    if (m_Flash)
        m_Flash -= 4;
    if (m_nFade > 0) {
        switch (m_nFadeType) {
        case 0:
        case 2:
            m_nFade -= 1;
            break;
        case 1:
        case 3:
            m_nFade -= 2;
            break;
        case 4:
            m_nFade -= 5;
            break;
        }
    }
    m_nFrame++;
}
