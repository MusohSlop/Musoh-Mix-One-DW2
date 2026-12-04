#pragma interface
typedef float Rows[4][4];typedef float Vector[4];
extern "C" void sceVu0CopyMatrix(float(*)[4],const float(*)[4]),sceVu0MulMatrix(float(*)[4],const float(*)[4],const float(*)[4]),sceVu0ApplyMatrix(float*,const float(*)[4],const float*),sceVu0ScaleVector(float*,const float*,float),sceVu0AddVector(float*,const float*,const float*);
class CMatrix{public:Rows value;operator Rows&();void Inverse();CMatrix&operator=(CMatrix&other){sceVu0CopyMatrix(value,(Rows&)other);return *this;}};
inline CMatrix::operator Rows&(){return value;}
struct Vertex{Vector position,normal;};
struct Triple{CMatrix a,b,c;};
struct Weight{unsigned index;float weight;};
struct Bone{unsigned node,count;Weight weights[0];};
struct Node{char prefix[8];unsigned short count;char tail[54];};
struct Envelope{CMatrix matrix;int index;Vertex*data,*cache;int pad;};
struct Skeleton{CMatrix*matrices;int index;};
struct ModelMatrix{CMatrix a,b;Node*node;Bone*skeleton;Skeleton*skel;Envelope*envelope;};
class CModelData{public:void*header,*prims;ModelMatrix*matrices;Skeleton*skeletons;Envelope*envelopes;void*cache;int primCount,vertexCount,skeletonCount,envelopeCount;void InitDeformVertex();ModelMatrix*GetMatrix(int i){return matrices+i;}int EnvelopeCount(){return envelopeCount;}int SkeletonCount(){return skeletonCount;}int PrimCount(){return primCount;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a reference keeps its 4-byte word in the file's packet: the loader stores there the blended
   vertex's offset from the word itself (include/dw2_fileptr.h, DW2_REL32_IN), which reads like the pointer */
#include "dw2_fileptr.h"
struct PrimPacket{void*prim;DW2_REL32_IN(Vertex,0)*source;unsigned count,qwords;unsigned*buffer[2];};
#else
struct PrimPacket{void*prim;Vertex**source;unsigned count,qwords;unsigned*buffer[2];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CLightModelObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:char prefix[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_60[128]; void *dw2_pe0; char dw2_prefix_e4[4]; void *dw2_pe8; char dw2_prefix_ec[12]; void *dw2_pf8; char dw2_prefix_fc[12];Triple*matrices[2];void*env;CModelData*model;int current,active;char padding[4]; char dw2_a124[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_padding_124[12];PrimPacket*packets;Triple&GetMatrix(int i){return matrices[current][i];}void UpdateEnvelope();};
#else
class CLightModelObj{public:char prefix[264];Triple*matrices[2];void*env;CModelData*model;int current,active;char padding[16];PrimPacket*packets;Triple&GetMatrix(int i){return matrices[current][i];}void UpdateEnvelope();};
#endif
void CLightModelObj::UpdateEnvelope(){
 model->InitDeformVertex();
 Envelope*envelope=model->envelopes;
 for(int i=0;i<model->EnvelopeCount();i++,envelope++){
  envelope->matrix=GetMatrix(envelope->index).a;envelope->matrix.Inverse();
 }
 int j;
 Skeleton*skeleton=model->skeletons;
 for(int i=0;i<model->SkeletonCount();i++,skeleton++){
  ModelMatrix*matrix=model->GetMatrix(skeleton->index);Bone*bone=matrix->skeleton;
  for(j=0;j<matrix->node->count;j++){
   Envelope*envelope=model->GetMatrix(bone->node)->envelope;Rows transform;Vector vector;
   sceVu0MulMatrix(transform,(Rows&)GetMatrix(skeleton->index).a,(Rows&)skeleton->matrices[j]);
   unsigned k=0;sceVu0MulMatrix(transform,(Rows&)envelope->matrix,transform);
   for(;k<bone->count;k++){
    Weight*weight=bone->weights+k;Vertex*original=envelope->data+weight->index;Vertex*out=envelope->cache+weight->index;
    sceVu0ApplyMatrix(vector,transform,original->position);sceVu0ScaleVector(vector,vector,weight->weight);sceVu0AddVector(out->position,vector,out->position);
    sceVu0ApplyMatrix(vector,transform,original->normal);sceVu0ScaleVector(vector,vector,weight->weight);sceVu0AddVector(out->normal,vector,out->normal);
   }
   bone=(Bone*)((char*)bone+8+k*8);
  }
 }
 for(int i=0;i<model->PrimCount();i++){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
  PrimPacket*packet=packets+i;float*positions=(float*)(packet->buffer[current]+1);float*normals=positions+packet->count*3;DW2_REL32_IN(Vertex,0)*source=packet->source;
#else
  PrimPacket*packet=packets+i;float*positions=(float*)(packet->buffer[current]+1);float*normals=positions+packet->count*3;Vertex**source=packet->source;
#endif
  for(unsigned j=0;j<packet->count;j++,source++){
   *positions++=(*source)->position[0];*positions++=(*source)->position[1];*positions++=(*source)->position[2];
   *normals++=(*source)->normal[0];*normals++=(*source)->normal[1];*normals++=(*source)->normal[2];
  }
 }
}
