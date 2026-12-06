typedef unsigned U;typedef unsigned long long Q;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register environments as CTexture has them (slot_A29, WriteFrameBuffer.cpp): qword-aligned on x86-64, so
   env[0] at 0x20 and env[1] at 0xa0 there (their transfer pointers 8 bytes); 16 and 0x80 on 32 bits */
struct Header{short type;};struct TexInfo{char pad[32];short tbp[6];char pad2[4];short width[6];};struct RegEnv{char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[48];Q tex0,pad1,mip1,pad2,mip2;char tail[__SIZEOF_POINTER__ == 8 ? 32 : 24];};struct Texture{Header*header;char pad[8];int flags;RegEnv env[2];};
typedef char check_regenv_size[sizeof(RegEnv) == (__SIZEOF_POINTER__ == 8 ? 0x80 : 0x70) ? 1 : -1];
#else
struct Header{short type;};struct TexInfo{char pad[32];short tbp[6];char pad2[4];short width[6];};struct RegEnv{char pad[48];Q tex0,pad1,mip1,pad2,mip2;char tail[24];};struct Texture{Header*header;char pad[8];int flags;RegEnv env[2];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a command list (port/src/render.c): what is drawn is recorded into it, nothing written into the buffer */
extern "C" void r_list_begin(void *base, unsigned int bytes);
extern "C" void r_send(int chan, const void *tag);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's sync (port/src/platform.c) */
#endif
extern "C"{int sceGsSyncPath(int,int);U*WriteFrameBuffer__8CTexturePUiisss(Texture*,U*,int,short,short,short);TexInfo*GetTexInfo__8CTexture(Texture*);void FlushCache(int),sceDmaSend(void*,void*);void*sceDmaGetChan(int);}
#define Mip(a,b,c,d,e,f) ((Q)(a)|((Q)(b)<<14)|((Q)(c)<<20)|((Q)(d)<<34)|((Q)(e)<<40)|((Q)(f)<<54))
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void WriteFrameBufferImmediate__8CTexturesss(Texture*s,short base,short clut,short frame){U buffer[256];int b;s->flags|=1;r_list_begin(buffer,sizeof buffer);U*out=WriteFrameBuffer__8CTexturePUiisss(s,buffer,0,base,clut,frame);(void)out;b=base&0x3fff;{RegEnv*env=&s->env[0];s->env[0].tex0=(s->env[0].tex0&~0x3fffULL)|b;s->env[0].tex0=(s->env[0].tex0&0xfff8001fffffffffULL)|((Q)(clut&0x3fff)<<37);if(s->header->type){TexInfo*t=GetTexInfo__8CTexture(s);env->mip1=Mip(t->tbp[0]+base,t->width[0],t->tbp[1]+base,t->width[1],t->tbp[2]+base,t->width[2]);env->mip2=Mip(t->tbp[3]+base,t->width[3],t->tbp[4]+base,t->width[4],t->tbp[5]+base,t->width[5]);}}{RegEnv*env=&s->env[1];s->env[1].tex0=(s->env[1].tex0&~0x3fffULL)|b;s->env[1].tex0=(s->env[1].tex0&0xfff8001fffffffffULL)|((Q)(clut&0x3fff)<<37);if(s->header->type){TexInfo*t=GetTexInfo__8CTexture(s);env->mip1=Mip(t->tbp[0]+base,t->width[0],t->tbp[1]+base,t->width[1],t->tbp[2]+base,t->width[2]);env->mip2=Mip(t->tbp[3]+base,t->width[3],t->tbp[4]+base,t->width[4],t->tbp[5]+base,t->width[5]);}}r_sync(0);
#else
extern "C" void WriteFrameBufferImmediate__8CTexturesss(Texture*s,short base,short clut,short frame){U buffer[256];int b;s->flags|=1;U*out=WriteFrameBuffer__8CTexturePUiisss(s,buffer,0,base,clut,frame);out[0]=0x70000000;out[1]=0;out[2]=0;out[3]=0;b=base&0x3fff;{RegEnv*env=&s->env[0];s->env[0].tex0=(s->env[0].tex0&~0x3fffULL)|b;s->env[0].tex0=(s->env[0].tex0&0xfff8001fffffffffULL)|((Q)(clut&0x3fff)<<37);if(s->header->type){TexInfo*t=GetTexInfo__8CTexture(s);env->mip1=Mip(t->tbp[0]+base,t->width[0],t->tbp[1]+base,t->width[1],t->tbp[2]+base,t->width[2]);env->mip2=Mip(t->tbp[3]+base,t->width[3],t->tbp[4]+base,t->width[4],t->tbp[5]+base,t->width[5]);}}{RegEnv*env=&s->env[1];s->env[1].tex0=(s->env[1].tex0&~0x3fffULL)|b;s->env[1].tex0=(s->env[1].tex0&0xfff8001fffffffffULL)|((Q)(clut&0x3fff)<<37);if(s->header->type){TexInfo*t=GetTexInfo__8CTexture(s);env->mip1=Mip(t->tbp[0]+base,t->width[0],t->tbp[1]+base,t->width[1],t->tbp[2]+base,t->width[2]);env->mip2=Mip(t->tbp[3]+base,t->width[3],t->tbp[4]+base,t->width[4],t->tbp[5]+base,t->width[5]);}}FlushCache(0);sceGsSyncPath(0,0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 r_send(0,buffer);}   /* (PC: the list its transfers were recorded into, played by the render thread: port/src/render.c) */
#else
 sceDmaSend(sceDmaGetChan(1),buffer);}
#endif
