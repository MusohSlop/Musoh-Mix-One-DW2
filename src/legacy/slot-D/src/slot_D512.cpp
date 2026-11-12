#pragma interface
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,void*),sceVu0MulMatrix(void*,void*,void*),sceVu0InversMatrix(void*,void*);
extern "C" void*__opRA3_A3_f__7CMatrix(void*);
class CMatrix{public:float m[16];CMatrix(){Unit__7CMatrix(this);}CMatrix&operator=(const CMatrix&v){sceVu0CopyMatrix(this,__opRA3_A3_f__7CMatrix((void*)&v));return*this;}void Inverse(const CMatrix&v){sceVu0InversMatrix(this,(void*)&v);}void Mul(const CMatrix&a,const CMatrix&b){sceVu0MulMatrix(this,(void*)&a,(void*)&b);}};
struct SCollisionObjData{char pad[32];CMatrix matrix;};
class CCollisionObject{CMatrix m0[2],m1[2],m2[2],m3[2],matrix;int pad,index;const SCollisionObjData*data;public:virtual~CCollisionObject();virtual float GetScale(unsigned)const;void Initialize();};
void CCollisionObject::Initialize(){m0[0]=data->matrix;sceVu0InversMatrix(&m1[0],&m0[0]);m0[1]=m0[0];m1[1]=m1[0];index=0;CMatrix scale;scale.m[0]=GetScale(0);scale.m[5]=GetScale(1);scale.m[10]=GetScale(2);sceVu0MulMatrix(&m2[0],&m0[0],&scale);scale.m[0]=1.0f/GetScale(0);scale.m[5]=1.0f/GetScale(1);scale.m[10]=1.0f/GetScale(2);sceVu0MulMatrix(&m3[0],&scale,&m1[0]);m2[1]=m2[0];m3[1]=m3[0];}
