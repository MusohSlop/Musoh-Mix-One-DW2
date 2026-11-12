extern "C" {void*__opRA3_f__7CVector(void*);void sceVu0CopyVector(void*,void*);float sqrtf(float);}
class CMatrix{public:float m[16];void Unit(),RotateX(float),RotateY(float);CMatrix(){Unit();}} __attribute__((aligned(16)));
class CVector{public:float x,y,z,w;CVector(const CVector&s){sceVu0CopyVector(this,__opRA3_f__7CVector((void*)&s));}CVector&operator-=(const CVector&);CVector&operator+=(const CVector&);CVector&operator*=(const CMatrix&);CVector&operator*=(float);void Normalize();float Length(){return sqrtf(x*x+y*y+z*z);}} __attribute__((aligned(16)));
class CCamera{public:CVector position,target;void AddRotation(float,float),MakeViewMatrix();};
void CCamera::AddRotation(float pitch,float yaw){CVector direction(target);direction-=position;float distance=-direction.Length();direction.Normalize();CMatrix rotation;rotation.RotateY(yaw);rotation.RotateX(pitch);direction*=rotation;direction*=distance;position=target;position+=direction;MakeViewMatrix();}
