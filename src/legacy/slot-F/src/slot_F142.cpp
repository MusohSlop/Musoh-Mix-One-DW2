#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#pragma interface
typedef unsigned U;typedef unsigned long long U64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {void*memset(void*,int,__SIZE_TYPE__),*malloc(unsigned);void MEMFREE(void*),exit(int),FlushCache(int);int sceGsSyncPath(int,int);extern int _2FU$SECTOR_SIZE;int OpenB__Q22FU5CFilePCc(void*,const char*),GetSectorSize__Q22FU5CFile(void*);void ReadB__Q22FU5CFilePvUiUi(void*,void*,unsigned,unsigned);int Init__15CTextureManagerii(void*,int,int),AddTextureFromFTX__15CTextureManagerPUI80(void*,void*);void FixTexture__15CTextureManageri(void*,int);}
#else
extern "C" {void*memset(void*,int,unsigned),*malloc(unsigned);void MEMFREE(void*),exit(int),FlushCache(int);int sceGsSyncPath(int,int);extern int _2FU$SECTOR_SIZE;int OpenB__Q22FU5CFilePCc(void*,const char*),GetSectorSize__Q22FU5CFile(void*);void ReadB__Q22FU5CFilePvUiUi(void*,void*,unsigned,unsigned);int Init__15CTextureManagerii(void*,int,int),AddTextureFromFTX__15CTextureManagerPUI80(void*,void*);void FixTexture__15CTextureManageri(void*,int);}
#endif
struct File{char data[40];};extern File g_fileLoading;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: CTexture's register environment where its class has it (WriteFrameBuffer.cpp's RegEnv: 0x20 in 64-bit, the
   header pointer 8 bytes and the environment 16-aligned): read 16 bytes early, the loading picture's first word was
   the environment's tag and its texture word was not set (the opening's title not drawn) */
struct Texture{char head[__SIZEOF_POINTER__ == 8 ? 32 : 16];U64 regs[8];};
#else
struct Texture{char head[16];U64 regs[8];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the array's 4096 pointers are 32768 bytes; all of them cleared, as on the PS2 */
struct Array{Texture*items[4096];int count;void*pad[2];Array(){memset(items,0,sizeof items);count=0;}};
#else
struct Array{Texture*items[4096];int count;void*pad[2];Array(){memset(items,0,16384);count=0;}};
#endif
#else
struct Array{Texture*items[4096];int count,pad[2];Array(){memset(items,0,16384);count=0;}};
#endif
class CTextureManager{public:Array textures,files;short current,frame,context,bank,buffer[2],depth[2];virtual~CTextureManager();CTextureManager(){buffer[0]=buffer[1]=0;}};
struct Vertex{int u,v,pad[2],color[4],x,y,z,w;};struct Sprite{U64 tag,regs;Vertex v[4];};extern Sprite g_sprite;extern U g_displayList[];
static inline void InitColor(Sprite*s){unsigned char c[4];memset(c,0,4);c[3]=127;for(int i=0;i<4;i++){s->v[0].color[i]=c[i];s->v[1].color[i]=c[i];s->v[2].color[i]=c[i];s->v[3].color[i]=c[i];}}
static inline U*AddEnv(U*p,U64*src){*(U64*)p=0x1000000000008003ULL;*(U64*)(p+2)=14;U64*dst=(U64*)(p+4);p+=16;dst[0]=src[2];dst[1]=src[3];dst[2]=src[4];dst[3]=src[5];dst[4]=src[6];dst[5]=src[7];return p;}
extern "C" int SetupOpeningTexture__Fv(){
 if(!OpenB__Q22FU5CFilePCc(&g_fileLoading,"DATA\\LOAD.FTX"))return 0;
 int sectors=GetSectorSize__Q22FU5CFile(&g_fileLoading);void*data=malloc(_2FU$SECTOR_SIZE*sectors);if(!data)return 0;
 ReadB__Q22FU5CFilePvUiUi(&g_fileLoading,data,0,sectors);
 CTextureManager textures;
 Init__15CTextureManagerii(&textures,13440,16384);
 if(!AddTextureFromFTX__15CTextureManagerPUI80(&textures,data))exit(0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 FixTexture__15CTextureManageri(&textures,0);r_sync(0);
#else
 FixTexture__15CTextureManageri(&textures,0);FlushCache(0);sceGsSyncPath(0,0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: g_displayList keeps the picture's three drawing-state words (value, address: its texture's TEX0 and sampling),
    which CScene00::RenderScene and OnHandleVSync record with g_sprite (no DMA, VIF or GIF words) */
 {U64*d=(U64*)g_displayList;U64*src=textures.textures.items[0]->regs;d[0]=src[2];d[1]=src[3];d[2]=src[4];d[3]=src[5];d[4]=src[6];d[5]=src[7];}
 InitColor(&g_sprite);
 r_sync(0);MEMFREE(data);return 1;
#else
 U*p=g_displayList;p[0]=0x10000004;p[1]=0;p+=2;*p++=0x13000000;*p++=0x50000004;
 p=AddEnv(p,textures.textures.items[0]->regs);
 InitColor(&g_sprite);
 p[0]=0x4000000d;p[1]=(U)&g_sprite;p+=2;*p++=0;*p++=0x5000000d;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#else
 p[0]=0x70000000;p[1]=0;p[2]=0;p[3]=0;FlushCache(0);sceGsSyncPath(0,0);MEMFREE(data);return 1;
#endif
}
