/* ModelObj.cpp: advance animation and compose the current skeleton matrices. */
#include "177_ModelObj.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern "C" void *memcpy(void *, const void *, unsigned);
#endif
extern "C" void sceVu0ScaleVector(float *, const float *, float);
extern "C" void sceVu0MulMatrix(float (*)[4], const float (*)[4], const float (*)[4]);
extern "C" void __aml__7CMatrixRC7CMatrix(CMatrix *, const CMatrix *);

static inline CMatrix &MatrixAt(SMatrixSet *buffer, unsigned index, unsigned which)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __UINTPTR_TYPE__ address = index * sizeof(SMatrixSet) + reinterpret_cast<__UINTPTR_TYPE__>(buffer);
#else
    unsigned address = index * sizeof(SMatrixSet) + reinterpret_cast<unsigned>(buffer);
#endif
    address += which * sizeof(CMatrix);
    return *reinterpret_cast<CMatrix *>(address);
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
            sceVu0MulMatrix(MatrixAt(matrices[current], i, 2).m, world.m, MatrixAt(matrices[current], i, 0).m);
            SSkeletonObj *skeleton = model->GetSkeleton(i);
            if (skeleton->node->base != 0xffff)
                sceVu0MulMatrix(MatrixAt(matrices[current], i, 1).m,
                                matrices[current][skeleton->node->base].local.m,
                                skeleton->inverse.m);
        }
        if (++motion.current > motion.last)
            motion.current = motion.first;
    }
}
