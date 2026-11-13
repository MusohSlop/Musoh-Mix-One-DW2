#include "095_plane.h"

void CEffect3D::UpdateIndelible()
{
    int i;
    SIndelible *p = m_Indelible;

    for (i = 0; i < m_nIndelibleNum; i++, p++) {
        if (!m_IndelibleFlag[i]) {
            if (p->timer < 31)
                p->timer++;
            else
                p->timer = 0;
        }
    }
}
