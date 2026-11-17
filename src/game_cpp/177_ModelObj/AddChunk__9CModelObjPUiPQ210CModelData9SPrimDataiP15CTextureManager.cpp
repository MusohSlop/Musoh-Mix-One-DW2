/* ModelObj.cpp: append textured primitive runs and their optional envelope streams. */
#include "177_ModelObj.h"

static inline SMatrixSet *MatrixSetAt(SMatrixSet *buffer, unsigned index)
{
    unsigned address = index * sizeof(SMatrixSet) + reinterpret_cast<unsigned>(buffer);
    return reinterpret_cast<SMatrixSet *>(address);
}

unsigned int *CModelObj::AddChunk(unsigned int *p, CModelData::SPrimData *prim,
                                      int count, CTextureManager *textures)
{
    if (model->useFog) {
        p[0]=0x10000001;p[1]=0;p+=2;
        *p++=0x11000000;*p++=0x60010013;
        *p++=fog;*p++=0;*p++=0;*p++=0;
    }
    int texture=-1;
    int repeats=0;
    unsigned int key=0xffffffff;
    if (count>0) for (int remaining=count;remaining!=0;remaining--,prim++) {
        if (prim->texture!=texture) {
            texture=prim->texture;
            p=textures->AddChunk(p,texture,0);
        }
        repeats++;
        if (prim->state.key!=key) {key=prim->state.key;repeats=0;}
        switch (prim->state.fields.flags) {
        case 2:
            if (repeats<2) {
                p[0]=0x10000000;
                p[1]=0;p+=2;
                unsigned short node=prim->state.fields.node;
                *p++=0x60018111;*p++=1;
                SMatrixSet *matrix=MatrixSetAt(matrices[current], node);
                p[0]=0x40000008;p[1]=(unsigned int)matrix;p+=2;
                *p++=0;*p++=0x6c088112;
                unsigned int worldAddress = current * sizeof(currentWorld[0]) +
                                            reinterpret_cast<unsigned int>(currentWorld);
                p[0] = 0x40000004;
                p[1] = worldAddress;
                p += 2;
                *p++=0;*p++=0x6c04811a;
            }
            break;
        case 8:
            if (repeats<2) {
                p[0]=0x10000000;
                p[1]=0;p+=2;
                unsigned short node=prim->state.fields.node;
                *p++=0x60018111;*p++=0;
                CMatrix *matrix=&MatrixSetAt(matrices[current], node)->world;
                p[0]=0x40000004;p[1]=(unsigned int)matrix;p+=2;
                *p++=0;*p++=0x6c048112;
            }
            {
                unsigned int qwc=prim->qwc;
                unsigned int *data=prim->packet;
                p[1]=(unsigned int)data;p[0]=qwc|0x40000000;
                p[2]=0;p[3]=0;p+=4;
                CEnvelopePrim *env=envelope;
                unsigned int envelopeQwc=env->qwc;
                unsigned int *envelopeData=env->packets[current];
                p[0]=envelopeQwc|0x40000000;p[1]=(unsigned int)envelopeData;p[2]=0;p[3]=0;
                envelope++;p+=4;
            }
            continue;
        default:
            if (repeats<2) {
                p[0]=0x10000000;
                p[1]=0;p+=2;
                unsigned short node=prim->state.fields.node;
                *p++=0x60018111;*p++=0;
                CMatrix *matrix=&MatrixSetAt(matrices[current], node)->world;
                p[0]=0x40000004;p[1]=(unsigned int)matrix;p+=2;
                *p++=0;*p++=0x6c048112;
            }
            break;
        }
        p[0]=prim->qwc|0x40000000;p[1]=(unsigned int)prim->packet;
        p[2]=0;p[3]=0;p+=4;
    }
    return p;
}
