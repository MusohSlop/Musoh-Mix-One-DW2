#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92];public:virtual ~CBaseObj();};
#else
class CBaseObj{char pad[92];public:virtual ~CBaseObj();};
#endif
class CModelData{public:~CModelData();};class CMotionData{public:~CMotionData();};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;void*pad[2];public:int Count(){return count;}T*operator[](int i){return items[i];}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};
#else
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;int pad[2];public:int Count(){return count;}T*operator[](int i){return items[i];}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};
#endif
template<class T,int N>void DeleteAll(CPtrArray<T,N>&a){for(int i=0;i<a.Count();i++)delete a[i];a.Clear();}
template void DeleteAll<CBaseObj,512>(CPtrArray<CBaseObj,512>&);
template void DeleteAll<CModelData,512>(CPtrArray<CModelData,512>&);
template void DeleteAll<CMotionData,512>(CPtrArray<CMotionData,512>&);

}
