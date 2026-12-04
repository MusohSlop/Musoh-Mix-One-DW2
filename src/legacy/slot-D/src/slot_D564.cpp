#pragma interface
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,void*),sceVu0MulMatrix(void*,void*,void*),sceVu0InversMatrix(void*,void*);
extern "C" void*__opRA3_A3_f__7CMatrix(void*);
class CMatrix{public:typedef float Rows[4][4];union{float m[16];Rows rows;};operator Rows&(){return rows;}CMatrix(){Unit__7CMatrix(this);}CMatrix(const CMatrix&v){sceVu0CopyMatrix(this,__opRA3_A3_f__7CMatrix((void*)&v));} void operator*=(const CMatrix&);CMatrix&operator=(const CMatrix&v){sceVu0CopyMatrix(this,__opRA3_A3_f__7CMatrix((void*)&v));return*this;}void Inverse(const CMatrix&v){sceVu0InversMatrix(this,(void*)&v);}void Mul(const CMatrix&a,const CMatrix&b){sceVu0MulMatrix(this,(void*)&a,(void*)&b);}};
struct SCollisionObjData{unsigned bone;char pad[28];CMatrix matrix;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: on x86-64 a skeleton node (CModelData::SSkeletonObj) is 0xa0 bytes (its four pointers 8 bytes) and the
   model data's skeleton pointer sits at 16, after the header and prim pointers */
struct ModelNode513{CMatrix matrix;char pad[__SIZEOF_POINTER__ == 8 ? 96 : 80];};struct ModelData513{char pad[2 * sizeof(void *)];ModelNode513*nodes;CMatrix&GetMatrix(unsigned i){return nodes[i].matrix;}};struct World513{CMatrix first,second,world;};class CBaseModelObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_60[128]; void *dw2_pe0; char dw2_pad_e4[4]; void *dw2_pe8; char dw2_pad_ec[12]; void *dw2_pf8; char dw2_pad_fc[12];World513*frames[2];char pad2[0]; void *dw2_p110;ModelData513*model;int current;};
#else
struct ModelNode513{CMatrix matrix;char pad[80];};struct ModelData513{char pad[8];ModelNode513*nodes;CMatrix&GetMatrix(unsigned i){return nodes[i].matrix;}};struct World513{CMatrix first,second,world;};class CBaseModelObj{public:char pad[264];World513*frames[2];char pad2[4];ModelData513*model;int current;};
#endif
class CCollisionObject{CMatrix m0[2],m1[2],m2[2],m3[2],matrix;int pad,index;const SCollisionObjData*data;public:virtual~CCollisionObject();virtual float GetScale(unsigned)const;void Initialize(const CBaseModelObj&,unsigned);};
void CCollisionObject::Initialize(const CBaseModelObj&obj,unsigned bone){
sceVu0MulMatrix(&m0[0],&obj.frames[obj.current][data->bone].world,(void*)&data->matrix);
sceVu0InversMatrix(&m1[0],&m0[0]);
CMatrix local(obj.model->GetMatrix(data->bone));CMatrix inv(obj.model->GetMatrix(bone));sceVu0InversMatrix(&inv,&inv);local*=inv;local*=obj.frames[obj.current][bone].world;
sceVu0MulMatrix(&m0[1],&local,(void*)&data->matrix);sceVu0InversMatrix(&m1[1],&m0[1]);index=0;
CMatrix scale;scale[0][0]=GetScale(0);scale[1][1]=GetScale(1);scale[2][2]=GetScale(2);sceVu0MulMatrix(&m2[0],&m0[0],scale);sceVu0MulMatrix(&m2[1],&m0[1],scale);
scale[0][0]=1.0f/GetScale(0);scale[1][1]=1.0f/GetScale(1);scale[2][2]=1.0f/GetScale(2);sceVu0MulMatrix(&m3[0],scale,&m1[0]);sceVu0MulMatrix(&m3[1],scale,&m1[1]);}
