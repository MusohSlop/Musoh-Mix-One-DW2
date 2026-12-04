typedef unsigned int U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* (a texture's register block: a GIF tag, then TEXFLUSH, TEX1, TEX0, MIPTBP1, MIPTBP2, as (value, address) pairs) */
static void RegEnvLate(const void*a){d2_tag(0,0);d2_ads((const d2_u64*)((const char*)a+16),5);d2_tag_end();}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{void*header;char pad[8];unsigned flags;char pad2[12];char frames[2][128];}Texture;
typedef struct{Texture*textures[4096];char pad[0x8030];short current,frame,context,bank,buffer[2],depth[2];}Manager;
#else
typedef struct{int unused[3];unsigned flags;char frames[2][112];}Texture;
typedef struct{Texture*textures[8192];char pad[24];short current,frame,context,bank,buffer[2],depth[2];}Manager;
#endif
extern U*WriteFrameBuffer__8CTexturePUiisss(Texture*,U*,int,short,short,short);
U*AddChunk__15CTextureManagerPUiii(Manager*s,U*p,int texture,int frame){if(s->current!=texture||s->frame!=frame){Texture*t=s->textures[texture];if(!(t->flags&1)){s->bank^=1;p=WriteFrameBuffer__8CTexturePUiisss(t,p,s->context,s->buffer[s->bank],s->depth[s->bank],frame);}
{char*address;s->frame=frame;s->current=texture;address=s->textures[texture]->frames[s->context];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the texture's register block the list referenced, recorded into the opening's list (port/include/dw2_draw2d.h)
   and read when it is played (RegEnvLate) */
d2_list_begin();d2_ref(address,6);d2_late(RegEnvLate,address);d2_list_end(p);}}
#else
p[0]=0x40000006;p[1]=(U)address;p+=2;*p++=0x13000000;*p++=0x50000006;}}
#endif
return p;}
