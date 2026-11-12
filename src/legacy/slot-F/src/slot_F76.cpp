class CBaseObj;class CModelData;class CMotionData;class CSprite;class CTexture;typedef unsigned int UI80 __attribute__((mode(TI)));
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;int pad[2];public:int Count(){return count;}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}~CPtrArray(){Clear();}};}
template CU::CPtrArray<CBaseObj,512>::~CPtrArray();
template CU::CPtrArray<CModelData,512>::~CPtrArray();
template CU::CPtrArray<CMotionData,512>::~CPtrArray();
template CU::CPtrArray<CSprite,4096>::~CPtrArray();
template CU::CPtrArray<CTexture,4096>::~CPtrArray();
template CU::CPtrArray<UI80,4096>::~CPtrArray();
