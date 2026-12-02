typedef unsigned int U;
typedef struct{char frames[2][112];char pad[16];int texture,frame,active;}Sprite;
typedef struct{Sprite*items[4096];int count;}Array;
extern U*DisableZBuffer__2PUPUi(U*),*AddChunk__15CTextureManagerPUiii(void*,U*,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* PC: each sprite's packet (CSprite::SSpritePacket: a GIF tag, then UV, RGBAQ and XYZF2 of two corners) the list
   referenced, recorded into the opening's list (port/include/dw2_draw2d.h) and read when it is played: SPRITE,
   textured, by texels */
static void SpriteLate(const void*a){const U*w=(const U*)a;int k;d2_tag(1,0x116);for(k=0;k<2;k++){d2_p_uv(w[4+k*12],w[5+k*12]);d2_p_rgba(w[8+k*12],w[9+k*12],w[10+k*12],w[11+k*12]);d2_p_xyzf(w[12+k*12],w[13+k*12],w[14+k*12],w[15+k*12]);}d2_tag_end();}
U*RenderSprite__FPUiR15CTextureManagerRQ22CUt9CPtrArray2Z7CSpritei4096(U*p,void*textures,Array*sprites){int i;p=DisableZBuffer__2PUPUi(p);for(i=0;i<sprites->count;i++){Sprite*s=sprites->items[i];if(s->active){const U*w;p=AddChunk__15CTextureManagerPUiii(textures,p,s->texture,0);w=(const U*)s->frames[s->frame];d2_list_begin();d2_ref(w,7);d2_late(SpriteLate,w);d2_list_end(p);}}return p;}
#else
U*RenderSprite__FPUiR15CTextureManagerRQ22CUt9CPtrArray2Z7CSpritei4096(U*p,void*textures,Array*sprites){int i;p=DisableZBuffer__2PUPUi(p);for(i=0;i<sprites->count;i++){Sprite*s=sprites->items[i];if(s->active){char*frame;p=AddChunk__15CTextureManagerPUiii(textures,p,s->texture,0);frame=s->frames[s->frame];p[0]=0x40000007;p[1]=(U)frame;p[2]=0;p[3]=0x50000007;p+=4;}}return p;}
#endif
