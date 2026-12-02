typedef unsigned U;
struct PacketBlock { U words[64]; };
extern PacketBlock g_displayList;
class CScene00 { public: U*RenderScene(U*); };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* PC: the loading picture recorded into the opening's list (port/include/dw2_draw2d.h) as OnHandleVSync records it:
   its texture's three drawing-state words (kept in g_displayList: SetupOpeningTexture), then g_sprite (a textured,
   blended triangle strip by texels; per corner UV, RGBAQ, XYZF2, read when the list is played) */
struct Vertex00 { int u, v, pad0, pad1; int color[4]; int x, y, z, w; };
struct Sprite00 { unsigned long long tag, regs; Vertex00 vertex[4]; };
extern Sprite00 g_sprite;
static void LoadingSprite(const void*){int i;d2_tag(1,0x15c);for(i=0;i<4;i++){const Vertex00*v=&g_sprite.vertex[i];d2_p_uv(v->u,v->v);d2_p_rgba(v->color[0],v->color[1],v->color[2],v->color[3]);d2_p_xyzf(v->x,v->y,v->z,v->w);}d2_tag_end();}
U*CScene00::RenderScene(U*p){d2_list_begin();d2_direct();d2_tag(0,0);d2_ads((const d2_u64*)&g_displayList,3);d2_tag_end();d2_ref(&g_sprite,13);d2_late(LoadingSprite,0);d2_list_end(p);return p;}
#else
U*CScene00::RenderScene(U*p){PacketBlock*cursor=(PacketBlock*)p;*cursor++=g_displayList;return (U*)cursor;}
#endif
