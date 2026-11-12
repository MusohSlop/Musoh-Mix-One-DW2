class CBaseObj{char pad[92];public:virtual ~CBaseObj();};
class CModelData{public:~CModelData();};class CMotionData{public:~CMotionData();};
namespace CU {template<class T,int N> class CPtrArray {T*items[N];int count;int pad[2];public:int Count(){return count;}T*operator[](int i){return items[i];}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};
template<class T,int N>void DeleteAll(CPtrArray<T,N>&a){for(int i=0;i<a.Count();i++)delete a[i];a.Clear();}
template void DeleteAll<CBaseObj,512>(CPtrArray<CBaseObj,512>&);
template void DeleteAll<CModelData,512>(CPtrArray<CModelData,512>&);
template void DeleteAll<CMotionData,512>(CPtrArray<CMotionData,512>&);

}
