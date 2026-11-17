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
    SBlendVertex *vertex;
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
        shapeData=new SShapeData[shapeCount];
        if (!shapeData) return false;
    }
    if (skinnedCount) {
        envelopeData=new SEnvelopeData[skinnedCount];
        if (!envelopeData) return false;
    }
    SShapeData *shape=shapeData;
    SEnvelopeData *envelope=envelopeData;
    SBlendVertex *vertices=vertexData;
    SModelHeader *model;
    for (int i=0;i<(model=header)->node_count;i++) {
        SSkeletonObj *object=GetSkeleton(i);
        SNodeData *node=object->node;
        if (node->vertices*node->shapes) {
            envelope->node=i;
            envelope->source=((SEnvelopeNode *)node)->vertices;
            object->envelope=envelope;
            envelope->output=vertices;
            envelope++;
            vertices+=node->vertices;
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
            sceVu0CopyMatrix(inverse.m,__opRA3_A3_f__7CMatrix(&object->matrix));
            SShapeData *next=shape+1;
            Inverse__7CMatrix(&inverse);
            for (int j=0;j<object->node->targets;j++) {
                sceVu0MulMatrix(shape->matrices[j].m,inverse.m,GetSkeleton(target->node)->matrix.m);
                Trace__FPCce("Skeleton[%d] Target %d\n",i,target->node);
                target=(STargetData *)((char *)target+(target->count+1)*sizeof(STargetData));
            }
            shape=next;
        }
    }
    envelopeCount=0;
    SPrimData *prim=prims;
    for (unsigned int i=0;i<(unsigned int)model->prim_count;) {
        unsigned int nextIndex=i+1;
        SPrimData *nextPrim=prim+1;
        if ((prim->state.fields.flags>>3)&1) goto process_envelope;
        goto next_primitive;
process_envelope:
        {
            envelopeCount++;
            SEnvelopeData *envelope=GetSkeleton(prim->state.fields.node)->envelope;
            int count=((const SEnvelopePacketHeader *)prim->packet)->count;
            SEnvelopeVertexRef *refs=(SEnvelopeVertexRef *)((UI80 *)prim->packet+(count*3+10)/4);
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
