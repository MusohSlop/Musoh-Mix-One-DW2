class CFixModelObj;class CClothObj{public:class CClothPrim;};class CClothData;class CHumanObj;class CHorseObj;class CCollisionObject;class CEulerInteraction;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;void*pad[2];public:int Count(){return count;}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}~CPtrArray(){Clear();}};}
#else
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;int pad[2];public:int Count(){return count;}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}~CPtrArray(){Clear();}};}
#endif
template CU::CPtrArray<CFixModelObj,4096>::~CPtrArray();
template CU::CPtrArray<CClothObj,4096>::~CPtrArray();
template CU::CPtrArray<CClothData,4096>::~CPtrArray();
template CU::CPtrArray<CHumanObj,4096>::~CPtrArray();
template CU::CPtrArray<CHorseObj,4096>::~CPtrArray();
template CU::CPtrArray<CCollisionObject,4096>::~CPtrArray();
template CU::CPtrArray<CClothObj::CClothPrim,4096>::~CPtrArray();
template CU::CPtrArray<CEulerInteraction,4096>::~CPtrArray();
