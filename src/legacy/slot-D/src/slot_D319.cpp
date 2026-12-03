typedef unsigned int U;
struct Vec309;extern "C" void Unit__7CVector(Vec309*);
struct Vec309{float x,y,z,w;Vec309(){Unit__7CVector(this);}} __attribute__((aligned(8)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct VecArray309{Vec309*data,*end;int count;Vec309&operator[](U i){return data[i];}};
#else
struct VecArray309{Vec309*data;int count,pad;Vec309&operator[](U i){return data[i];}};
#endif
struct Flag309{unsigned char fixedPosition:1,fixedNormal:1,pad:6;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): CClothData's words stay 4 bytes, offsets from the record (141_ClothObj.h, dw2_fileptr.h) */
struct Data309{char pad0[16];U count;char pad1[24];DW2_REL32_IN(Flag309,0x2c) flags;DW2_REL32_IN(int,0x30) unknown;DW2_REL32_IN(Vec309,0x34) positions;DW2_REL32_IN(Vec309,0x38) normals;Vec309&Position(U i){return positions[i];}Vec309&Normal(U i){return normals[i];}U Count()const{return count;}int FixedPos(U i)const{return flags[i].fixedPosition;}int FixedNormal(U i)const{return flags[i].fixedNormal;}};
#else
struct Data309{char pad0[16];U count;char pad1[24];Flag309*flags;void*unknown;Vec309*positions,*normals;Vec309&Position(U i){return positions[i];}Vec309&Normal(U i){return normals[i];}U Count()const{return count;}int FixedPos(U i)const{return flags[i].fixedPosition;}int FixedNormal(U i)const{return flags[i].fixedNormal;}};
#endif
struct Collision309{char pad[588];virtual ~Collision309();virtual void Unknown();virtual void Apply(Vec309*);};
struct CollArray309{Collision309*data[4096];int count;Collision309**begin,**end;Collision309**Begin(){begin=data;return begin;}Collision309**End(){end=data+count;return end;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth309{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad0[92]; void *dw2_p5c;char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); Data309*data;void*actor;char pad1[0]; void *dw2_p68[4096]; char dw2_pad1_4068[4]; void *dw2_p406c[4098]; char dw2_pad1_8074[4]; void *dw2_p8078[2];VecArray309 positions,normals,velocity;char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char pad2[4];bool world,unknownFlag,reset;char pad3[4];CollArray309 collisions;};
#else
struct Cloth309{char pad0[96];Data309*data;void*actor;char pad1[32792];VecArray309 positions,normals,velocity;char pad2[4];bool world,unknownFlag,reset;char pad3[4];CollArray309 collisions;};
#endif
extern "C" void Unit__7CMatrix(float*), Unit__7CVector(Vec309*), GetLocalToWorldMatrix__C9CClothObjR7CMatrix(Cloth309*,float*), Inverse__7CMatrix(float*), sceVu0ApplyMatrix(Vec309*,float*,Vec309*), InitCollisionObjects__9CClothObj(Cloth309*);
extern "C" void Activate__9CClothObjb(Cloth309*s,bool requested){
 float m[16];Unit__7CMatrix(m);GetLocalToWorldMatrix__C9CClothObjR7CMatrix(s,m);
 Vec309 pos,normal;
 if(s->world){if(!requested){
  Inverse__7CMatrix(m);
  for(U i=0;i<s->data->Count();i++){
   if(s->reset||s->data->FixedPos(i)){
    s->positions[i]=s->data->Position(i);s->normals[i]=s->data->Normal(i);
   }else{
    sceVu0ApplyMatrix(&pos,m,&s->positions[i]);sceVu0ApplyMatrix(&normal,m,&s->normals[i]);
    s->positions[i]=pos;s->normals[i]=normal;
   }
  }
  s->unknownFlag=false;
 }}else if(requested&&!s->reset){
  for(U i=0;i<s->data->Count();i++){
   if(s->data->FixedPos(i)){
    sceVu0ApplyMatrix(&pos,m,&s->data->Position(i));sceVu0ApplyMatrix(&normal,m,&s->data->Normal(i));
   }else{
    sceVu0ApplyMatrix(&pos,m,&s->positions[i]);sceVu0ApplyMatrix(&normal,m,&s->normals[i]);
   }
   s->positions[i]=pos;s->normals[i]=normal;
  }
  InitCollisionObjects__9CClothObj(s);
 }
 s->world=requested;
}
