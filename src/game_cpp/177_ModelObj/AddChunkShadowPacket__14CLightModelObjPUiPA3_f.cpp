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

unsigned int *CLightModelObj::AddChunkShadowPacket(unsigned int *p, float (*projection)[4])
{
    SPrimData *end;
    int repeats=0;
    unsigned int key=0xffffffff;
    SPrimData *prim=model->prims+model->header->color_offset;
    CEnvelopePrim *env=envPrimTable;
    end=prim+model->GetPrimCount();
    for (;prim!=end;prim++) {
        repeats++;
        if (prim->state.key!=key) {key=prim->state.key;repeats=0;}
        switch (prim->state.fields.flags) {
        case 2:
            if (repeats<2) {
                p[0]=0x10000000;p[1]=0;p+=2;
                *p++=0x60018111;
                unsigned short node=prim->state.fields.node;
                *p++=1;
                const CMatrix *local=&GetMatrix(node)->local;
                p[0]=JointMatricesRef;p[1]=(unsigned int)local;p+=2;
                *p++=0;*p++=UnpackJointMatrices;
                p[0]=MatrixCnt;p[1]=0;p+=2;
                *p++=0;*p++=UnpackProjectedRoot;
                CMatrix *out=(CMatrix *)p;p=(unsigned int *)(out+1);
                sceVu0MulMatrix(out->m,projection,currentWorld[current].m);
            }
            break;
        case 8:
            if (repeats<2) {
                unsigned short node=prim->state.fields.node;
                p[0]=0x10000000;p[1]=0;p+=2;
                *p++=0x60018111;*p++=0;
                p[0]=MatrixCnt;p[1]=0;p+=2;
                *p++=0;*p++=UnpackWorldMatrix;
                CMatrix *out=(CMatrix *)p;p=(unsigned int *)(out+1);
                sceVu0MulMatrix(out->m,projection,GetMatrix(node)->world.m);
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
                unsigned short node=prim->state.fields.node;
                p[0]=0x10000000;p[1]=0;p+=2;
                *p++=0x60018111;*p++=0;
                p[0]=MatrixCnt;p[1]=0;p+=2;
                *p++=0;*p++=UnpackWorldMatrix;
                CMatrix *out=(CMatrix *)p;p=(unsigned int *)(out+1);
                sceVu0MulMatrix(out->m,projection,GetMatrix(node)->world.m);
            }
            break;
        }
        p[0]=prim->qwc|0x40000000;p[1]=(unsigned int)prim->packet;
        p[2]=0;p[3]=0;p+=4;
    }
    return p;
}
