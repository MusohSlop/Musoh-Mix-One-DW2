/* ModelObj.cpp: CBaseModelObj::SetBaseFrame. Layouts in include/177_ModelObj.h (CModelData::header is
   read through the union with the raw block). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void *, int, __SIZE_TYPE__);
#else
extern "C" void *memset(void *, int, unsigned int);
#endif

#include "177_ModelObj.h"

extern int _10CModelData$ROOT_OBJ_ID;
extern "C" void RotateX__7CMatrixf(CMatrix *, float);
extern "C" void RotateY__7CMatrixf(CMatrix *, float);
extern "C" void RotateZ__7CMatrixf(CMatrix *, float);
extern "C" float (*__opRA3_A3_f__7CMatrix(CMatrix *))[4];
extern "C" void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern "C" void sceVu0CopyMatrix(float (*)[4], float (*)[4]);

extern "C" void SetBaseFrame__13CBaseModelObj(CBaseModelObj *self)
{
    for (int i = 0; i < self->GetModel()->GetNodeCount(); i++) {
        SSkeletonObj *obj = self->GetModel()->GetSkeleton(i);
        SNodeData *node = obj->node;
        float sx = node->scale[0], sy = node->scale[1], sz = node->scale[2];
        memset(&obj->matrix, 0, sizeof(CMatrix));
        obj->matrix.m[0][0] = sx;
        obj->matrix.m[1][1] = sy;
        obj->matrix.m[2][2] = sz;
        obj->matrix.m[3][3] = 1.0f;
        RotateX__7CMatrixf(&obj->matrix, node->rotate[0]);
        RotateY__7CMatrixf(&obj->matrix, node->rotate[1]);
        RotateZ__7CMatrixf(&obj->matrix, node->rotate[2]);
        obj->matrix.m[3][0] = node->translate[0];
        obj->matrix.m[3][1] = node->translate[1];
        obj->matrix.m[3][2] = node->translate[2];
    }
    if (!self->model->header->fixed) {
        SMatrixSet *set = self->matrices[self->current];
        for (int i = 0; i < self->GetModel()->GetNodeCount(); i++) {
            SSkeletonObj *obj = self->GetModel()->GetSkeleton(i);
            unsigned short parent = obj->node->parent;
            if (parent != _10CModelData$ROOT_OBJ_ID)
                sceVu0MulMatrix(set[i].local.m, set[parent].local.m, set[i].local.m);
            else
                sceVu0CopyMatrix(set[i].local.m, __opRA3_A3_f__7CMatrix(&obj->matrix));
        }
    }
}
