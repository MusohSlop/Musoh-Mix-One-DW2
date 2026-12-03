/* ModelObj.cpp: append textured primitive runs and their optional envelope streams. */
#include "177_ModelObj.h"

enum {
    DMA_REF = 0x40000000,
    QWORD_BYTES = 16,
    MATRIX_QWORDS = sizeof(CMatrix) / QWORD_BYTES,
    SKINNED_NODE_MATRICES = 2
};

static inline SMatrixSet *MatrixSetAt(SMatrixSet *buffer, unsigned index)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __UINTPTR_TYPE__ address = index * sizeof(SMatrixSet) + reinterpret_cast<__UINTPTR_TYPE__>(buffer);
#else
    unsigned address = index * sizeof(SMatrixSet) + reinterpret_cast<unsigned>(buffer);
#endif
    return reinterpret_cast<SMatrixSet *>(address);
}

unsigned int *CModelObj::AddChunk(unsigned int *p, CModelData::SPrimData *prim,
                                      int count, CTextureManager *textures)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {
        /* PC: the fog word (qw 19), each batch's state and the batch as scene jobs (include/177_ModelObj.h) */
        if (model->useFog)
            p = dw2_scene_word(p, 0x13, fog);
        int texture = -1, repeats = 0;
        unsigned int key = 0xffffffff;
        for (int remaining = count; remaining != 0; remaining--, prim++) {
            if (prim->texture != texture) {
                texture = prim->texture;
                p = textures->AddChunk(p, texture, 0);
            }
            if (prim->state.key != key) { key = prim->state.key; repeats = 0; } else repeats++;
            SMatrixSet *set = MatrixSetAt(matrices[current], prim->state.fields.node);
            switch (prim->state.fields.flags) {
            case 2:
                if (repeats < 2)
                    p = PcBatchState(p, 1, set, 8, (char *)this + sizeof(CBaseObj) + current * sizeof(currentWorld[0]));
                p = dw2_scene_batch(p, prim->packet, prim->qwc);
                break;
            case 8:
                if (repeats < 2)
                    p = PcBatchState(p, 0, &set->world, 4, 0);
                p = dw2_scene_batch(p, prim->packet, prim->qwc);
                p = dw2_scene_batch(p, envelope->packets[current], envelope->qwc);
                envelope++;
                break;
            default:
                if (repeats < 2)
                    p = PcBatchState(p, 0, &set->world, 4, 0);
                p = dw2_scene_batch(p, prim->packet, prim->qwc);
                break;
            }
        }
        return p;
    }
    return p;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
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
        if (prim->state.key!=key) {key=prim->state.key;repeats=0;} else repeats++;
        switch (prim->state.fields.flags) {
        case 2:
            if (repeats<2) {
                p[0]=0x10000000;
                p[1]=0;p+=2;
                const unsigned short *nodeField=&prim->state.fields.node;
                unsigned short node=*nodeField;
                *p++=0x60018111;*p++=1;
                SMatrixSet *matrix=MatrixSetAt(matrices[current], node);
                p[0] = DMA_REF | (SKINNED_NODE_MATRICES * MATRIX_QWORDS);
                p[1]=(unsigned int)matrix;p+=2;
                *p++=0;*p++=0x6c088112;
                // The world matrix bank begins immediately after the base object.
                const unsigned int bankOffset = current * sizeof(currentWorld[0]);
                const unsigned int bankOrigin = bankOffset + reinterpret_cast<unsigned int>(this);
                const unsigned int worldAddress = bankOrigin + sizeof(CBaseObj);
                p[0] = DMA_REF | MATRIX_QWORDS;
                p[1] = worldAddress;
                p += 2;
                *p++=0;*p++=0x6c04811a;
            }
            p[0] = prim->qwc | DMA_REF;
            p[1] = (unsigned int)prim->packet;
            p[2]=0;p[3]=0;p+=4;
            break;
        case 8:
            if (repeats<2) {
                p[0]=0x10000000;
                p[1]=0;p+=2;
                unsigned short node=prim->state.fields.node;
                *p++=0x60018111;*p++=0;
                CMatrix *matrix=&MatrixSetAt(matrices[current], node)->world;
                p[0] = DMA_REF | MATRIX_QWORDS;
                p[1] = (unsigned int)matrix;
                p += 2;
                *p++=0;*p++=0x6c048112;
            }
            {
                unsigned int qwc=prim->qwc;
                unsigned int *data=prim->packet;
                p[1] = (unsigned int)data;
                p[0] = qwc | DMA_REF;
                p[2]=0;p[3]=0;p+=4;
                CEnvelopePrim *env=envelope;
                unsigned int envelopeQwc=env->qwc;
                unsigned int *envelopeData=env->packets[current];
                p[0] = envelopeQwc | DMA_REF;
                p[1] = (unsigned int)envelopeData;
                p[2] = 0;
                p[3] = 0;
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
                p[0] = DMA_REF | MATRIX_QWORDS;
                p[1] = (unsigned int)matrix;
                p += 2;
                *p++=0;
                /* FAKEMATCH: dead REF store (flow deletes it) puts the REF movable between the
                   0x40000004 and 0x6c048112 movables in loop scan order, so the preheader order matches. */
                p[0]=DMA_REF;*p++=0x6c048112;
            }
            p[0] = prim->qwc | DMA_REF;
            p[1] = (unsigned int)prim->packet;
            p[2]=0;p[3]=0;p+=4;
            break;
        }
    }
    return p;
#endif
}
