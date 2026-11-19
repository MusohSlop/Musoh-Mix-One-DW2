/* ClothObj.cpp: CClothObj::Update — fixed-vertex velocities, simulation step, packet refresh. */
#include "141_ClothObj.h"

#define FIXP(prims)     CLOTH_PACKET_BEGIN(prims) \
        SPacketVertex *p = (SPacketVertex *)prim->buf[prim->index]; \
        p = (SPacketVertex *)((unsigned int *)p + 1); \
        for (int k = 0; k < n; k++) { \
            if (IsVertexFixed(index[k])) \
                p[k] = *(const SPacketVertex *)&GetPosition(index[k]); \
        } \
        p += n; \
        for (int k = 0; k < n; k++) { \
            if (IsNormalFixed(index[k])) \
                p[k] = *(const SPacketVertex *)&GetNormal(index[k]); \
        } \
    CLOTH_PACKET_END

void CClothObj::Update()
{
    if (m_parent && !m_parent->m_active) {
        m_reset = true;
        return;
    }
    if (m_simulate) {
        CClothPrim **it;
        if (m_reset) {
            RecoverInitialState();
            m_reset = false;
        }
        if (!m_parent) {
            CMatrix world;
            unsigned int i;
            GetLocalToWorldMatrix(world);
            CVector tmp;
            for (i = 0; i < m_data->Count(); i++) {
                if (m_data->FixedNormal(i)) {
                    sceVu0ApplyMatrix(tmp.v, world.m, m_data->m_baseNormal[i].v);
                    m_normal[i] = tmp;
                }
                if (m_data->FixedPosition(i)) {
                    sceVu0ApplyMatrix(tmp.v, world.m, m_data->m_basePos[i].v);
                    sceVu0SubVector(m_prev[i].v, tmp.v, m_pos[i].v);
                    m_prev[i] /= m_scale2;
                }
            }
        } else {
            m_data->GetCurrentFixedVertex(*m_parent, m_prev, m_normal, false);
            for (unsigned int i = 0; i < m_data->Count(); i++) {
                if (m_data->FixedPosition(i)) {
                    m_prev[i] -= m_pos[i];
                    m_prev[i] /= m_scale2;
                }
            }
        }
        Simulate(m_scale2);
        CLOTH_UPDATE_PACKET(m_prim)
        CLOTH_UPDATE_PACKET(m_prim2)
        return;
    }
    CClothPrim **it;
    if (m_parent && m_data->IsSkinned()) {
        m_data->GetCurrentFixedVertex(*m_parent, m_pos, m_normal, true);
        if (m_frame < 2) {
            CLOTH_UPDATE_PACKET(m_prim)
            CLOTH_UPDATE_PACKET(m_prim2)
        } else {
            FIXP(m_prim)
            FIXP(m_prim2)
        }
    } else if (!m_frame) {
        CLOTH_UPDATE_PACKET(m_prim)
        CLOTH_UPDATE_PACKET(m_prim2)
    }
    m_frame++;
}
