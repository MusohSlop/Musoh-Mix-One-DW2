/* CCollisionObject::vu0LoadMatrix(): load the current/previous matrix pairs into VF10..VF28. */
#include "ee_macros.h"

typedef float CMatrix44[4][4] __attribute__((aligned(16)));

class CCollisionObject {
public:
    CMatrix44 m_local[2];       /* 0x000 */
    char m_pad080[0x80];
    CMatrix44 m_world[2];       /* 0x100 */
    CMatrix44 m_inverse[2];     /* 0x180 */
    char m_pad200[0x44];
    int m_current;              /* 0x244 */
    void vu0LoadMatrix();
};

void CCollisionObject::vu0LoadMatrix()
{
    int cur = m_current;
    int prev = cur ^ 1;
    EE_VU0_LOAD_MATRIX_BLOCK19(&m_inverse[cur][0][0], &m_world[cur][0][0], &m_inverse[prev][0][0],
                               &m_world[prev][0][0], &m_local[cur][0][0]);
}
