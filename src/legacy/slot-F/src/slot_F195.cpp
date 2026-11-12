#pragma interface
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,void*),sceVu0MulMatrix(void*,void*,void*),sceVu0InversMatrix(void*,void*);
extern "C" void*__opRA3_A3_f__7CMatrix(void*);
class CMatrix{public:typedef float Rows[4][4];union{float m[16];Rows rows;};operator Rows&(){return rows;}CMatrix(){Unit__7CMatrix(this);}CMatrix&operator=(const CMatrix&v){sceVu0CopyMatrix(this,__opRA3_A3_f__7CMatrix((void*)&v));return*this;}void Inverse(const CMatrix&v){sceVu0InversMatrix(this,(void*)&v);}void Mul(const CMatrix&a,const CMatrix&b){sceVu0MulMatrix(this,(void*)&a,(void*)&b);}};
struct SCollisionObjData{char pad[32];CMatrix matrix;};
class CCollisionObject{CMatrix m0[2],m1[2],m2[2],m3[2],matrix;int pad,index;const SCollisionObjData*data;public:virtual~CCollisionObject();virtual float GetScale(unsigned)const;void Initialize();void Tick();};
extern "C" void sceVu0InterVector(float*,const float*,const float*,float),sceVu0Normalize(float*,const float*);
void CCollisionObject::Tick(){
 int previous=index;index^=1;
 if(pad>1){for(int i=0;i<4;i++){
  sceVu0InterVector(m0[index][i],matrix[i],m0[previous][i],1.0f/pad);
  if(i<3)sceVu0Normalize(m0[index][i],m0[index][i]);
 }}else m0[index]=matrix;
 sceVu0InversMatrix(m1[index],m0[index]);
 CMatrix scale;
 scale[0][0]=GetScale(0);scale[1][1]=GetScale(1);scale[2][2]=GetScale(2);
 sceVu0MulMatrix(m2[index],m0[index],scale);
 scale[0][0]=1.0f/GetScale(0);scale[1][1]=1.0f/GetScale(1);scale[2][2]=1.0f/GetScale(2);
 sceVu0MulMatrix(m3[index],scale,m1[index]);
 pad--;
}
