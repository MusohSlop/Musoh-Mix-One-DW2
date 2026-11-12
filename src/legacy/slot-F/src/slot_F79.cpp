typedef unsigned int UI80 __attribute__((mode(TI)));extern "C" void MEMFREE(void*);
class CTexture{public:~CTexture();};class CSprite{};class CClothData{public:static void operator delete(void*);};class CClothObj{char pad[92];public:virtual ~CClothObj();};class CFixModelObj{char pad[76];public:virtual ~CFixModelObj();};
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;int pad[2];public:int Count(){return count;}T*operator[](int i){return items[i];}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};
template<class T,int N>void DeleteAll(CPtrArray<T,N>&a){for(int i=0;i<a.Count();i++)delete a[i];a.Clear();}
template void DeleteAll<CTexture,4096>(CPtrArray<CTexture,4096>&);
template void DeleteAll<CSprite,4096>(CPtrArray<CSprite,4096>&);
template void DeleteAll<CClothData,4096>(CPtrArray<CClothData,4096>&);
template void DeleteAll<CClothObj,4096>(CPtrArray<CClothObj,4096>&);
template void DeleteAll<CFixModelObj,4096>(CPtrArray<CFixModelObj,4096>&);
template<class T,int N>void FreeAll(CPtrArray<T,N>&a){for(int i=0;i<a.Count();i++)MEMFREE(a[i]);a.Clear();}
template void FreeAll<UI80,4096>(CPtrArray<UI80,4096>&);
}
