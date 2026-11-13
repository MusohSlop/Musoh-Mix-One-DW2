/* ClothObj.cpp: CClothData::GetCurrentFixedVertex — skin the fixed cloth vertices with the
   model's joint matrices. Weight data: per block a 4x4 offset matrix, the joint, the vertex
   count and {index, weight} pairs, padded to 16 bytes. */
#include "141_ClothObj.h"

bool CClothData::GetCurrentFixedVertex(const CBaseModelObj &model, CVector3N &pos, CVector3N &normal, bool local) const
{
    if (!m_blockCount)
        return false;
    CMatrix inv;
    if (local) {
        sceVu0CopyMatrix(inv.m, model.JointMatrix(m_rootJoint));
        inv.Inverse();
    }
    const int *p = m_weights;
    const int *offset = p;
    CMatrix m;
    p += 16;
    if (p[0] == m_rootJoint) {
        if (local)
            m.Unit();
        else
            m = model.JointMatrix(p[0]);
    } else {
        sceVu0MulMatrix(m.m, model.JointMatrix(p[0]).m, (float (*)[4])offset);
        if (local)
            m *= inv;
    }
    if (m_blockCount == 1) {
        for (unsigned int i = 0; i < m_count; i++) {
            if (FixedPosition(i))
                sceVu0ApplyMatrix(pos[i].v, m.m, m_basePos[i].v);
            if (FixedNormal(i))
                sceVu0ApplyMatrix(normal[i].v, m.m, m_baseNormal[i].v);
        }
        return true;
    }
    unsigned int n = p[1];
    p += 2;
    for (unsigned int k = 0; k < n; k++) {
        unsigned int idx = p[0];
        float w = *(const float *)&p[1];
        p += 2;
        if (FixedPosition(idx)) {
            sceVu0ApplyMatrix(pos[idx].v, m.m, m_basePos[idx].v);
            pos[idx] *= w;
        }
        if (FixedNormal(idx)) {
            sceVu0ApplyMatrix(normal[idx].v, m.m, m_baseNormal[idx].v);
            normal[idx] *= w;
        }
    }
    if (n % 2 == 0)
        p += 2;
    CVector tmp;
    for (unsigned int j = 1; j < m_blockCount; j++) {
        const int *base = p;
        p += 16;
        if (p[0] == m_rootJoint) {
            if (local)
                m.Unit();
            else
                m = model.JointMatrix(p[0]);
        } else {
            sceVu0MulMatrix(m.m, model.JointMatrix(p[0]).m, (float (*)[4])base);
            if (local)
                m *= inv;
        }
        n = p[1];
        p += 2;
        for (unsigned int k = 0; k < n; k++) {
            unsigned int idx = p[0];
            float w = *(const float *)&p[1];
            p += 2;
            if (FixedPosition(idx)) {
                sceVu0ApplyMatrix(tmp.v, m.m, m_basePos[idx].v);
                tmp *= w;
                pos[idx] += tmp;
            }
            if (FixedNormal(idx)) {
                sceVu0ApplyMatrix(tmp.v, m.m, m_baseNormal[idx].v);
                tmp *= w;
                normal[idx] += tmp;
            }
        }
        if (n % 2 == 0)
            p += 2;
    }
    return true;
}
