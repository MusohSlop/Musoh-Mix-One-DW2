/* ModelObj.cpp: append shared matrices and DMA references for a primitive run. */
#include "177_ModelObj.h"

static inline SMatrixSet *MatrixSetAt(SMatrixSet *buffer, unsigned index)
{
    unsigned address = index * sizeof(SMatrixSet) + reinterpret_cast<unsigned>(buffer);
    return reinterpret_cast<SMatrixSet *>(address);
}

unsigned int *CBaseModelObj::AddChunk(unsigned int *p, CModelData::SPrimData *prim,
                                     int count, CTextureManager *)
{
    if (model->useFog) {
        p[0]=0x10000001;p[1]=0;p+=2;
        *p++=0x11000000;*p++=0x60010013;
        *p++=fog;*p++=0;*p++=0;*p++=0;
    }
    SPrimData *end=prim+count;
    unsigned int key=0xffffffff;
    int repeats=0;
    for (;prim!=end;prim++) {
        repeats++;
        if (prim->state.key!=key) {key=prim->state.key;repeats=0;}
        if (repeats<2) {
            bool skinned=(prim->state.fields.flags>>1)&1;
            p[0]=0x10000000;
            if (skinned) {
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
            } else {
                p[1]=0;p+=2;
                unsigned short node=prim->state.fields.node;
                *p++=0x60018111;*p++=0;
                CMatrix *matrix=&MatrixSetAt(matrices[current], node)->world;
                p[0]=0x40000004;p[1]=(unsigned int)matrix;p+=2;
                *p++=0;*p++=0x6c048112;
            }
        }
        p[0]=prim->qwc|0x40000000;p[1]=(unsigned int)prim->packet;
        p[2]=0;p[3]=0;p+=4;
    }
    return p;
}
