/* ClothObj.cpp: CClothObj::Update — fixed-vertex velocities, simulation step, packet refresh. */
#include "141_ClothObj.h"

template <class T> static inline void SetBeginOf(CUt::CPtrArray2<T, 4096> &a, T **it)
{
    /* FAKEMATCH: (never & 2) is 0; x stays a copy pseudo of it, and the dead store
       ends the block so combine cannot fold the copy into the m_begin store.  The dead
       store's two loads are block locals in v0/v1 while x is live, so x takes a0 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int never = (__INTPTR_TYPE__)it != 0;
#else
    int never = (int)it != 0;
#endif
    T **x = it + (never & 2);
    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        int never2 = (__INTPTR_TYPE__)it > 0;
#else
        int never2 = (int)it > 0;
#endif
        if (never2 & 2)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            a.m_item[0] = (T *)((__INTPTR_TYPE__)a.m_item[1] + (__INTPTR_TYPE__)a.m_item[2]);
#else
            a.m_item[0] = (T *)((int)a.m_item[1] + (int)a.m_item[2]);
#endif
    }
    a.m_begin = x;
}

template <class T> static inline void SetBeginOfA(CUt::CPtrArray2<T, 4096> &a, T **it)
{
    /* FAKEMATCH: as SetBeginOf; a second dead store ends the block after the m_begin
       store, so sched1 cannot hoist End()'s m_count load above it */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int never = (__INTPTR_TYPE__)it != 0;
#else
    int never = (int)it != 0;
#endif
    T **x = it + (never & 2);
    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        int never2 = (__INTPTR_TYPE__)it > 0;
#else
        int never2 = (int)it > 0;
#endif
        if (never2 & 2)
            a.m_end = 0;
    }
    a.m_begin = x;
    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        int never3 = (__INTPTR_TYPE__)it < 0;
#else
        int never3 = (int)it < 0;
#endif
        if (never3 & 2)
            a.m_end = 0;
    }
}

template <class T> static inline void DeadPre(CUt::CPtrArray2<T, 4096> &a, T **it)
{
    /* FAKEMATCH: a dead store (never0 & 2 is 0) through the spilled m_prim2 base; its
       one reload is deleted with the block but advances reload's round-robin, so the
       next movstr scratches start at a1 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int never0 = (__INTPTR_TYPE__)it < 0;
#else
    int never0 = (int)it < 0;
#endif
    if (never0 & 2)
        a.m_end = 0;
}

#define CLOTH_PACKET_BEGIN_C(prims)                                             \
    for (it = (prims).m_item, SetBeginOfA(prims, it); it != (prims).End(); it++) { \
        CClothPrim *prim = *it;                                                 \
        prim->index = (prim->index + 1) % 2;                                    \
        SClothTex *tex = prim->tex;                                             \
        int n = tex->VertexCount();                                             \
        unsigned int *index = tex->addr + tex->size * 4;

#define CLOTH_PACKET_BEGIN_B(prims)                                             \
    for (DeadPre(prims, it), it = (prims).m_item, SetBeginOf(prims, it); it != (prims).End(); it++) { \
        CClothPrim *prim = *it;                                                 \
        prim->index = (prim->index + 1) % 2;                                    \
        SClothTex *tex = prim->tex;                                             \
        int n = tex->VertexCount();                                             \
        unsigned int *index = tex->addr + tex->size * 4;

#define CLOTH_UPDATE_PACKET_B(prims)                                            \
    CLOTH_PACKET_BEGIN_C(prims)                                                 \
        float *p = (float *)prim->buf[prim->index];                             \
        p++;                                                                    \
        for (int k = 0; k < n; k++) {                                           \
            const CVector &v = GetPosition(index[k]);                           \
            *p++ = v.v[0]; *p++ = v.v[1]; *p++ = v.v[2];                        \
        }                                                                       \
        for (int k = 0; k < n; k++) {                                           \
            const CVector &v = GetNormal(index[k]);                             \
            *p++ = v.v[0]; *p++ = v.v[1]; *p++ = v.v[2];                        \
        }                                                                       \
    CLOTH_PACKET_END

#define FIXP(BEGIN, prims)     BEGIN(prims) \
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
            CLOTH_UPDATE_PACKET_B(m_prim2)
        } else {
            FIXP(CLOTH_PACKET_BEGIN, m_prim)
            FIXP(CLOTH_PACKET_BEGIN_B, m_prim2)
        }
    } else if (!m_frame) {
        CLOTH_UPDATE_PACKET(m_prim)
        CLOTH_UPDATE_PACKET_B(m_prim2)
    }
    m_frame++;
}
