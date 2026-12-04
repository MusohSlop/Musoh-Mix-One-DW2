extern "C" {void*__opRA3_f__7CVector(void*);void sceVu0CopyVector(void*,void*);float sqrtf(float);extern char _vt$23CEulerSpringInteraction[];}
struct CVector{float x,y,z,w;CVector(const CVector&s){sceVu0CopyVector(this,__opRA3_f__7CVector((void*)&s));}CVector&operator-=(const CVector&);float Length(){return sqrtf(x*x+y*y+z*z);}} __attribute__((aligned(16)));
static inline float Damping(float k,float mass){return sqrtf(k*4.0f/mass);}
struct Spring{void*vtable;unsigned first,second;float stiffness,damping,length;Spring(unsigned a,unsigned b,float k,float d,float l){first=a;second=b;vtable=_vt$23CEulerSpringInteraction;stiffness=k;damping=d;length=l;}};
struct Array{Spring*items[4096];int count;void Append(Spring*p){items[count++]=p;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CClothData keeps its words as the file has them; m_flags (0x2c) and m_basePos (0x34) keep their
   targets' offsets from the record (include/141_ClothObj.h, DW2_REL32_IN) */
#include "dw2_fileptr.h"
struct Data{char pad[44];DW2_REL32_IN(unsigned char, 0x2c) flags;int gap;DW2_REL32_IN(CVector, 0x34) positions;CVector&Get(int i){return positions[i];}bool IsFixed(int i){return (flags[i]&1)!=0;}};
#else
struct Data{char pad[44];unsigned char*flags;int gap;CVector*positions;CVector&Get(int i){return positions[i];}bool IsFixed(int i){return (flags[i]&1)!=0;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c;char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); Data*data;char gap[0]; void *dw2_p64[4097]; char dw2_gap_4068[4]; void *dw2_p406c[4098]; char dw2_gap_8074[4]; void *dw2_p8078[4]; char dw2_gap_8088[4]; void *dw2_p808c[2]; char dw2_gap_8094[4]; void *dw2_p8098[2]; char dw2_gap_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_gap_80a4[20]; void *dw2_p80b8[4096]; char dw2_gap_c0b8[4]; void *dw2_pc0bc[2]; char dw2_gap_c0c4[12]; char dw2_ac0d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_pc0d0[2]; char dw2_gap_c0d8[4]; void *dw2_pc0dc[2]; char dw2_gap_c0e4[4];Array springs;};
#else
struct Cloth{char pad[96];Data*data;char gap[0xc0e8-100];Array springs;};
#endif
extern "C" void CreateSpringInteraction__14CEulerClothObjiiff(Cloth*self,int first,int second,float stiffness,float length){if(first==-1||second==-1)return;if(self->data->IsFixed(first)&&self->data->IsFixed(second))return;if(length<0.0f){CVector delta(self->data->Get(first));delta-=self->data->Get(second);length=delta.Length();}float k=stiffness/length;float d=Damping(k,2.0f);self->springs.Append(new Spring(first,second,k,d,length));}
