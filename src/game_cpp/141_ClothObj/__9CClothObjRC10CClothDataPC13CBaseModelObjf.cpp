/* ClothObj.cpp: CClothObj(const CClothData &, const CBaseModelObj *, float). */
#include "141_ClothObj.h"

CClothObj::CClothObj(const CClothData &data, const CBaseModelObj *parent, float scale)
    : m_data(&data), m_parent(parent),
      m_pos(data.Count(), CVector()), m_normal(data.Count(), CVector()), m_prev(data.Count(), CVector()),
      m_scale2(scale), m_simulate(true), m_reset(true), m_b80b4(true)
{
    unsigned int i;

    for (i = 0; i < m_data->m_primCount; i++)
        m_prim.Add(new CClothPrim(&m_data->m_tex[i]));
    for (i = 0; i < m_data->m_primCount2; i++)
        m_prim2.Add(new CClothPrim(&m_data->m_tex[i + m_data->m_primCount]));
    for (i = 0; i < m_data->CollisionCount(); i++) {
        CCollisionObject *obj = CCollisionObject::CreateCollisionObject(m_data->m_collision[i]);
        if (obj)
            m_collision.Add(obj);
    }
}
