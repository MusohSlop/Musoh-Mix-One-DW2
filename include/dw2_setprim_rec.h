/* dw2_setprim_rec.h: the packets of 069_setprim (GSPRM_Init*Packet; include/069_setprim.h) as the renderer's draws,
   for the PC build (port/include/dw2_draw2d.h; docs/pc_port/native/layouts/hud.md and index.md, "How a builder
   records under the PC guard").

   Every such packet is the game's own record of a 2D draw, kept in 64-bit words: an environment (seven state words
   as address and value pairs: TEX1_2, CLAMP_2, ALPHA_2, PABE, TEXA, TEST_2, DTHE), then the primitive's words. A
   builder that hands one to the frame says it here instead, word for word, in the order the packet holds them:
   - sprite (GsprmSprtPacket): TEX0_2, PRIM, RGBAQ, UV, XYZ2, UV, XYZ2;
   - tile (GsprmTilePacket): PRIM, RGBAQ, XYZ2, XYZ2;
   - Gouraud quad (GsprmGourPacket): PRIM, then RGBAQ and XYZ2 of four corners;
   - textured Gouraud quad (GsprmGourTexPacket): TEX0_2, PRIM, then RGBAQ, UV and XYZ2 of four corners;
   - a strip of n textured quads under one environment (GSPRM_InitGourTexPacket_EXT, the name letters): n times
     the textured quad's words.
   The words are read where the game keeps them (`p`: the packet's start, its environment); nothing else of the
   packet is read. */
#ifndef DW2_SETPRIM_REC_H
#define DW2_SETPRIM_REC_H
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"

static __inline__ const d2_u64 *d2s_words(const void *p)
{
    return (const d2_u64 *)p;
}

static __inline__ void d2s_env(const void *p)
{
    d2_tag(0, 0);
    d2_ads(d2s_words(p) + 2, 7);
    d2_tag_end();
}

/* the words of a sprite (SPTEX_TAG with TEX0_2 first: TEX0_2, PRIM, RGBAQ, UV, XYZ2, UV, XYZ2), from `w` */
static __inline__ void d2s_sprite_words(const d2_u64 *w)
{
    d2_word(7, w[0]);
    d2_word(0, w[1]);
    d2_word(1, w[2]);
    d2_word(3, w[3]);
    d2_word(5, w[4]);
    d2_word(3, w[5]);
    d2_word(5, w[6]);
}

static __inline__ void d2s_sprite(const void *p)
{
    d2s_env(p);
    d2_tag(0, 0);
    d2s_sprite_words(d2s_words(p) + 18);
    d2_tag_end();
}

/* the words of a flat triangle (FL3_TAG: PRIM, then RGBAQ and XYZ2 of three corners), from `w` */
static __inline__ void d2s_flat3_words(const d2_u64 *w)
{
    int i;
    d2_word(0, w[0]);
    for (i = 0; i < 3; i++) {
        d2_word(1, w[1 + i * 2]);
        d2_word(5, w[2 + i * 2]);
    }
}

/* the words of a Gouraud quad (GR_TAG: PRIM, then RGBAQ and XYZ2 of four corners), from `w` */
static __inline__ void d2s_gour_words(const d2_u64 *w)
{
    int i;
    d2_word(0, w[0]);
    for (i = 0; i < 4; i++) {
        d2_word(1, w[1 + i * 2]);
        d2_word(5, w[2 + i * 2]);
    }
}

static __inline__ void d2s_tile(const void *p)
{
    const d2_u64 *w = d2s_words(p);
    d2s_env(p);
    d2_tag(0, 0);
    d2_word(0, w[18]);
    d2_word(1, w[19]);
    d2_word(5, w[20]);
    d2_word(5, w[21]);
    d2_tag_end();
}

static __inline__ void d2s_gour(const void *p)
{
    const d2_u64 *w = d2s_words(p);
    int i;
    d2s_env(p);
    d2_tag(0, 0);
    d2_word(0, w[18]);
    for (i = 0; i < 4; i++) {
        d2_word(1, w[19 + i * 2]);
        d2_word(5, w[20 + i * 2]);
    }
    d2_tag_end();
}

