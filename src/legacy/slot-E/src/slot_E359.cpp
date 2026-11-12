#pragma interface
extern "C" void MEMFREE(void*);
class CClothObj{public:class CClothPrim{public:int material;void*buffers[2];~CClothPrim();};};
CClothObj::CClothPrim::~CClothPrim(){for(int i=2;i>0;){--i;MEMFREE(buffers[i]);}}
