/* ModelObj.cpp: append shared matrices and DMA references for a primitive run. */
#include "177_ModelObj.h"

enum {
    QWORD_BYTES = 16,
    MATRIX_QWORDS = sizeof(CMatrix) / QWORD_BYTES,
    SKINNED_NODE_MATRICES = 2,
    DMA_CNT = 0x10000000,
    DMA_REF = 0x40000000,
    VIF_FLUSH = 0x11000000,
    VIF_UNPACK_S32_ONE = 0x60010000,
    VIF_UNPACK_V4_32 = 0x6c000000,
    VIF_TOPS = 0x8000,
    VU_FOG = 0x13,
    VU_VERTEX_MODE = 0x111,
    VU_NODE_MATRIX = 0x112,
    VU_WORLD_MATRIX = 0x11a
};

#define MATRIX_UNPACK(qwords, address) \
    (VIF_UNPACK_V4_32 | ((qwords) << 16) | VIF_TOPS | (address))

static inline SMatrixSet *MatrixSetAt(SMatrixSet *buffer, unsigned index)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __UINTPTR_TYPE__ address = index * sizeof(SMatrixSet) + reinterpret_cast<__UINTPTR_TYPE__>(buffer);
#else
    unsigned address = index * sizeof(SMatrixSet) + reinterpret_cast<unsigned>(buffer);
#endif
    return reinterpret_cast<SMatrixSet *>(address);
}

unsigned int *CBaseModelObj::AddChunk(unsigned int *p, CModelData::SPrimData *prim,
                                     int count, CTextureManager *)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {
        /* PC: the fog word (qw 19), each batch's state and the batch as scene jobs (include/177_ModelObj.h) */
        if (model->useFog)
            p = dw2_scene_word(p, VU_FOG, fog);
        unsigned int key = 0xffffffff;
        int repeats = 0;
        for (SPrimData *last = prim + count; prim != last; prim++) {
            if (prim->state.key != key) { repeats = 0; key = prim->state.key; } else ++repeats;
            if (repeats < 2) {
                SMatrixSet *set = MatrixSetAt(matrices[current], prim->state.fields.node);
                if ((prim->state.fields.flags >> 1) & 1)
                    p = PcBatchState(p, 1, set, 8, (char *)this + sizeof(CBaseObj) + current * sizeof(currentWorld[0]));
                else
                    p = PcBatchState(p, 0, &set->world, 4, 0);
            }
            p = dw2_scene_batch(p, prim->packet, prim->qwc);
        }
        return p;
    }
    return p;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    if (model->useFog) {
        p[0] = DMA_CNT | 1;
        p[1] = 0;
        p += 2;
        *p++ = VIF_FLUSH;
        *p++ = VIF_UNPACK_S32_ONE | VU_FOG;
        *p++ = fog;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
    }
    SPrimData *end = prim + count;
    unsigned int key = 0xffffffff;
    int repeats = 0;
    for (; prim != end; prim++) {
        const unsigned int state = prim->state.key;
        if (state != key) {
            repeats = 0;
            key = state;
        } else {
            ++repeats;
        }
        if (repeats < 2) {
            unsigned long matrixTag = DMA_REF | MATRIX_QWORDS;
            bool skinned = (prim->state.fields.flags >> 1) & 1;
            if (skinned) {
                p[0] = DMA_CNT;
                p[1] = 0;
                p += 2;
                unsigned short node = prim->state.fields.node;
                *p++ = VIF_UNPACK_S32_ONE | VIF_TOPS | VU_VERTEX_MODE;
                *p++ = 1;
                SMatrixSet *matrix = MatrixSetAt(matrices[current], node);
                p[0] = (unsigned int)matrixTag + MATRIX_QWORDS;
                p[1] = reinterpret_cast<unsigned int>(matrix);
                p += 2;
                *p++ = 0;
                *p++ = MATRIX_UNPACK(MATRIX_QWORDS * SKINNED_NODE_MATRICES, VU_NODE_MATRIX);
                // The world matrix bank begins immediately after the base object.
                const unsigned int bankOffset = current * sizeof(currentWorld[0]);
                const unsigned int bankOrigin = bankOffset + reinterpret_cast<unsigned int>(this);
                const unsigned int worldAddress = bankOrigin + sizeof(CBaseObj);
                p[0] = matrixTag;
                p[1] = worldAddress;
                p += 2;
                *p++ = 0;
                *p++ = MATRIX_UNPACK(MATRIX_QWORDS, VU_WORLD_MATRIX);
            } else {
                p[0] = DMA_CNT;
                p[1] = 0;
                p += 2;
                unsigned short node = prim->state.fields.node;
                *p++ = VIF_UNPACK_S32_ONE | VIF_TOPS | VU_VERTEX_MODE;
                *p++ = 0;
                CMatrix *matrix = &MatrixSetAt(matrices[current], node)->world;
                p[0] = matrixTag;
                p[1] = reinterpret_cast<unsigned int>(matrix);
                p += 2;
                *p++ = 0;
                *p++ = MATRIX_UNPACK(MATRIX_QWORDS, VU_NODE_MATRIX);
            }
        }
        unsigned int primitiveTag = prim->qwc | DMA_REF;
        unsigned int primitiveAddress = reinterpret_cast<unsigned int>(prim->packet);
        p[2] = 0;
        p[0] = primitiveTag;
        p[1] = primitiveAddress;
        p[3] = 0;
        p += 4;
    }
    return p;
#endif
}
