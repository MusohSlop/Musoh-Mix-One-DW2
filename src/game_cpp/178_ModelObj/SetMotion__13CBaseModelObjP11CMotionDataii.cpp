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
    CModelData *current_model = m_pModel;
    for (i = 0; i < current_model->header->node_count; i++) {
        CMatrix *matrix = &m_pNodeMatrix[i].matrix;
        const CModelNode *nodes = m_pModel->nodes;
        const CModelNode *source = nodes + i;
        const SNodePose *pose = source->pose;

        matrix->Scale(pose->scale.x, pose->scale.y, pose->scale.z);
        matrix->RotateX(pose->rot.x);
        matrix->RotateY(pose->rot.y);
        matrix->RotateZ(pose->rot.z);
        matrix->Translate(CVector(pose->trans.x, pose->trans.y, pose->trans.z));
        node = &m_pNodeMatrix[i];
        CModelData *next_model = m_pModel;
        node->scale[0] = pose->scale.x;
        node->scale[1] = pose->scale.y;
        node->scale[2] = pose->scale.z;
        current_model = next_model;
    }
}
