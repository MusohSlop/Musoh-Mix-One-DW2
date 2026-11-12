#pragma interface
class CClothObj{char pad[92];public:virtual ~CClothObj();};
class CEulerInteraction {public:virtual ~CEulerInteraction();};
class CVector3N{char data[12];public:~CVector3N();};
class CDiagonalHalfProjectionMatrix3N{char data[12];public:~CDiagonalHalfProjectionMatrix3N();};
namespace CU{template<class T,int N>class CPtrArray{T*items[N];int count;T**first,**last;public:~CPtrArray();int Count(){return count;}T**begin(){return first=items;}T**end(){return last=items+count;}void Clear(){if(Count()>0){int n=Count();T**p=items;do{*p++=0;}while(--n);}count=0;}};}
class CEulerClothObj:public CClothObj {char pad[0xc0d0-96];CVector3N vector;CDiagonalHalfProjectionMatrix3N matrix;CU::CPtrArray<CEulerInteraction,4096> interactions;public:~CEulerClothObj();};
CEulerClothObj::~CEulerClothObj(){for(CEulerInteraction**p=interactions.end();p!=interactions.begin();){delete *--p;}interactions.Clear();}
