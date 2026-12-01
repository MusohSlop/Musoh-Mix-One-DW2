/* dw2_render.h: the renderer the game's PC code and the port's native drawing call (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 0.1; docs/pc_port/native/render.md).

   A draw is a material and a list of vertices. Calls come from any one thread at a time (the game thread, or the
   thread that reads the game's drawing stream); each takes effect in order with everything drawn before it.

   While the packet path still draws part of every frame, the renderer's draws go into the same queue as the
   packets (port/src/render.c) and the GS thread plays them where they stand (gs_gpu.h, g_render). A field of the
   material that is not given (R_SET_*) stays as the draw before left it, as the game's drawing state does. */
#ifndef DW2_RENDER_H
#define DW2_RENDER_H

/* A vertex. x, y: the game's drawing coordinates in pixels (the drawing area's origin is taken off them: r_origin);
   z: the game's depth, larger nearer, until the renderer gets a float projection (Step 6); rgba: R in the low
   byte, 0x80 full; u, v, q: the texture coordinate as a fraction of the texture's size (u / q, v / q), or in
   texels when the material says R_TEXELS; fog: 0 (all fog) to 255 (none). `skip`: 1 when the vertex only
   carries the strip on (the triangle it ends is not drawn). */
typedef struct r_vertex {
    float x, y;
    unsigned int z, rgba;
    float u, v, q;
    unsigned char fog, skip, pad[2];
} r_vertex;

enum r_prim { R_POINTS, R_LINES, R_LINE_STRIP, R_TRIANGLES, R_TRIANGLE_STRIP, R_TRIANGLE_FAN, R_SPRITES };

/* colour = (A - B) x C / 128 + D */
enum r_blend_term { R_SRC = 0, R_DST = 1, R_ZERO = 2 };
enum r_blend_scale { R_SRC_ALPHA = 0, R_DST_ALPHA = 1, R_FIXED = 2 };
enum r_test { R_NEVER = 0, R_ALWAYS = 1, R_LESS = 2, R_LEQUAL = 3, R_EQUAL = 4, R_GEQUAL = 5, R_GREATER = 6,
              R_NOTEQUAL = 7 };
/* what a pixel that fails the alpha test still writes */
enum r_fail { R_FAIL_NOTHING = 0, R_FAIL_COLOUR = 1, R_FAIL_DEPTH = 2, R_FAIL_RGB = 3 };
/* the texel's part: modulate (colour x texel / 128), decal (the texel), highlight, highlight 2 */
enum r_texfunc { R_MODULATE = 0, R_DECAL = 1, R_HIGHLIGHT = 2, R_HIGHLIGHT2 = 3 };
enum r_wrap { R_REPEAT = 0, R_CLAMP = 1, R_REGION_CLAMP = 2, R_REGION_REPEAT = 3 };
/* depth tests: R_NEVER, R_ALWAYS, R_GEQUAL, R_GREATER (larger is nearer) */

enum {
    R_SET_PRIM = 1,         /* prim, gouraud, textured, fog, blend_on, texels, antialias, context */
    R_SET_TEXTURE = 2,      /* texture, texfunc, texture_alpha */
    R_SET_SAMPLER = 4,      /* the texture's filtering and levels (sampler) */
    R_SET_WRAP = 8,         /* wrap_u, wrap_v, region */
    R_SET_BLEND = 16,       /* blend_a .. blend_d, blend_fixed */
    R_SET_TESTS = 32,       /* alpha test, destination alpha test, depth test */
    R_SET_ALPHA_BIT = 64,   /* alpha_bit */
    R_SET_PALETTE = 128,    /* palette: another palette (and texel format) for the texture already set */
    R_SET_REREAD = 256,     /* the texture pixels may have changed since they were last read: read them again */
};

typedef struct r_material {
    unsigned int set;                               /* R_SET_*: the fields given */
    /* R_SET_PRIM */
    unsigned char prim, gouraud, textured, fog, blend_on, texels, antialias, context;
    /* R_SET_TEXTURE: a handle (r_texture_*), and how the texel is used */
    int texture;
    unsigned char texfunc, texture_alpha;           /* texture_alpha 0: the texel's alpha is 0x80 (RGB) */
    /* R_SET_SAMPLER: filtering. Bits as the game's data holds them: 5 linear when magnified, 6-8 when reduced, 0
       level of detail by Q, 2-4 levels, 9 automatic base, 19-20 the level's shift, 32-43 its bias */
    unsigned long long sampler;
    /* R_SET_WRAP */
    unsigned char wrap_u, wrap_v;
    unsigned short region[4];                       /* u0 u1 v0 v1 (clamp) or mask, fix (repeat) */
    /* R_SET_BLEND */
    unsigned char blend_a, blend_b, blend_c, blend_d, blend_fixed;
    /* R_SET_TESTS */
    unsigned char atest_on, atest, atest_ref, atest_fail;
    unsigned char dtest_on, dtest_one;              /* destination alpha test: pass when its bit is 1 (or 0) */
    unsigned char ztest_on, ztest;
    /* R_SET_ALPHA_BIT: 1 sets the top bit of every written pixel's alpha */
    unsigned char alpha_bit;
    /* which of the game's two drawing set-ups (each with its own target and state) the fields other than
       R_SET_PRIM's go to; R_SET_PRIM's `context` chooses the one a draw uses */
    /* R_SET_PALETTE: a handle of r_texture_game; its format and palette replace the texture's */
    int palette;
    unsigned char setup;
} r_material;

/* Textures. During the packet period a texture is also named by the descriptor the game's data holds for it
   (r_texture_game): the 64-bit word that says where the game put its pixels and palette, and how it reads them.
   Step 5 replaces those with r_texture_create on the decoded pixels. */
int r_texture_game(unsigned long long descriptor);
int r_texture_create(int w, int h, const unsigned int *rgba);
void r_texture_update(int handle, int x, int y, int w, int h, const unsigned int *rgba);
void r_texture_free(int handle);

/* the drawing area's origin in the game's drawing coordinates (the packet period: as the game's drawing state
   has it, R_ORIGIN_GAME) */
#define R_ORIGIN_GAME (-1.0e30f)
void r_origin(float x, float y);

/* What the draws after this are of: `id` names it, the same thing from one tick to the next (a model's block, a
   stage block, a sprite's owner), with the size of its data, so pictures between two ticks can move it. */
void r_object(unsigned int id, unsigned int size);

/* a draw: the material's given fields, then the vertices (prim's vertex queue goes on from the draw before when
   R_SET_PRIM is not given, as a strip that goes on) */
void r_draw(const r_material *m, const r_vertex *v, int n);

/* the renderer takes draws now (the GPU renderer runs, and the port's native drawing is on) */
int r_ready(void);

/* The game's drawing state as its data holds it: a 64-bit word of the PS2 drawing chip's state, by its number,
   into a material (1), or 0 for a word that is no part of one; r_state_word sends such a word on its own (the
   drawing area, its origin and clip, the dither, a transfer's set-up), in order with the draws. */
int r_material_word(r_material *m, int reg, unsigned long long value);
void r_state_word(int reg, unsigned long long value);

/* The game thread's draws, while the frame is still a chain of packets: from r_record_begin, the calls are kept;
   r_record_mark puts a mark where they go into the game's VIF packet (a sceVif1Packet), and they are drawn when
   the stream reaches it. r_record_cancel drops what was kept since r_record_begin. */
void r_record_begin(void);
void r_record_mark(void *vif1_packet);
void r_record_cancel(void);

#endif
