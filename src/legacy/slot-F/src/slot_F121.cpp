#pragma interface
extern "C" void Unit__7CMatrix(void*);
class CMatrix{float v[16];public:CMatrix(){Unit__7CMatrix(this);}};
struct SCollisionObjData{char pad[16];float params[3];const float*Params()const{return params;}};
class CCollisionObject{CMatrix m0[2],m1[2],m2[2],m3[2],matrix;char pad[8];const SCollisionObjData*data;public:virtual~CCollisionObject();CCollisionObject(const SCollisionObjData&d){data=&d;}};
class CCylinderCollisionObject:public CCollisionObject{float radii[2];public:virtual~CCylinderCollisionObject();CCylinderCollisionObject(const SCollisionObjData&);};
CCylinderCollisionObject::CCylinderCollisionObject(const SCollisionObjData&d):CCollisionObject(d){const float*p=d.Params();radii[0]=p[1];radii[1]=p[2];}
