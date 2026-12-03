typedef unsigned int U;
struct Vec309{float x,y,z,w;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct VecArray309{Vec309*data,*end;int count;Vec309&operator[](U i){return data[i];}};
#else
struct VecArray309{Vec309*data;int count,pad;Vec309&operator[](U i){return data[i];}};
#endif
struct Flag309{unsigned char fixedPosition:1,fixedNormal:1,pad:6;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): CClothData's words stay 4 bytes, offsets from the record (141_ClothObj.h, dw2_fileptr.h) */
struct Data309{char pad0[16];U count;char pad1[24];DW2_REL32_IN(Flag309,0x2c) flags;DW2_REL32_IN(int,0x30) unknown;DW2_REL32_IN(Vec309,0x34) positions;DW2_REL32_IN(Vec309,0x38) normals;U Count()const{return count;}int FixedPos(U i)const{return flags[i].fixedPosition;}int FixedNormal(U i)const{return flags[i].fixedNormal;}};
#else
struct Data309{char pad0[16];U count;char pad1[24];Flag309*flags;void*unknown;Vec309*positions,*normals;U Count()const{return count;}int FixedPos(U i)const{return flags[i].fixedPosition;}int FixedNormal(U i)const{return flags[i].fixedNormal;}};
#endif
struct Collision309{char pad[588];virtual ~Collision309();virtual void Unknown();virtual void Apply(Vec309*);};
struct CollArray309{Collision309*data[4096];int count;Collision309**begin,**end;Collision309**Begin(){begin=data;return begin;}Collision309**End(){end=data+count;return end;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth309{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad0[92]; void *dw2_p5c;char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); Data309*data;void*actor;char pad1[0]; void *dw2_p68[4096]; char dw2_pad1_4068[4]; void *dw2_p406c[4098]; char dw2_pad1_8074[4]; void *dw2_p8078[2];VecArray309 positions,normals,velocity;char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char pad2[20];CollArray309 collisions;};
#else
struct Cloth309{char pad0[96];Data309*data;void*actor;char pad1[32792];VecArray309 positions,normals,velocity;char pad2[20];CollArray309 collisions;};
#endif
extern "C" void GetCurrentFixedVertex__C10CClothDataRC13CBaseModelObjR9CVector3NT2b(Data309*,void*,VecArray309*,VecArray309*,bool);
extern "C" void Unit__7CMatrix(float*),GetLocalToWorldMatrix__C9CClothObjR7CMatrix(Cloth309*,float*),sceVu0ApplyMatrix(Vec309*,float*,Vec309*),Normalize__7CVector(Vec309*),ZeroClear__9CVector3N(VecArray309*),InitCollisionObjects__9CClothObj(Cloth309*);
extern "C" void RecoverInitialState__9CClothObj(Cloth309*s){
 if(s->actor)GetCurrentFixedVertex__C10CClothDataRC13CBaseModelObjR9CVector3NT2b(s->data,s->actor,&s->positions,&s->normals,false);
 float m[16];Unit__7CMatrix(m);GetLocalToWorldMatrix__C9CClothObjR7CMatrix(s,m);
 for(U i=0;i<s->data->Count();i++){
  if(!s->actor||!s->data->FixedPos(i))sceVu0ApplyMatrix(&s->positions[i],m,&s->data->positions[i]);
  if(!s->actor||!s->data->FixedNormal(i)){Vec309*v=&s->normals[i];sceVu0ApplyMatrix(v,m,&s->data->normals[i]);Normalize__7CVector(v);}
 }
 ZeroClear__9CVector3N(&s->velocity);InitCollisionObjects__9CClothObj(s);
 for(Collision309**p=s->collisions.Begin();p!=s->collisions.End();p++){
  for(U i=0;i<s->data->Count();i++)if(!s->data->FixedPos(i))(*p)->Apply(&s->positions[i]);
 }
}
