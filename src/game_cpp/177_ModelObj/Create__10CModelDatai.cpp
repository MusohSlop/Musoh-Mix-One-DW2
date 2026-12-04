/* ModelObj.cpp: allocate skeleton state and relocate the model's primitive records. */
#include "177_ModelObj.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif
extern "C" void Trace__FPCce(const char *, ...);
static const char traceNewline[] __attribute__((section(".trace_newline")))="\n";

bool CModelData::Create(int textureBase)
{
    int n;
    skeleton=new SSkeletonObj[header->node_count];
    if (!skeleton) return false;
    shapeCount=0;skinnedCount=0;vertexCount=0;
    /* The latch stores the continue test into n itself (n = i < n) and branches on n,
       so slt writes n's register (a0) instead of a block-local temp (v0). */
    unsigned int q=header->node_offset;
    q<<=4;
    SNodeData *node=(SNodeData *)((char *)header+q);
    int i=0;
    if (i<(n=GetNodeCount())) do {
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
        q=node->qwc<<4;node=(SNodeData *)((char *)node+q);
        n=GetNodeCount();
        n=i<n;
    } while (n);
    CalcL2GMatrix();
    prims=(SPrimData *)((char *)header+header->prim_offset*16);
    SPrimData *prim=prims;
    for (unsigned int i=0;i<(unsigned int)header->prim_count;i++,prim++) {
        prim->texture+=textureBase;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    /* PC (64-bit): the word holds the file's quadword offset from the header; it is given the packet */
        prim->packet=(unsigned int *)((char *)header+(unsigned int)prim->packet.dw2_off*16);
#else
        prim->packet=(unsigned int *)((char *)header+(unsigned int)prim->packet*16);
#endif
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    dw2_scene_load(prims, header->prim_count);   /* PC: each batch decoded once, for the natives */
#endif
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
