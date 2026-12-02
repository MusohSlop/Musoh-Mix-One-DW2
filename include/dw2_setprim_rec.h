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
static __inline__ void d2s_sprite_words_tex(const d2_u64 *w, int tex0)
{
    d2_word(tex0, w[0]);
    d2_word(0, w[1]);
    d2_word(1, w[2]);
    d2_word(3, w[3]);
    d2_word(5, w[4]);
    d2_word(3, w[5]);
    d2_word(5, w[6]);
}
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

/* An effect sheet's packet (029_effect's SheetPacket, 9 quadwords: SHEET_TAG, PRIM, TEX0_2, then ST, RGBAQ and XYZF2 of four
   corners, the first two XYZF3: they close no triangle) */
static __inline__ void d2s_ref_sheet(void *pk, const void *p)
{
    const d2_u64 *w = d2s_words(p) + 4;
    int i;
    d2_open(p, 9);
    d2_tag(0, 0);
    d2_word(0, w[0]);
    d2_word(7, w[1]);
    for (i = 0; i < 4; i++) {
        d2_word(2, w[2 + i * 3]);
        d2_word(1, w[3 + i * 3]);
        d2_word(i < 2 ? 0xc : 0x4, w[4 + i * 3]);
    }
    d2_tag_end();
    d2_close(pk);
}

/* a register packet (VIF quadword, tag, one A+D write: 3 quadwords) sent with `value` in place of its data: for a
   packet the game writes again after referencing it, with the value it has when the frame is sent */
static __inline__ void d2s_ref_reg_as(void *pk, const void *p, d2_u64 value)
{
    d2_open(p, 3);
    d2_tag(0, 0);
    d2_ad((int)(d2s_words(p)[5] & 0xff), value);
    d2_tag_end();
    d2_close(pk);
}

/* a round shadow (039_shadow's ShadowPacket, 22 quadwords, InitShadow's tag: a fan with PRIM given in the tag, then ten
   packed RGBAQ and XYZF2 quadwords) */
static __inline__ void d2s_ref_shadow(void *pk, const void *p)
{
    const unsigned int *q = (const unsigned int *)p;
    int i;
    d2_open(p, 22);
    d2_tag(1, 0x2136c0000000800aULL >> 47 & 0x7ff);
    for (i = 0; i < 10; i++) {
        d2_rgba_packed(q + (2 + i * 2) * 4);
        d2_xyz_packed(4, q + (3 + i * 2) * 4);
    }
    d2_tag_end();
    d2_close(pk);
}

/* the depth reset of the briefing map (020_stage's Brief_stgenv, init_renew_zbuff_env: 6 quadwords): TEST_2, then a tile
   (PRIM, RGBAQ, two XYZ2) */
static __inline__ void d2s_ref_zbuff(void *pk, const void *p)
{
    const d2_u64 *w = d2s_words(p);
    d2_open(p, 6);
    d2_tag(0, 0);
    d2_ad((int)(w[5] & 0xff), w[4]);
    d2_tag_end();
    d2_tag(0, 0);
    d2_word(0, w[8]);
    d2_word(1, w[9]);
    d2_word(5, w[10]);
    d2_word(5, w[11]);
    d2_tag_end();
    d2_close(pk);
}

/* n Gouraud quads under one GR_TAG behind a VIF quadword (the stage-clear pages' panels: n 2 or 3) */
static __inline__ void d2s_ref_gours(void *pk, const void *p, int n)
{
    const d2_u64 *w = d2s_words(p) + 4;
    int i;
    d2_open(p, 2 + n * 5);
    d2_tag(0, 0);
    for (i = 0; i < n; i++)
        d2s_gour_words(w + i * 10);
    d2_tag_end();
    d2_close(pk);
}

/* a stage-clear page's packet: VIF quadword, then groups each under its own tag: `ns` sprites (SPTEX_TAG with TEX0_2,
   8 words each) and `ng` Gouraud quads, in the order `sprites_first` says (stgclear0: 192 sprites then 6 quads;
   stgclear2: 3 quads then 18 sprites) */
static __inline__ void d2s_ref_page(void *pk, const void *p, int qwc, int sprites_first, int ns, int ng)
{
    const d2_u64 *w = d2s_words(p) + 2;
    int i, g;
    d2_open(p, qwc);
    for (g = 0; g < 2; g++) {
        d2_tag(0, 0);
        w += 2;
        if ((g == 0) == (sprites_first != 0))
            for (i = 0; i < ns; i++, w += 8)
                d2s_sprite_words(w);
        else
            for (i = 0; i < ng; i++, w += 10)
                d2s_gour_words(w);
        d2_tag_end();
    }
    d2_close(pk);
}

/* a weapon trail (033_locus's packet, InitLocusData: 108 quadwords): three state words (TEX0_2, ALPHA_2, TEST_2), then a strip
   with PRIM in its tag and 34 packed vertices: STQ, RGBAQ, XYZ2. The PRIM is the one value read from a tag word: the
   game keeps it there (InitLocusData writes it, set_locus_tex_on sets and clears its texture bit) */
static __inline__ void d2s_ref_locus(void *pk, const void *p)
{
    const unsigned int *q = (const unsigned int *)p + 4 * 6;
    int i;
    d2_open(p, 108);
    d2_tag(0, 0);
    d2_ads(d2s_words(p) + 4, 3);
    d2_tag_end();
    d2_tag(1, d2s_words(p)[10] >> 47 & 0x7ff);   /* (PRIM where the game keeps it: set_locus_tex_on turns its TME on and off) */
    for (i = 0; i < 34; i++, q += 12) {
        float s, t, w;
        __builtin_memcpy(&s, q, 4);
        __builtin_memcpy(&t, q + 1, 4);
        __builtin_memcpy(&w, q + 2, 4);
        d2_st(s, t, w, 1);
        d2_rgba_packed(q + 4);
        d2_xyz_packed(5, q + 8);
    }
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

/* the state words of such an environment, inside a recording (a block that copies them) */
static __inline__ void d2s_env_words(const void *p, int n)
{
    d2_tag(0, 0);
    d2_ads(d2s_words(p) + 4, n);
    d2_tag_end();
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
