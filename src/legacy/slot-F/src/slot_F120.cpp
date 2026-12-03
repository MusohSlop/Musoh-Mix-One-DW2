#pragma interface
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92];public:virtual ~CClothObj();};
#else
class CClothObj{char pad[92];public:virtual ~CClothObj();};
#endif
class CEulerInteraction {public:virtual ~CEulerInteraction();};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CVector3N{void*data,*end;int count;public:~CVector3N();};
class CDiagonalHalfProjectionMatrix3N{void*data,*end;int count;public:~CDiagonalHalfProjectionMatrix3N();};
#else
class CVector3N{char data[12];public:~CVector3N();};
class CDiagonalHalfProjectionMatrix3N{char data[12];public:~CDiagonalHalfProjectionMatrix3N();};
#endif
namespace CU{template<class T,int N>class CPtrArray{T*items[N];int count;T**first,**last;public:~CPtrArray();int Count(){return count;}T**begin(){return first=items;}T**end(){return last=items+count;}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CEulerClothObj:public CClothObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad[0]; void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[20]; void *dw2_p80b8[4096]; char dw2_pad_c0b8[4]; void *dw2_pc0bc[2]; char dw2_pad_c0c4[12]; char dw2_ac0d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));CVector3N vector;CDiagonalHalfProjectionMatrix3N matrix;CU::CPtrArray<CEulerInteraction,4096> interactions;public:~CEulerClothObj();};
#else
class CEulerClothObj:public CClothObj {char pad[0xc0d0-96];CVector3N vector;CDiagonalHalfProjectionMatrix3N matrix;CU::CPtrArray<CEulerInteraction,4096> interactions;public:~CEulerClothObj();};
#endif
CEulerClothObj::~CEulerClothObj(){for(CEulerInteraction**p=interactions.end();p!=interactions.begin();){delete *--p;}interactions.Clear();}
