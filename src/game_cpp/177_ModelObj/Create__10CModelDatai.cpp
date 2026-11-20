/* ModelObj.cpp: allocate skeleton state and relocate the model's primitive records. */
#include "177_ModelObj.h"
extern "C" void Trace__FPCce(const char *, ...);
static const char traceNewline[] __attribute__((section(".trace_newline")))="\n";

bool CModelData::Create(int textureBase)
{
    int n=0;
    skeleton=new SSkeletonObj[header->node_count];
    if (!skeleton) return false;
    shapeCount=0;skinnedCount=0;vertexCount=0;
    /* q and n are referenced before the loop, so the loop-entry copy of the exit test
       shares their pseudos with the latch (both global: H v0, q v1, n a0). */
    unsigned int q=header->node_offset;
    q<<=4;
    SNodeData *node=(SNodeData *)((char *)header+q);
    for (int i=0;i<(n=GetNodeCount());q=node->qwc,q<<=4,node=(SNodeData *)((char *)node+q)) {
        SSkeletonObj *object=&skeleton[i];
        char *targets=(char *)node+64;
        object->node=node;
        if (node->vertices*node->shapes) {
            targets+=node->vertices*32;
            skinnedCount++;
            vertexCount+=node->vertices;
        }
        if (node->targets) {
            object->targets=targets;
            shapeCount++;
        }
        Trace__FPCce(traceNewline);
        Trace__FPCce("--- Object ID       %d ---\n",i++);
        Trace__FPCce("Parent ID           %d\n",node->parent);
        Trace__FPCce("Skeleton ID         %d\n",node->base);
        Trace__FPCce("Target Envelope Num %d\n",node->targets);
        Trace__FPCce("Shape Num           %d\n",node->shapes);
        Trace__FPCce("Vertex Num          %d\n",node->vertices);
    }
    CalcL2GMatrix();
    prims=(SPrimData *)((char *)header+header->prim_offset*16);
    SPrimData *prim=prims;
    for (unsigned int i=0;i<(unsigned int)header->prim_count;i++,prim++) {
        prim->texture+=textureBase;
        prim->packet=(unsigned int *)((char *)header+(unsigned int)prim->packet*16);
    }
    useFog=(prims->packet[2]>>20)&1;
    Trace__FPCce(traceNewline);
    Trace__FPCce("--- Primitive Info ---\n");
    Trace__FPCce("Color           %d\n",header->color_count);
    Trace__FPCce("Material        %d\n",header->material_count);
    Trace__FPCce("Alpha Color     %d\n",header->alpha_color_count);
    Trace__FPCce("Alpha Material  %d\n",header->alpha_material_count);
    Trace__FPCce("(Full Envelope) %d\n",envelopeCount);
    return InitEnvelope();
}
