#include "region.h"
#include "ee_macros.h"
typedef unsigned int u32;
typedef unsigned long long u64;
struct Vertex { int u, v, pad0, pad1; int color[4]; int x, y, z, w; };
struct Sprite { u64 tag, regs; Vertex vertex[4]; };
struct PacketBlock { u32 words[64]; };
struct GsDBuff { char disp[0x60]; char draw0[0xf0]; char draw1[0xf0]; };
extern "C" {
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSwapDBuff(GsDBuff *db, int id);
void sceGsSetHalfOffset(void *draw, short centerx, short centery, short half);
void iFlushCache(int);
void sceDmaSend(void *channel, void *tag);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the list the loading picture is recorded into (port/src/render.c) */
extern "C" void r_list_begin(void *base, unsigned int bytes);
extern "C" void r_send(int chan, const void *tag);
#endif
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#include "dw2_draw2d.h"
#endif
extern Sprite g_sprite;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: g_sprite as the list referenced it: a textured, blended triangle strip by texels; per corner UV, RGBAQ, XYZF2 */
static void LoadingSprite(const void *)
{
    d2_tag(1, 0x15c);
    for (int i = 0; i < 4; i++) {
        const Vertex *v = &g_sprite.vertex[i];
        d2_p_uv(v->u, v->v);
        d2_p_rgba(v->color[0], v->color[1], v->color[2], v->color[3]);
        d2_p_xyzf(v->x, v->y, v->z, v->w);
    }
    d2_tag_end();
}
#endif
extern PacketBlock g_displayList;
extern GsDBuff g_gsDBuff;
extern int g_nActiveBuff, g_nFadeIn, g_nFadeOut, g_nFadeStep;
extern void *g_pDmaVif;

static inline void add_colors(int *a, int *b, int *c, int *d, int step)
{
    int i;
    for (i = 0; i < 3; i++) { a[i] += step; b[i] += step; c[i] += step; d[i] += step; }
}
static inline void sub_colors(int *a, int *b, int *c, int *d, int step)
{
    int i;
    for (i = 0; i < 3; i++) { a[i] -= step; b[i] -= step; c[i] -= step; d[i] -= step; }
}

int OnHandleVSync(int cause)
{
    if (cause == 2) {
        Sprite *sprite;
        int active;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);                  /* PC: the renderer's display (port/src/display.c) */
        r_dbuff1_swap(&g_gsDBuff, g_nActiveBuff);
#else
        sceGsSyncPath(0, 0);
        sceGsSwapDBuff(&g_gsDBuff, g_nActiveBuff);
#endif
        sprite = &g_sprite;
        if (g_nFadeIn) {
            active = g_nActiveBuff;
            add_colors(sprite->vertex[0].color, sprite->vertex[1].color, sprite->vertex[2].color, sprite->vertex[3].color, g_nFadeStep);
        } else {
            active = g_nActiveBuff;
            if (g_nFadeOut)
                sub_colors(sprite->vertex[0].color, sprite->vertex[1].color, sprite->vertex[2].color, sprite->vertex[3].color, g_nFadeStep);
        }
        {
            char *draw = active ? g_gsDBuff.draw0 : g_gsDBuff.draw1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            short field = r_display_field();
            r_half_offset(draw, 2048, 2048, field);
#else
            short field = (*(volatile u64 *)0x12001000 >> 13) & 1;
            sceGsSetHalfOffset(draw, 2048, 2048, field);
#endif
        }
        g_nActiveBuff ^= 1;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        iFlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0, 0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: the loading picture recorded into the list named by g_displayList (port/include/dw2_draw2d.h): its
           texture's three drawing-state words (kept there: SetupOpeningTexture), then g_sprite (a textured, blended
           triangle strip by texels; per corner UV, RGBAQ, XYZF2), played by the render thread (port/src/render.c) */
        r_list_begin(&g_displayList, 256);
        d2_list_begin();
        d2_direct();
        d2_tag(0, 0);
        d2_ads((const d2_u64 *)&g_displayList, 3);
        d2_tag_end();
        d2_ref(&g_sprite, 13);
        d2_late(LoadingSprite, 0);   /* (read when played, as the DMA read it: the main loop changes its colours too) */
        d2_list_end(&g_displayList);
        r_send(0, &g_displayList);
#else
        sceDmaSend(g_pDmaVif, &g_displayList);
#endif
    }
#if DW2_REGION >= DW2_REGION_US
    EE_EI(); /* SLUS_200.79: EI() before the return */
#endif
    return -1;
}
