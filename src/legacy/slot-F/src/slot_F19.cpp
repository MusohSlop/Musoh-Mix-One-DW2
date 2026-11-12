extern "C" void MEMFREE(void*);
class CLightModelObj {public:class CEnvelopePrim {char header[16];void* data[2];public:~CEnvelopePrim();};};
CLightModelObj::CEnvelopePrim::~CEnvelopePrim(){for(int i=0;i<2;i++)if(data[i])MEMFREE(data[i]);}
