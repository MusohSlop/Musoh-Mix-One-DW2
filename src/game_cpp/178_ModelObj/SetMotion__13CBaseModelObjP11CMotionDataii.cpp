#include "engine/ModelObj.h"

/* FAKEMATCH: union view puts the loop-test header load in alias set 0, so under strict
   aliasing it stays below the motion-state and node scale stores as in the original. */
union ModelView { CModelData data; };

void CBaseModelObj::SetMotion(CMotionData *motion, int start, int flag)
{
    int i;
    SNodeMatrix *node;

    SMotionState *state = &m_motion;

    state->start = start;
    state->flag = flag;
    m_motion.motion = motion;
    state->frame = start;
    CModelData *current_model = m_pModel;
    /* FAKEMATCH: header read through the alias-set-0 union view (see ModelView). */
    for (i = 0; i < ((ModelView *)current_model)->data.header->node_count; i++) {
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
