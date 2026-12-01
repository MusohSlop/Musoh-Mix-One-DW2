#pragma interface
extern "C" void sceVu0ApplyMatrix(float*,const float*,const float*),sceVu0SubVector(float*,const float*,const float*),sceVu0InterVector(float*,const float*,const float*,float);
extern "C" float sqrtf(float);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "ee_float.h"   /* the EE's square root of a negative number (PC only: a legacy unit has no include path) */
#else
#define EE_SQRTF(x) sqrtf(x)
#define EE_FDIV(a, b) ((a) / (b))
#endif
struct CVector{float v[4];};
class CCollisionObject{protected:float matrices[9][16];int unused,index;void*data;public:virtual~CCollisionObject();};
class CCylinderCollisionObject:public CCollisionObject{float radii[2];public:virtual~CCylinderCollisionObject();void CheckConsistencyInInitialState(CVector&);};
void CCylinderCollisionObject::CheckConsistencyInInitialState(CVector&point){
 float current[4],previous[4],delta[4];
 sceVu0ApplyMatrix(current,matrices[6+index],point.v);
 if(current[0]>-1.0f&&current[0]<1.0f){
  sceVu0ApplyMatrix(previous,matrices[6+(index^1)],point.v);sceVu0SubVector(delta,previous,current);
  float radius=current[1]*current[1]+current[2]*current[2];float dot=delta[1]*current[1]+current[2]*delta[2];float length=delta[1]*delta[1]+delta[2]*delta[2];float discriminant=dot*dot+length*(1.0f-radius);
  if(length*.25f<discriminant||radius<1.0f){
   float t=EE_FDIV(EE_SQRTF(discriminant)-dot,length);
   if(t<1.0f){sceVu0InterVector(current,previous,current,t);
    if(current[0]<-1.0f)sceVu0InterVector(current,current,previous,(-1.0f-previous[0])/(current[0]-previous[0]));
    else if(current[0]>1.0f)sceVu0InterVector(current,current,previous,(1.0f-previous[0])/(current[0]-previous[0]));
    sceVu0ApplyMatrix(point.v,matrices[4+index],current);
   }
  }
 }
}
