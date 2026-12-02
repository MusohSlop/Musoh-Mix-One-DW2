class CTexture{public:struct SRegEnv{char data[112];SRegEnv();};int a,b,c,flags;SRegEnv env[2];CTexture(){a=0;c=0;b=0;flags=0;}~CTexture();};
struct Manager{CTexture*items[4096];int count;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {void Trace__FPCce(const char*,...);unsigned char Create__8CTexturePUI80b(CTexture*,void*,bool);}   /* as defined */
#else
extern "C" {void Trace__FPCce(const char*,...);int Create__8CTexturePUI80b(CTexture*,void*,bool);}
#endif
typedef unsigned int UI80 __attribute__((mode(TI)));
extern "C" int AddTextureFromFTX__15CTextureManagerPUI80(Manager*s,UI80*data){unsigned*header=(unsigned*)data;Trace__FPCce("(CTextureManager::AddTextureFromFTX) Packed Texture Num = %d\n",header[0]);for(unsigned i=0;i<header[0];i++){CTexture*t=new CTexture;if(!t)return 0;if(!Create__8CTexturePUI80b(t,data+header[i+1],true)){delete t;return 0;}s->items[s->count++]=t;}return 1;}
