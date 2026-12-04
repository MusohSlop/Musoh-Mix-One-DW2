/* ModelObj.cpp: decode compact, full and matrix animation keys. */
#include "177_ModelObj.h"
extern "C" {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
void *memcpy(void *, const void *, unsigned);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memset(void *, int, __SIZE_TYPE__);
#else
void *memset(void *, int, unsigned);
#endif
void RotateX__7CMatrixf(CMatrix *, float);
void RotateY__7CMatrixf(CMatrix *, float);
void RotateZ__7CMatrixf(CMatrix *, float);
float (*__opRA3_A3_f__7CMatrix(CMatrix *))[4];
void sceVu0CopyMatrix(float (*)[4], float (*)[4]);
void Trace__FPCce(const char *, ...);
}
struct SFrameKey {
    float values[3];
    short node, type;
    float rotate[4];
    float translate[4];
};

void CBaseModelObj::SetCurrentFrameNoCalc(CMotionData::SFrameHeader *frame)
{
    unsigned int i=0;
    SFrameKey *key = (SFrameKey *)(frame+1);
    SMatrixSet *set = matrices[current];
    for (; i<frame->count; i++) {
        CMatrix *matrix = &set[key->node].local;
        SBaseMatrix *saved = &base[key->node];
        switch (key->type) {
        case 0: {
            float x=key->values[0], y=key->values[1], z=key->values[2];
            memset(matrix,0,sizeof(*matrix));
            matrix->m[0][0]=x;matrix->m[1][1]=y;matrix->m[2][2]=z;matrix->m[3][3]=1;
            RotateX__7CMatrixf(matrix,key->rotate[0]);
            RotateY__7CMatrixf(matrix,key->rotate[1]);
            RotateZ__7CMatrixf(matrix,key->rotate[2]);
            matrix->m[3][0]=key->translate[0];
            matrix->m[3][1]=key->translate[1];
            matrix->m[3][2]=key->translate[2];
            sceVu0CopyMatrix(saved->matrix.m,__opRA3_A3_f__7CMatrix(matrix));
            saved->scale[0]=key->values[0];saved->scale[1]=key->values[1];saved->scale[2]=key->values[2];
            key++;
            break;
        }
        case 1: {
            float x=saved->scale[0], y=saved->scale[1], z=saved->scale[2];
            memset(matrix,0,sizeof(*matrix));
            matrix->m[0][0]=x;matrix->m[1][1]=y;matrix->m[2][2]=z;matrix->m[3][3]=1;
            RotateX__7CMatrixf(matrix,key->values[0]);
            RotateY__7CMatrixf(matrix,key->values[1]);
            RotateZ__7CMatrixf(matrix,key->values[2]);
            key=(SFrameKey *)((char *)key+16);
            memcpy(matrix->m[3],saved->matrix.m[3],16);
            sceVu0CopyMatrix(saved->matrix.m,__opRA3_A3_f__7CMatrix(matrix));
            break;
        }
        case 2: {
            CMatrix temporary;
            sceVu0CopyMatrix(temporary.m,(float (*)[4])((char *)key+16));
            key=(SFrameKey *)((char *)key+80);
            sceVu0CopyMatrix(matrix->m,__opRA3_A3_f__7CMatrix(&temporary));
            sceVu0CopyMatrix(saved->matrix.m,__opRA3_A3_f__7CMatrix(matrix));
            break;
        }
        case 8: {
            float x=key->values[0], y=key->values[1], z=key->values[2];
            memset(matrix,0,sizeof(*matrix));
            matrix->m[0][0]=x;matrix->m[1][1]=y;matrix->m[2][2]=z;matrix->m[3][3]=1;
            RotateX__7CMatrixf(matrix,key->rotate[0]);
            RotateY__7CMatrixf(matrix,key->rotate[1]);
            RotateZ__7CMatrixf(matrix,key->rotate[2]);
            unsigned short node=key->node;
            SSkeletonObj *skeleton=GetModel()->GetSkeleton(node);
            matrix->m[3][0]=key->translate[0];
            matrix->m[3][1]=key->translate[1] * skeleton->node->translate[1];
            matrix->m[3][2]=key->translate[2];
            sceVu0CopyMatrix(saved->matrix.m,__opRA3_A3_f__7CMatrix(matrix));
            saved->scale[0]=key->values[0];saved->scale[1]=key->values[1];saved->scale[2]=key->values[2];
            key++;
            break;
        }
        default:
            Trace__FPCce("Cannot Support Type %d\n",key->type);
            break;
        }
    }
}
