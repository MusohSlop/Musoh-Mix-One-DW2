#pragma interface
typedef unsigned int U;
struct CMatrix;
extern "C" void Unit__7CMatrix(CMatrix*);
struct CMatrix{float m[16];CMatrix(){Unit__7CMatrix(this);}};
struct Param326{float x,y,z,w;float Y()const{return y;}float Z()const{return z;}};
struct SCollisionObjData{U pad;int kind;char pad2[8];Param326 parameter;};
class CCollisionObject{
 CMatrix first[2],second[2],third[2],fourth[2],single;char pad[8];
protected:const SCollisionObjData*data;
public:CCollisionObject(const SCollisionObjData&d):data(&d){}virtual ~CCollisionObject();
};
class CCylinderCollisionObject:public CCollisionObject{
 float radius,height;char pad[8];
public:CCylinderCollisionObject(const SCollisionObjData&d):CCollisionObject(d),radius(d.parameter.Y()),height(d.parameter.Z()){}virtual ~CCylinderCollisionObject();
};
extern "C" CCollisionObject*CreateCollisionObject__16CCollisionObjectRC17SCollisionObjData(const SCollisionObjData&d){
 switch(d.kind){case 0:case 1:return new CCylinderCollisionObject(d);default:return 0;}
}
