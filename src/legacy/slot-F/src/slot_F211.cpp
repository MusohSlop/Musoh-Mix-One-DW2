#pragma interface
struct CVector{float m[4];};
extern "C" void sceVu0CopyMatrix(float(*)[4],float(*)[4]);
class CMatrix{public:typedef float Rows[4][4];Rows m;operator Rows&();CMatrix&operator=(const CMatrix&v){sceVu0CopyMatrix(m,const_cast<CMatrix&>(v));return*this;}void Translate(const CVector&);};
struct Bone{char pad[128];CMatrix matrix;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct CBaseModelObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_60[128]; void *dw2_pe0; char dw2_pad_e4[4]; void *dw2_pe8; char dw2_pad_ec[12]; void *dw2_pf8; char dw2_pad_fc[12];Bone*matrices[2];char gap[0]; void *dw2_p110[2];int current;const CMatrix&GetMatrix(int index)const{return matrices[current][index].matrix;}};
#else
struct CBaseModelObj{char pad[264];Bone*matrices[2];char gap[8];int current;const CMatrix&GetMatrix(int index)const{return matrices[current][index].matrix;}};
#endif
struct CClothData{char pad[8];int bone;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));CMatrix matrix;CVector position;char pad[12]; void *dw2_p5c;char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); CClothData*data;CBaseModelObj*parent;public:void GetLocalToWorldMatrix(CMatrix&)const;};
#else
class CClothObj{CMatrix matrix;CVector position;char pad[16];CClothData*data;CBaseModelObj*parent;public:void GetLocalToWorldMatrix(CMatrix&)const;};
#endif
void CClothObj::GetLocalToWorldMatrix(CMatrix&out)const{if(!parent){out=matrix;out.Translate(position);}else out=parent->GetMatrix(data->bone);}
