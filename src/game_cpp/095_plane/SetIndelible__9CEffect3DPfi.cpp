#include "095_plane.h"

void CEffect3D::SetIndelible(float *pos, int flag)
{
    SIndelible *p;

    if (m_nIndelibleNum < 20) {
        p = &m_Indelible[m_nIndelibleNum];
        sceVu0CopyVector(p->pos, pos);
        if (!flag) {
            p->timer = 0;
            p->size = 4.0f;
            p->param = 0.0f;
            m_IndelibleFlag[m_nIndelibleNum] = 0;
        }
        m_nIndelibleNum++;
    }
}
