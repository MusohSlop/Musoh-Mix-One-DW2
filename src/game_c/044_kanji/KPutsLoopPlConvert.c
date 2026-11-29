#include "platform.h"
#include "044_kanji.h"
#include "069_setprim.h"

/* The GIF payload begins at 0x20. VGT_TAG selects TEX0_2, PRIM,
 * and four RGBAQ/UV/XYZ2 vertices. */
typedef struct {
    u_long64 tex0, prim;
    GsprmGourTexVtx vertex[4];
} GlyphSprite;

typedef struct LoopGlyphAnimation {
    int active, mode;
    int left, top, right, bottom;
    int extent, step, time, counter;
} LoopGlyphAnimation;

#if DW2_PLATFORM == DW2_PLATFORM_PC
/* (PC) In a wide picture the line runs across all of it: in at the picture's right edge and out at its left, not
   at the edges of the game's 640. The picture has dw2_pc_wide() columns more on each side, so the line's way is
   that much longer at both ends (here), and it is drawn that much further left (KPutsSPControlLoop, which also
   tells the renderer not to cut it at the 640). A line keeps the width it started with. */
extern int dw2_pc_wide(void);
int dw2_pc_loop_wide;
#define LOOP_SPAN (640 + 2 * (dw2_pc_loop_wide = dw2_pc_wide()))
#else
#define LOOP_SPAN 640
#endif

#if DW2_REGION >= DW2_REGION_US
/* US: no loop string is 0x80; each glyph keeps its own screen span (vertex 0 x to vertex 1 x),
   the band is measured after the glyph loop. */
#define LOOP_NO_STRING 0x80

void KPutsLoopPlConvert(int id, unsigned int time)
{
    int left;
    int top, bottom, x;
    unsigned int i;
    LoopGlyphAnimation *p;
    unsigned short loop_id = kc.loop_id;

    bottom = 0;
    top = 0;
    x = 0;
    for (i = kc.entry[id].start; i <= kc.entry[id].end; i++) {
        const GlyphSprite *glyph = (const GlyphSprite *)KspbufSelect(1, i)->vertex;
        int x0 = ((unsigned short)glyph->vertex[0].xyz.x >> 4) - gScreenX;
        int y0 = ((unsigned short)glyph->vertex[0].xyz.y >> 4) - gScreenY;
        int x1 = ((unsigned short)glyph->vertex[1].xyz.x >> 4) - gScreenX;
        int y1 = ((unsigned short)glyph->vertex[2].xyz.y >> 4) - gScreenY;
        int l, r;

        if (top == 0) {
            top = y0;
            bottom = y1;
        }
        l = x0;
        r = x1;
        x = r + 1;
        p = (LoopGlyphAnimation *)&kc.sp_anim[i][0];
        p->active = 1;
        p->mode = 6;
        p->left = l;
        p->top = top;
        p->right = r;
        p->bottom = bottom;
        p->extent = 0;
        p->step = 0;
        p->time = time;
        p->counter = 0;
    }
    if (loop_id == LOOP_NO_STRING) {
        left = x;
        x += LOOP_SPAN;
    } else {
        p = (LoopGlyphAnimation *)&kc.sp_anim[kc.entry[loop_id].start][0];
        x += LOOP_SPAN;
        left = x - (x < p->time - p->counter ? x : p->time - p->counter);
    }
    for (i = kc.entry[id].start; i <= kc.entry[id].end; i++) {
        p = (LoopGlyphAnimation *)&kc.sp_anim[i][0];
        p->extent = x;
        p->step = time ? 640 / time : 640;
        p->time = x;
        p->counter = left;
    }
}
#else
void KPutsLoopPlConvert(int id, unsigned int time)
{
    int left;
    int top, bottom, x;
    unsigned int i;
    LoopGlyphAnimation *p;
    unsigned short loop_id = kc.loop_id;

    if (loop_id == 0x100) {
        const GlyphSprite *glyph =
            (const GlyphSprite *)KspbufSelect(1, kc.entry[id].start)->vertex;

        left = ((unsigned short)glyph->vertex[0].xyz.x >> 4) - gScreenX;
    } else {
        p = (LoopGlyphAnimation *)&kc.sp_anim[kc.entry[loop_id].start][0];
        left = p->time - p->counter;
    }
    bottom = 0;
    top = 0;
    x = 0;
    for (i = kc.entry[id].start; i <= kc.entry[id].end; i++) {
        const GlyphSprite *glyph = (const GlyphSprite *)KspbufSelect(1, i)->vertex;
        int x0 = ((unsigned short)glyph->vertex[0].xyz.x >> 4) - gScreenX;
        int y0 = ((unsigned short)glyph->vertex[0].xyz.y >> 4) - gScreenY;
        int x1 = ((unsigned short)glyph->vertex[3].xyz.x >> 4) - gScreenX;
        int w = x1 - x0;
        int y1 = ((unsigned short)glyph->vertex[3].xyz.y >> 4) - gScreenY;
        int l, r;

        if (top == 0) {
            top = y0;
            bottom = y1;
        }
        l = x;
        r = l + w;
        x = r + 1;
        p = (LoopGlyphAnimation *)&kc.sp_anim[i][0];
        p->active = 1;
        p->mode = 6;
        p->left = l;
        p->top = top;
        p->right = r;
        p->bottom = bottom;
        p->extent = 0;
        p->step = 0;
        p->time = time;
        p->counter = 0;
    }
    x += LOOP_SPAN;
    left = x - (x < left ? x : left);
    for (i = kc.entry[id].start; i <= kc.entry[id].end; i++) {
        p = (LoopGlyphAnimation *)&kc.sp_anim[i][0];
        p->extent = x;
        p->step = time ? 640 / time : 640;
        p->time = x;
        p->counter = left;
    }
}
#endif
