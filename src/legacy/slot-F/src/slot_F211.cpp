#pragma interface
struct CVector{float m[4];};
extern "C" void sceVu0CopyMatrix(float(*)[4],float(*)[4]);
class CMatrix{public:typedef float Rows[4][4];Rows m;operator Rows&();CMatrix&operator=(const CMatrix&v){sceVu0CopyMatrix(m,const_cast<CMatrix&>(v));return*this;}void Translate(const CVector&);};
struct Bone{char pad[128];CMatrix matrix;};
struct CBaseModelObj{char pad[264];Bone*matrices[2];char gap[8];int current;const CMatrix&GetMatrix(int index)const{return matrices[current][index].matrix;}};
struct CClothData{char pad[8];int bone;};
class CClothObj{CMatrix matrix;CVector position;char pad[16];CClothData*data;CBaseModelObj*parent;public:void GetLocalToWorldMatrix(CMatrix&)const;};
void CClothObj::GetLocalToWorldMatrix(CMatrix&out)const{if(!parent){out=matrix;out.Translate(position);}else out=parent->GetMatrix(data->bone);}
