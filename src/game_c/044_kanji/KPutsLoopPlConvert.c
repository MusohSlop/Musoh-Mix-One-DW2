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
        const LoopGlyphAnimation *a =
            (const LoopGlyphAnimation *)&kc.sp_anim[kc.entry[loop_id].start][0];

        left = a->time - a->counter;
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
        int l;

        if (top == 0) {
            top = y0;
            bottom = y1;
        }
        l = x, x = l + w + 1;
        p = (LoopGlyphAnimation *)&kc.sp_anim[i][0];
        p->time = time;
        p->active = 1;
        p->left = l;
        p->right = l + w;
        p->top = top;
        p->mode = 6;
        p->bottom = bottom;
        p->extent = 0;
        p->step = 0;
        p->counter = 0;
    }
    x += 640;
    left = x - (x < left ? x : left);
    for (i = kc.entry[id].start; i <= kc.entry[id].end; i++) {
        p = (LoopGlyphAnimation *)&kc.sp_anim[i][0];
        p->extent = x;
        p->step = time ? 640 / time : 640;
        p->time = x;
        p->counter = left;
    }
}
