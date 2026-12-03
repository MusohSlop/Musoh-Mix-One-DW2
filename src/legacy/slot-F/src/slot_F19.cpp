extern "C" void MEMFREE(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CLightModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:class CEnvelopePrim {void*dw2_p0,*dw2_p4;char header[8];void* data[2];public:~CEnvelopePrim();};};
#else
class CLightModelObj {public:class CEnvelopePrim {char header[16];void* data[2];public:~CEnvelopePrim();};};
#endif
CLightModelObj::CEnvelopePrim::~CEnvelopePrim(){for(int i=0;i<2;i++)if(data[i])MEMFREE(data[i]);}
