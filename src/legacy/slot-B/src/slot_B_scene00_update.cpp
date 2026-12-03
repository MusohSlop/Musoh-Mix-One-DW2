typedef unsigned int u32;typedef unsigned long long u64;
struct Vertex {int u,v,pad0,pad1;int color[4];int x,y,z,w;};
struct Sprite {u64 tag,regs;Vertex vertex[4];};
namespace FU {class CFile {char bytes[32];int count;public:virtual ~CFile();int IsExecuting();void Read(void*,u32,u32);};}
struct LoadRange {u32 offset,count;};
extern Sprite g_sprite;extern FU::CFile g_fileMain;extern LoadRange g_sdfRange[];
extern int g_nFadeIn,g_nFadeOut,g_nFadeStep,g_nLoadRangeNum,g_nLoadCount;
extern unsigned char*g_pCurrentArena;
void SetFadeOut(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CScene00 {void*unknown;int state;public:void SetupObjects();int Update();};
#else
class CScene00 {int unknown,state;public:void SetupObjects();int Update();};
#endif
static inline void add_colors(int*a,int*b,int*c,int*d,int step){int i;for(i=0;i<3;i++){a[i]+=step;b[i]+=step;c[i]+=step;d[i]+=step;}}
static inline void sub_colors(int*a,int*b,int*c,int*d,int step){int i;for(i=0;i<3;i++){a[i]-=step;b[i]-=step;c[i]-=step;d[i]-=step;}}
int CScene00::Update(){
 if(g_nFadeIn|g_nFadeOut){
  Sprite*sprite=&g_sprite;
  if(g_nFadeIn)add_colors(sprite->vertex[0].color,sprite->vertex[1].color,sprite->vertex[2].color,sprite->vertex[3].color,g_nFadeStep);
  else if(g_nFadeOut)sub_colors(sprite->vertex[0].color,sprite->vertex[1].color,sprite->vertex[2].color,sprite->vertex[3].color,g_nFadeStep);
 }
 FU::CFile*file=&g_fileMain;
 switch(state){
 case 0:
  if(!file->IsExecuting()){
   int old=g_nLoadCount++;
   if(g_nLoadRangeNum<g_nLoadCount){state=1;return 1;}
   u32 count=g_sdfRange[old].count;
   u32 bytes=count*2048;
   file->Read(g_pCurrentArena,g_sdfRange[old].offset,count);
   g_pCurrentArena+=bytes;
  }
  if(g_nFadeIn)g_nFadeIn--;
  return 1;
 case 1:SetupObjects();SetFadeOut(60);state=2;
 case 2:if(g_nFadeOut){g_nFadeOut--;return 1;}
 default:state=3;return 0;
 }
}
