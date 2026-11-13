#include "engine/ModelObj.h"

void CBaseModelObj::SetMotion(CMotionData *motion, int start, int flag)
{
    int i;
    SNodeMatrix *node;

    SMotionState *state = &m_motion;

    state->start = start;
    state->flag = flag;
    state->frame = start;
    m_motion.motion = motion;
    for (i = 0; i < m_pModel->header->node_count; i++) {
        CMatrix *matrix = &m_pNodeMatrix[i].matrix;
        SNodePose *pose = m_pModel->nodes[i].pose;

        matrix->Scale(pose->scale.x, pose->scale.y, pose->scale.z);
        matrix->RotateX(pose->rot.x);
        matrix->RotateY(pose->rot.y);
        matrix->RotateZ(pose->rot.z);
        matrix->Translate(CVector(pose->trans.x, pose->trans.y, pose->trans.z));
        node = &m_pNodeMatrix[i];
        node->scale[0] = pose->scale.x;
        node->scale[1] = pose->scale.y;
        node->scale[2] = pose->scale.z;
    }
}
