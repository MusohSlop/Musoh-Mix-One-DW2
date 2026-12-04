/* ModelObj.cpp: allocate envelope matrices and fix full-envelope vertex references. */
#include "177_ModelObj.h"
extern "C" {
float (*__opRA3_A3_f__7CMatrix(CMatrix *))[4];
void sceVu0CopyMatrix(float (*)[4], float (*)[4]);
void sceVu0MulMatrix(float (*)[4], const float (*)[4], const float (*)[4]);
void Inverse__7CMatrix(CMatrix *);
void Trace__FPCce(const char *, ...);
}

namespace {
struct SEnvelopeNode {
    SNodeData header;
    unsigned char padding[64 - sizeof(SNodeData)];
    SBlendVertex vertices[0];
};

struct SEnvelopePacketHeader {
    unsigned int command;
    unsigned int count : 15;
    unsigned int control : 17;
    unsigned int stream_header[4];
};

// The loader replaces each file index with a pointer to the blended vertex.
union SEnvelopeVertexRef {
    unsigned int index;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a reference keeps its 4-byte word in the file's packet: the loader stores there the blended
   vertex's offset from the word itself (include/dw2_fileptr.h, DW2_REL32_IN), which reads like the pointer */
    DW2_REL32_IN(SBlendVertex, 0) vertex;
#else
    SBlendVertex *vertex;
#endif
};
}

bool CModelData::InitEnvelope()
{
    if (!skinnedCount) return true;
    if (vertexCount) {
        vertexData=(SBlendVertex *)memalign(16,vertexCount*sizeof(SBlendVertex));
        if (!vertexData) return false;
    }
    if (shapeCount) {
        /* FAKEMATCH: the original is `shapeData = new SShapeData[shapeCount];` from a front end with a
           16-byte array cookie; the 990721 front end uses 8 bytes, so the cookie and the constructor loop
           are written out (as in CLightModelObj::InitEnvelope). */
        int *cookie=(int *)operator new[](shapeCount*sizeof(SShapeData)+16);
        SShapeData *table=(SShapeData *)(cookie+4);
        *cookie=shapeCount;
        {
            SShapeData *e=table;
            int k=shapeCount-1;
            for (;k!=-1;k--) { e->matrices=0; e->node=0; e++; }
        }
        shapeData=table;
        if (!shapeData) return false;
    }
    if (skinnedCount) {
        envelopeData=new SEnvelopeData[skinnedCount];
        if (!envelopeData) return false;
    }
    SShapeData *shape=shapeData;
    SEnvelopeData *envelope=envelopeData;
    SBlendVertex *vertices=vertexData;
    for (int i=0;i<header->node_count;i++) {
        SSkeletonObj *object=GetSkeleton(i);
        SNodeData *node=object->node;
        if (node->vertices*node->shapes) {
            SBlendVertex *p;
            p=((SEnvelopeNode *)node)->vertices;
            envelope->source=p;
            envelope->node=i;
            object->envelope=envelope;
            p=vertices;
            envelope->output=p;
            vertices+=node->vertices;
            envelope++;
        }
        if (object->node->targets) {
            int count=object->node->targets;
            shape->node=i;
            object->shape=shape;
            CMatrix *matrices=new CMatrix[count];
            CMatrix *matrix=matrices;
            for (int j=count-1;j!=-1;j--,matrix++) Unit__7CMatrix(matrix);
            shape->matrices=matrices;
            if (!matrices) return false;
            STargetData *target=(STargetData *)object->targets;
            CMatrix inverse;
            int j=0;
            sceVu0CopyMatrix(inverse.m,__opRA3_A3_f__7CMatrix(&object->matrix));
            SShapeData *next=shape+1;
            Inverse__7CMatrix(&inverse);
            if (object->node->targets > 0) do {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                sceVu0MulMatrix(((CMatrix *)((__UINTPTR_TYPE__)(j<<6)+(__UINTPTR_TYPE__)shape->matrices))->m,inverse.m,GetSkeleton(target->node)->matrix.m);
#else
                sceVu0MulMatrix(((CMatrix *)((unsigned)(j<<6)+(unsigned)shape->matrices))->m,inverse.m,GetSkeleton(target->node)->matrix.m);
#endif
                Trace__FPCce("Skeleton[%d] Target %d\n",i,target->node);
                target=(STargetData *)((char *)target+(target->count+1)*sizeof(STargetData));
            } while (++j<object->node->targets);
            shape=next;
        }
    }
    SModelHeader *model=header;
    envelopeCount=0;
    SPrimData *prim=prims;
    for (unsigned int i=0;i<(unsigned int)model->prim_count;) {
        SPrimData *nextPrim=prim+1;
        unsigned int nextIndex=i+1;
        if ((prim->state.fields.flags>>3)&1) goto process_envelope;
        goto next_primitive;
process_envelope:
        {
            /* FAKEMATCH: the original reads the node index with the alias set of unsigned short, so the
               envelopeCount store does not wait for it; read through SPrimData's state union (alias set 0)
               the load gets an anti dependence on that store and sched1 issues it before the packet load. */
            int node=((unsigned short *)&prim->state)[1];
            envelopeCount++;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
            /* PC (64-bit): the packet word converts to its pointer first (include/177_ModelObj.h) */
            UI80 *pk=(UI80 *)(unsigned int *)prim->packet;
            int count=((SEnvelopePacketHeader *)(unsigned int *)prim->packet)->count;
#else
            UI80 *pk=(UI80 *)prim->packet;
            int count=((SEnvelopePacketHeader *)prim->packet)->count;
#endif
            // Written in place: the first quadword count keeps its own +3 rounding (no cse fold to +13).
            int words=count*2;
            words+=count;
            words+=10;
            pk=pk+words/4;
            SEnvelopeVertexRef *refs=(SEnvelopeVertexRef *)pk;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            SSkeletonObj *sk=(SSkeletonObj *)((__INTPTR_TYPE__)skeleton+(__INTPTR_TYPE__)(node*sizeof(SSkeletonObj)));
#else
            SSkeletonObj *sk=(SSkeletonObj *)((int)skeleton+(int)(node*sizeof(SSkeletonObj)));
#endif
            SEnvelopeData *envelope=sk->envelope;
            if (count) {
                SBlendVertex *vertices=envelope->output;
                for (int j=count;j!=0;j--,refs++) refs->vertex=vertices+refs->index;
            }
            prim->qwc=(count*3+10)/4;
        }
next_primitive:
        model=header;
        i=nextIndex;
        prim=nextPrim;
    }
    return true;
}