/* the words of one textured quad (TEX0_2, PRIM, four corners), from `w` */
static __inline__ void d2s_gourtex_words(const d2_u64 *w)
{
    int i;
    d2_word(7, w[0]);
    d2_word(0, w[1]);
    for (i = 0; i < 4; i++) {
        d2_word(1, w[2 + i * 3]);
        d2_word(3, w[3 + i * 3]);
        d2_word(5, w[4 + i * 3]);
    }
}

/* the words of a textured triangle (GT3_TAG with TEX0_2 first: TEX0_2, PRIM, then RGBAQ, UV and XYZ2 of three
   corners), from `w` */
static __inline__ void d2s_gourtex3_words(const d2_u64 *w)
{
    int i;
    d2_word(7, w[0]);
    d2_word(0, w[1]);
    for (i = 0; i < 3; i++) {
        d2_word(1, w[2 + i * 3]);
        d2_word(3, w[3 + i * 3]);
        d2_word(5, w[4 + i * 3]);
    }
}

static __inline__ void d2s_gourtex(const void *p)
{
    d2s_env(p);
    d2_tag(0, 0);
    d2s_gourtex_words(d2s_words(p) + 18);
    d2_tag_end();
}

static __inline__ void d2s_gourtex_strip(const void *p, int n)
{
    int i;
    d2s_env(p);
    d2_tag(0, 0);
    for (i = 0; i < n; i++)
        d2s_gourtex_words(d2s_words(p) + 18 + i * 14);
    d2_tag_end();
}

/* a line strip of five points (LS5_TAG: PRIM, then RGBAQ and XYZ2 of five points; 8 quadwords with its VIF
   quadword and tag: the briefing's and the options' frames) */
static __inline__ void d2s_ref_line5(void *pk, const void *p)
{
    const d2_u64 *w = d2s_words(p) + 4;
    int i;
    d2_open(p, 8);
    d2_tag(0, 0);
    d2_word(0, w[0]);
    for (i = 0; i < 5; i++) {
        d2_word(1, w[1 + i * 2]);
        d2_word(5, w[2 + i * 2]);
    }
    d2_tag_end();
    d2_close(pk);
}

/* one Gouraud quad behind its VIF quadword and tag (7 quadwords: the briefing's background) */
static __inline__ void d2s_ref_gour(void *pk, const void *p)
{
    d2_open(p, 7);
    d2_tag(0, 0);
    d2s_gour_words(d2s_words(p) + 4);
    d2_tag_end();
    d2_close(pk);
}

/* A whole fade (015_fade's FadePacket, 11 quadwords: fade_set_alpha, fade_set_alpha_fixed): five state words
   (TEST_2, then SetAlphaEnv's ALPHA_2, PABE, TEXA, FBA_2), an empty group, the tile (PRIM, RGBAQ, two XYZ2) */
static __inline__ void d2s_ref_fade(void *pk, const void *p)
{
    const d2_u64 *w = d2s_words(p);
    d2_open(p, 11);
    d2_tag(0, 0);
    d2_ad((int)(w[5] & 0xff), w[4]);
    d2_ads(w + 6, 4);
    d2_tag_end();
    d2_tag(0, 0);
    d2_tag_end();
    d2_tag(0, 0);
    d2_word(0, w[18]);
    d2_word(1, w[19]);
    d2_word(5, w[20]);
    d2_word(5, w[21]);
    d2_tag_end();
    d2_close(pk);
}

/* Whole references of the menus' own shapes (a VIF quadword and a GIF tag, then the words), each its own recording:
   - a glyph (144 bytes: one textured quad, the menus' FontPacket, the printer's letter);
   - an environment of n state words (the menus' MenuPacket: 7). */
static __inline__ void d2s_ref_glyph(void *pk, const void *p)
{
    d2_open(p, 9);
    d2_tag(0, 0);
    d2s_gourtex_words(d2s_words(p) + 4);
    d2_tag_end();
    d2_close(pk);
}

static __inline__ void d2s_ref_env(void *pk, const void *p, int n)
{
    d2_open(p, 2 + n);
    d2_tag(0, 0);
    d2_ads(d2s_words(p) + 4, n);
    d2_tag_end();
    d2_close(pk);
}

#endif
#endif
