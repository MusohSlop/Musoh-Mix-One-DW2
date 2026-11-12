extern "C" void MEMFREE(void *);
struct CVector { float values[4]; };
struct CHalfProjectionMatrix { float values[8]; };
template<class T> class _CVector {
    T *begin_,*end_,*capacity_;
public:
    ~_CVector() {
        for(T *p=begin_;p!=end_;p++) p->~T();
        MEMFREE(begin_);
    }
};
template class _CVector<CVector>;
template class _CVector<CHalfProjectionMatrix>;
class CCollisionObject;
class CEulerInteraction;
class CClothObj { public:class CClothPrim; };
namespace CU {
    template<class T,int N> class CPtrArray {
        T *entries[N];
        int count;
    public:
        ~CPtrArray() {
            for(int i=0;i<count;i++) entries[i]=0;
            count=0;
        }
    };
}
template class CU::CPtrArray<CCollisionObject,4096>;
template class CU::CPtrArray<CEulerInteraction,4096>;
template class CU::CPtrArray<CClothObj::CClothPrim,4096>;
