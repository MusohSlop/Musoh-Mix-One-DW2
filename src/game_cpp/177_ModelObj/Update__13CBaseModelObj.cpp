/* ModelObj.cpp: advance animation and compose the current skeleton matrices. */
#include "177_ModelObj.h"
extern "C" void *memcpy(void *, const void *, unsigned);
extern "C" void sceVu0ScaleVector(float *, const float *, float);
extern "C" void sceVu0MulMatrix(float (*)[4], const float (*)[4], const float (*)[4]);
extern "C" void __aml__7CMatrixRC7CMatrix(CMatrix *, const CMatrix *);

static inline SMatrixSet &MatrixSetAt(SMatrixSet *buffer, unsigned index)
{
    unsigned address = index * sizeof(SMatrixSet) + reinterpret_cast<unsigned>(buffer);
    return *reinterpret_cast<SMatrixSet *>(address);
}

void CBaseModelObj::Update()
{
    if (activeFlag) {
        current ^= 1;
        if (motion.data) {
            SetPrevMatrix();
            SetCurrentFrame(motion.data->header->frames[motion.current]);
        } else {
            SetBaseFrame();
        }
        CMatrix &world = currentWorld[current];
        memcpy(world.m, root.m, 12 * sizeof(float));
        sceVu0ScaleVector(world.m[3], position, 1.0f / scale);
        if (parent) {
            int index = parentIndex;
            __aml__7CMatrixRC7CMatrix(&world, &parent->matrices[parent->current][index].world);
        }
        for (int i=0; i<model->GetNodeCount(); i++) {
            SMatrixSet &set = MatrixSetAt(matrices[current], i);
            sceVu0MulMatrix(set.world.m, world.m, set.local.m);
            SSkeletonObj *skeleton = model->GetSkeleton(i);
            if (skeleton->node->base != 0xffff)
                sceVu0MulMatrix(MatrixSetAt(matrices[current], i).related.m,
                                matrices[current][skeleton->node->base].local.m,
                                skeleton->inverse.m);
        }
        if (++motion.current > motion.last)
            motion.current = motion.first;
    }
}
