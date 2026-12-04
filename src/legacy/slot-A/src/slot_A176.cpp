typedef unsigned int u32;typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void*memset(void*,int,__SIZE_TYPE__);
#else
extern "C" void*memset(void*,int,unsigned);
#endif
struct Display{int width,height,cx,cy;};extern "C" Display*g_pDisplayInfo;
struct Rect{int x,y,right,bottom;Rect(){}};
static inline Rect MakeScreen(int x,int y,int right,int bottom){Rect r;r.x=(g_pDisplayInfo->cx-g_pDisplayInfo->width/2+x)<<4;r.y=(g_pDisplayInfo->cy-g_pDisplayInfo->height/2+y)<<4;r.right=(g_pDisplayInfo->cx-g_pDisplayInfo->width/2+right)<<4;r.bottom=(g_pDisplayInfo->cy-g_pDisplayInfo->height/2+bottom)<<4;return r;}
struct Vertex{int u,v,pad[6],x,y,z,w;};struct Sprite{u64 tag,regs;Vertex v[4];void SetUV(const int*r){v[0].u=r[0]<<4;v[0].v=r[1]<<4;v[1].u=r[2]<<4;v[1].v=r[1]<<4;v[2].u=r[0]<<4;v[2].v=r[3]<<4;v[3].u=r[2]<<4;v[3].v=r[3]<<4;}void SetPos(const Rect&r){v[0].x=r.x;v[0].y=r.y;v[1].x=r.right;v[1].y=r.y;v[2].x=r.x;v[2].y=r.bottom;v[3].x=r.right;v[3].y=r.bottom;}};
extern "C" void Init__13SSpritePacket(Sprite*);
namespace FU{class CFile{char bytes[32];int count;public:virtual ~CFile();CFile(){memset(bytes,0,32);count=0;}};}
extern Sprite g_sprite;extern FU::CFile g_fileLoading,g_fileMain;
inline void*operator new(unsigned,void*p){return p;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* (PC: no GIF tag: the loading sprite is recorded by field, OnHandleVSync__Fi.cpp LoadingSprite, its primitive named
   there) */
extern "C" void _GLOBAL_$I$g_sprite(){int uv[4]={0,0,512,64};g_sprite.SetUV(uv);Init__13SSpritePacket(&g_sprite);Rect screen;screen=MakeScreen(64,88,uv[2]+64,uv[3]/2+88);g_sprite.SetPos(screen);new(&g_fileLoading)FU::CFile;new(&g_fileMain)FU::CFile;}
#else
extern "C" void _GLOBAL_$I$g_sprite(){int uv[4]={0,0,512,64};g_sprite.tag=0x30ae400000008004ULL;g_sprite.regs=0x413;g_sprite.SetUV(uv);Init__13SSpritePacket(&g_sprite);Rect screen;screen=MakeScreen(64,88,uv[2]+64,uv[3]/2+88);g_sprite.SetPos(screen);new(&g_fileLoading)FU::CFile;new(&g_fileMain)FU::CFile;}
#endif
