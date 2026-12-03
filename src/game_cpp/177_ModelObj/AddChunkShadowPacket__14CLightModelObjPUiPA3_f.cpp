/* ModelObj.cpp: emit shadow primitives with the projected matrix inline. */
#include "177_ModelObj.h"
extern "C" void sceVu0MulMatrix(float (*)[4], const float (*)[4], const float (*)[4]);

namespace {
enum {
    MatrixQwc = sizeof(CMatrix) / sizeof(UI80),
    JointMatricesQwc = 2 * MatrixQwc, // Local and related matrices precede the world matrix.
    MatrixCnt = 0x10000000 | MatrixQwc,
    JointMatricesRef = 0x40000000 | JointMatricesQwc,
    UnpackWorldMatrix = 0x6c008112 | (MatrixQwc << 16),
    UnpackJointMatrices = 0x6c008112 | (JointMatricesQwc << 16),
    UnpackProjectedRoot = 0x6c00811a | (MatrixQwc << 16)
};
}

static inline const SMatrixSet *MatrixSetAtOffset(const SMatrixSet *buffer, unsigned int offset)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    return reinterpret_cast<const SMatrixSet *>(offset + reinterpret_cast<__UINTPTR_TYPE__>(buffer));
#else
    return reinterpret_cast<const SMatrixSet *>(offset + reinterpret_cast<unsigned int>(buffer));
#endif
}

unsigned int *CLightModelObj::AddChunkShadowPacket(unsigned int *p, float (*projection)[4])
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {
        /* PC: each batch's state (the projected matrices copied, as they were computed into the packet) and the batch
           as scene jobs (include/177_ModelObj.h) */
        SPrimData *prim = model->prims + model->header->color_offset;
        SPrimData *last = prim + model->GetPrimCount();
        CEnvelopePrim *env = envPrimTable;
        unsigned int key = 0xffffffff;
        int repeats = 0;
        float output[4][4] __attribute__((aligned(16)));
        for (; prim != last; prim++) {
            if (prim->state.key != key) { repeats = 0; key = prim->state.key; } else ++repeats;
            const SMatrixSet *set = MatrixSetAtOffset(matrices[current], prim->state.fields.node * sizeof(SMatrixSet));
            if (repeats < 2) {
                if (prim->state.fields.flags == 2) {
                    const CMatrix *world = reinterpret_cast<const CMatrix *>(
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        current * sizeof(currentWorld[0]) + reinterpret_cast<__UINTPTR_TYPE__>(this) + sizeof(CBaseObj));
#else
                        current * sizeof(currentWorld[0]) + reinterpret_cast<unsigned int>(this) + sizeof(CBaseObj));
#endif
                    sceVu0MulMatrix(output, projection, world->m);
                    p = dw2_scene_mode(p, 1);
                    p = dw2_scene_matrix(p, 274, &set->local, 8, 0);
                    p = dw2_scene_matrix(p, 282, output, 4, 1);
                } else {
                    sceVu0MulMatrix(output, projection, set->world.m);
                    p = dw2_scene_mode(p, 0);
                    p = dw2_scene_matrix(p, 274, output, 4, 1);
                }
            }
            p = dw2_scene_batch(p, prim->packet, prim->qwc);
            if (prim->state.fields.flags == 8) {
                p = dw2_scene_batch(p, env->packets[current], env->qwc);
                env++;
            }
        }
        return p;
    }
    return p;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    SPrimData *end;
    int repeats=0;
    unsigned int key=0xffffffff;
    SPrimData *prim=model->prims+model->header->color_offset;
    CEnvelopePrim *env=envPrimTable;
    end=prim+model->GetPrimCount();
    for (;prim!=end;prim++) {
        const unsigned int state = prim->state.key;
        if (state != key) {
            repeats = 0;
            key = state;
        } else {
            ++repeats;
        }
        switch (prim->state.fields.flags) {
        case 2:
            if (repeats<2) {
                p[0]=0x10000000;
                p[1]=0;
                p+=2;
                *p++=0x60018111;
                *p++=1;
                const unsigned short *nodeField=&prim->state.fields.node;
                unsigned short node=*nodeField;
                unsigned int matrixOffset = node * sizeof(SMatrixSet);
                const SMatrixSet *set = MatrixSetAtOffset(matrices[current], matrixOffset);
                const CMatrix *local = &set->local;
                p[0]=JointMatricesRef;
                p[1]=(unsigned int)local;
                p+=2;
                *p++=0;
                *p++=UnpackJointMatrices;
                p[0]=MatrixCnt;
                p[1]=0;
                p+=2;
                *p++=0;
                *p++=UnpackProjectedRoot;
                const unsigned int bankOffset = current * sizeof(currentWorld[0]);
                const unsigned int bankOrigin = bankOffset + reinterpret_cast<unsigned int>(this);
                float (*output)[4] = reinterpret_cast<float (*)[4]>(p);
                const unsigned int worldAddress = bankOrigin + sizeof(CBaseObj);
                const CMatrix *world = reinterpret_cast<const CMatrix *>(worldAddress);
                sceVu0MulMatrix(output,projection,world->m);
                p += sizeof(CMatrix) / sizeof(*p);
            }
            p[0]=prim->qwc|0x40000000;p[1]=(unsigned int)prim->packet;
            p[2]=0;p[3]=0;p+=4;
            continue;
        case 8:
            if (repeats<2) {
                const unsigned short *nodeField=&prim->state.fields.node;
                unsigned short node=*nodeField;
                unsigned int matrixOffset = node * sizeof(SMatrixSet);
                p[0]=0x10000000;p[1]=0;p+=2;
                *p++=0x60018111;*p++=0;
                p[0]=MatrixCnt;p[1]=0;p+=2;
                *p++=0;*p++=UnpackWorldMatrix;
                float (*output)[4] = reinterpret_cast<float (*)[4]>(p);
                const SMatrixSet *set = MatrixSetAtOffset(matrices[current], matrixOffset);
                sceVu0MulMatrix(output,projection,set->world.m);
                p += sizeof(CMatrix) / sizeof(*p);
            }
            p[0]=prim->qwc|0x40000000;p[1]=(unsigned int)prim->packet;
            p[2]=0;p[3]=0;p+=4;
            {
                unsigned int qwc=env->qwc;
                unsigned int *data=env->packets[current];
                p[0]=qwc|0x40000000;p[1]=(unsigned int)data;p[2]=0;p[3]=0;
                env++;p+=4;
            }
            continue;
        default:
            if (repeats<2) {
                const unsigned short *nodeField=&prim->state.fields.node;
                unsigned short node=*nodeField;
                unsigned int matrixOffset = node * sizeof(SMatrixSet);
                p[0]=0x10000000;p[1]=0;p+=2;
                *p++=0x60018111;*p++=0;
                p[0]=MatrixCnt;p[1]=0;p+=2;
                *p++=0;*p++=UnpackWorldMatrix;
                float (*output)[4] = reinterpret_cast<float (*)[4]>(p);
                const SMatrixSet *set = MatrixSetAtOffset(matrices[current], matrixOffset);
                sceVu0MulMatrix(output,projection,set->world.m);
                p += sizeof(CMatrix) / sizeof(*p);
            }
            break;
        }
        p[0]=prim->qwc|0x40000000;p[1]=(unsigned int)prim->packet;
        p[2]=0;p[3]=0;p+=4;
    }
    return p;
#endif
}
