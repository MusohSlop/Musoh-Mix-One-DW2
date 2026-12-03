#pragma interface
extern "C" void MEMFREE(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CClothObj{public:class CClothPrim{public:void*material;void*buffers[2];~CClothPrim();};};
#else
class CClothObj{public:class CClothPrim{public:int material;void*buffers[2];~CClothPrim();};};
#endif
CClothObj::CClothPrim::~CClothPrim(){for(int i=2;i>0;){--i;MEMFREE(buffers[i]);}}
