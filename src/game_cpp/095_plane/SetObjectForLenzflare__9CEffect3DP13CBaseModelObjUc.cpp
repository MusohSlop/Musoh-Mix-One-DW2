#include "095_plane.h"

void CEffect3D::SetObjectForLenzflare(CBaseModelObj *obj, unsigned char flag)
{
    if (m_nLenzNum < 10) {
        m_pLenzObj[m_nLenzNum] = obj;
        m_LenzFlag[m_nLenzNum++] = flag;
    }
}
