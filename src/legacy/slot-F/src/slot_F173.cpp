extern "C" {void * __opRA3_f__7CVector(void*);void sceVu0CopyVector(void*,void*);void __ami__7CVectorRC7CVector(void*,const void*);float sqrtf(float);void CreateSpringInteraction__14CEulerClothObjiiff(void*,int,int,float,float);}
struct CVector{float x,y,z,w;CVector(const CVector&s){sceVu0CopyVector(this,__opRA3_f__7CVector((void*)&s));}CVector&operator-=(const CVector&);float Length(){return sqrtf(x*x+y*y+z*z);}} __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CClothData keeps its words as the file has them; m_basePos (0x34) keeps its target's offset from
   the record (include/141_ClothObj.h, DW2_REL32_IN) */
#include "dw2_fileptr.h"
struct Data{char pad[52];DW2_REL32_IN(CVector, 0x34) positions;CVector& Get(int i){return positions[i];}};struct Cloth{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c;char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); Data*data;};
#else
struct Data{char pad[52];CVector*positions;CVector& Get(int i){return positions[i];}};struct Cloth{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c;char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); Data*data;};
#endif
#else
struct Data{char pad[52];CVector*positions;CVector& Get(int i){return positions[i];}};struct Cloth{char pad[96];Data*data;};
#endif
extern "C" void CreateBendingStress__14CEulerClothObjiiifb(Cloth*self,int first,int middle,int last,float stiffness,bool joint){
 CVector difference(self->data->Get(middle));
 if(joint){difference-=self->data->Get(first);difference.Length();difference=self->data->Get(last);difference-=self->data->Get(first);difference.Length();}
 else{difference-=self->data->Get(last);difference.Length();}
 CreateSpringInteraction__14CEulerClothObjiiff(self,middle,last,stiffness,-1.0f);
}
