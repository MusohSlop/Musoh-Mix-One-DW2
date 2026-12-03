typedef unsigned int UI80 __attribute__((mode(TI)));extern "C" void MEMFREE(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTexture{public:~CTexture();};class CSprite{};class CClothData{public:static void operator delete(void*);};class CClothObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92];public:virtual ~CClothObj();};class CFixModelObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[64]; void *dw2_p40; char dw2_pad_44[8];public:virtual ~CFixModelObj();};
#else
class CTexture{public:~CTexture();};class CSprite{};class CClothData{public:static void operator delete(void*);};class CClothObj{char pad[92];public:virtual ~CClothObj();};class CFixModelObj{char pad[76];public:virtual ~CFixModelObj();};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;void*pad[2];public:int Count(){return count;}T*operator[](int i){return items[i];}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};
#else
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;int pad[2];public:int Count(){return count;}T*operator[](int i){return items[i];}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};
#endif
template<class T,int N>void DeleteAll(CPtrArray<T,N>&a){for(int i=0;i<a.Count();i++)delete a[i];a.Clear();}
template void DeleteAll<CTexture,4096>(CPtrArray<CTexture,4096>&);
template void DeleteAll<CSprite,4096>(CPtrArray<CSprite,4096>&);
template void DeleteAll<CClothData,4096>(CPtrArray<CClothData,4096>&);
template void DeleteAll<CClothObj,4096>(CPtrArray<CClothObj,4096>&);
template void DeleteAll<CFixModelObj,4096>(CPtrArray<CFixModelObj,4096>&);
template<class T,int N>void FreeAll(CPtrArray<T,N>&a){for(int i=0;i<a.Count();i++)MEMFREE(a[i]);a.Clear();}
template void FreeAll<UI80,4096>(CPtrArray<UI80,4096>&);
}
