/* dw2_render.h: the renderer the game's PC code and the port's native drawing call (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 0.1; docs/pc_port/native/render.md).

   A draw is a material and a list of vertices. Calls come from any one thread at a time (the game thread, or the
   thread that reads the game's drawing stream); each takes effect in order with everything drawn before it.

   While the packet path still draws part of every frame, the renderer's draws go into the same queue as the
   packets (port/src/render.c) and the drawing thread plays them where they stand (port/src/render_gpu.c). A field of the
   material that is not given (R_SET_*) stays as the draw before left it, as the game's drawing state does. */
#ifndef DW2_RENDER_H
#define DW2_RENDER_H
#ifdef __cplusplus
extern "C" {
#endif

/* A vertex. x, y: the game's drawing coordinates in pixels (the drawing area's origin is taken off them: r_origin);
   z: projected depth, larger nearer. Keep fractions until the D32 buffer. rgba: R in the low
   byte, 0x80 full; u, v, q: the texture coordinate as a fraction of the texture's size (u / q, v / q), or in
   texels when the material says R_TEXELS; fog: 0 (all fog) to 255 (none). `skip`: 1 when the vertex only
   carries the strip on (the triangle it ends is not drawn). */
typedef struct r_vertex {
    float x, y, z;
    unsigned int rgba;
    float u, v, q;
    unsigned char fog, skip, stage, pad; /* stage: projected terrain, including CPU-clipped triangles */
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
#if __SIZEOF_POINTER__ == 8
    /* (64-bit: at the 32-bit program's offset, 4-aligned, so that the material is the same bytes in both programs
       and DW2_SENDHASH compares their commands across widths) */
    unsigned long long sampler __attribute__((packed, aligned(4)));
#else
    unsigned long long sampler;
#endif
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

/* Textures.
   - The game's own textures are named by the descriptor its data and packets hold for them (r_texture_game): the
     TEX0 word the game computes, which says at which block its loader put the texels and the palette, and how it
     reads them. Since Step 5 that name is looked up in the texture table the game's loaders fill when they load
     (port/src/texstore.c, docs/pc_port/native/textures.md): texels and palettes decoded at load, never read from
     the GS model's memory (but for the pictures of render targets a texture shows: the crystals, CEffect2D, the
     grey-out). A texture drawn with several palettes is decoded once per palette (on the CPU, as before: the
     filtering of decoded colours stays the host's, as Daniel's pixel-identical decision needs).
   - r_texture_create makes a texture from w x h pixels (R in the low byte, alpha 0x80 opaque: the game's scale;
     up to 1024 x 1024); r_texture_update replaces a rectangle of them; r_texture_free gives the handle back. A
     material names the handle (R_SET_TEXTURE). An update takes effect in order with the draws: draws recorded
     before it keep the pixels they were recorded with. */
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
void r_object(__UINTPTR_TYPE__ id, unsigned int size);       /* (id: an address, whole; size: above bit 24 a
                                                                 wide picture's mark, draw2d.c dw2_gpu_wide_mark) */

/* a draw: the material's given fields, then the vertices (prim's vertex queue goes on from the draw before when
   R_SET_PRIM is not given, as a strip that goes on) */
void r_draw(const r_material *m, const r_vertex *v, int n);

/* Skinned batches the GPU computes (port/src/native_model.c, with EVERY UNIT DRAWN or NO FOG: dw2_host.h
   dw2_gpu_skin): a unit's block (qwc quadwords, r_skin_unit), then each batch of its model by the batch's quadwords
   in the model file (`bytes` of them at `mesh`; kind 0 a body, 1 a weapon on the rows of `bone`), drawn with the
   its two state pairs and primitive as a draw of `count` vertices would be. */
void r_skin_unit(const void *block, unsigned int qwc, const void *slot, const void *model, unsigned int serial);
void r_skin(const void *mesh, unsigned int bytes, unsigned int count, unsigned int kind, unsigned int bone,
            const unsigned long long *pairs, unsigned int prim);

/* Common model material, already adjusted for the unit's palette. Keep the
   descriptor itself, avoiding a round trip through the shared handle table. */
typedef struct r_skin_item {
    unsigned long long mesh, wrap, descriptor;
    unsigned short bytes, count, flags, bone;
} r_skin_item;
enum { R_SK_CONTEXT = 1 << 11, R_SK_PALETTE = 1 << 12, R_SK_WEAPON = 1 << 13,
       R_SK_STAGE = 1 << 14,
       R_SK_MAX = sizeof(void *) == 8 ? 256 : 64, R_SK_SLOTS = 512 };
typedef struct r_skin_list {
    unsigned int header[8];
    r_skin_item rows[R_SK_MAX];
} r_skin_list;
void r_skin_list_send(r_skin_list *list, unsigned int count);
#if __SIZEOF_POINTER__ == 8
void r_skin_cell(__UINTPTR_TYPE__ name, unsigned int size, const void *block, unsigned int qwc,
                 r_skin_list *list, unsigned int count);
#endif
void r_skin_template(r_skin_list *list, unsigned int count, unsigned int slot);

/* the renderer takes draws now (the GPU renderer runs, and the port's native drawing is on) */
int r_ready(void);

/* The game's drawing state as its data holds it: a 64-bit word of the PS2 drawing chip's state, by its number,
   into a material (1), or 0 for a word that is no part of one; r_state_word sends such a word on its own (the
   drawing area, its origin and clip, the dither, a transfer's set-up), in order with the draws. */
int r_material_word(r_material *m, int reg, unsigned long long value);
void r_state_word(int reg, unsigned long long value);

/* The drawing state that is no part of a material, by name (Step 6): what r_state_word reads out of such a word.
   `set` says which group the call gives (R_ST_*); the groups of one set-up go to `setup` (0 or 1), as a
   material's do. */
enum {
    R_ST_TARGET = 1,        /* target: base (2048-pixel units), width (64-pixel units), format, mask (bits kept) */
    R_ST_DEPTH = 2,         /* depth: base, format (0-3: 32, 24, 16, 16S), nowrite */
    R_ST_SCISSOR = 4,       /* scissor: x0, x1, y0, y1, inclusive */
    R_ST_ORIGIN = 8,        /* origin: x, y in sixteenths of a pixel (what is taken off the vertices) */
    R_ST_TEXALPHA = 16,     /* the alpha of 24- and 16-bit texels: ta0, ta1, and aem (black is transparent) */
    R_ST_FOGCOL = 32,       /* fog colour */
    R_ST_DITHER = 64,       /* dither on */
    R_ST_COLCLAMP = 128,    /* colour clamped (not wrapped) */
    R_ST_PABE = 256,        /* blending only where the source alpha's top bit is set */
    R_ST_PRMODE = 512,      /* prim attributes used when prim_from_mode (the fields of a material's R_SET_PRIM) */
    R_ST_PRMODECONT = 1024, /* 1: a draw's attributes come with its prim, 0: from R_ST_PRMODE */
    R_ST_CLUTLINE = 2048,   /* where a CSM2 palette is a line: clut_width, clut_u, clut_v */
    R_ST_XFER_BUF = 4096,   /* a transfer's buffers: from/to base (256-byte blocks), width, format */
    R_ST_XFER_POS = 8192,   /* its rectangles' corners */
    R_ST_XFER_SIZE = 16384, /* its size, and the tag a loader gave it (port/src/texstore.c) */
    R_ST_XFER_START = 32768, /* it starts: direction 0 to the drawing memory, 2 inside it */
    R_ST_FINISH = 65536,    /* the game's FINISH and SIGNAL events */
    R_ST_SIGNAL = 131072,
    R_ST_NOTHING = 262144,  /* a word with no part here (a texture flush, levels' bases, ...): the state is read again */
    R_ST_COLOUR = 524288,   /* a vertex's colour and Q, given on their own */
    R_ST_TEXCOORD = 1048576, /* its S and T */
    R_ST_TEXELS = 2097152,  /* its U and V (sixteenths of a texel) */
    R_ST_VERTEX = 4194304,  /* a vertex on its own: x, y (sixteenths), z, fog, kick (0: no triangle ends there) */
    R_ST_FOG = 8388608,     /* a vertex's fog given on its own (unused by the drawing) */
    R_ST_UNKNOWN = 16777216 /* a word the renderer does not know (`reg`): counted */
};
typedef struct r_state {
    unsigned int set, setup, reg;
    unsigned int target_base, target_width, target_format, target_mask;
    unsigned int depth_base, depth_format, depth_nowrite;
    unsigned int scissor[4];
    int origin_x, origin_y;
    unsigned int ta0, ta1, aem, fogcol, dither, colclamp, pabe;
    unsigned char prim, gouraud, textured, fog, blend_on, antialias, texels, context;
    unsigned int prim_from_mode, clut_width, clut_u, clut_v;
    unsigned int from_base, from_width, from_format, to_base, to_width, to_format;
    unsigned int from_x, from_y, to_x, to_y, w, h, tag, dir;
    unsigned int rgba, s, t, q, u, v;               /* (s, t, q: a float's bits) */
    unsigned int x, y, z, f, kick;
} r_state;
void r_state_set(const r_state *s);

/* n drawing-state words as the game's records keep them, (value, address) pairs (register numbers as the game's data
   holds them): each into a material or the drawing state, in order with the draws */
void r_state_pairs(const unsigned long long *pairs, unsigned int n);

/* The game thread's draws, kept for the frame's command list: from r_record_begin, the calls are kept; r_record_mark
   adds them to the list of the game's packet (a sceVif1Packet or sceGifPacket: where it is written up to), r_record_at
   to the list holding the place `at` (the opening's display lists), and they are drawn where they stand when the list
   is played (port/src/render.c). Nothing is written into the packet. r_record_cancel drops what was kept since
   r_record_begin. */
void r_record_begin(void);
void r_record_mark(void *vif1_packet);
void r_record_at(const void *at);
void r_record_cancel(void);

/* ---------------------------------------------------------------- the display (Step 6; port/src/display.c)

   What the screen shows: two pictures (screen 0 and screen 1), each a rectangle of a buffer placed on the screen and
   magnified, the first mixed over the second; whether the screen is interlaced, and whether each field is a whole
   picture. The game shows screen 1 (its double buffer, swapped every vertical blank); screen 0 and the write-back of
   it into a buffer are the feedback blur's (docs/pc_port/native/effects/feedback_blur.md: drawn as the PS2 shows it
   since Daniel's decision of 2026-12-02). It takes effect at once, not in the order of the draws: the screen
   changes when the game says, ahead of the drawing still queued (the render thread reads it as it shows a frame).
   The feedback's part also goes to the drawing in order when the double buffer turns (r_display_feedback, below),
   so the frame that turn ends is mixed as the game asked.

   The game's records of its display (the display halves of its double buffers, the feedback's) hold the words of
   the PS2's display set-up, a layout the game's own code reads and writes: r_display_word reads one by what it is
   into the named state (as r_state_word does for the drawing state), r_display_put a whole display record. */
typedef struct r_screen {
    unsigned int base, width, format;       /* the buffer shown: base (2048-pixel units), width (64 pixels), format */
    unsigned int x, y;                      /* the picture's corner in it */
    unsigned int dx, dy;                    /* where it starts on the screen (the screen's clock units; lines) */
    unsigned int magh, magv;                /* magnified (minus 1) */
    unsigned int w, h;                      /* its size on the screen, minus 1 (clock units; lines) */
} r_screen;
typedef struct r_display {
    unsigned int on[2];                     /* screen 0 and screen 1 shown */
    unsigned int mix_fixed, alpha_out, mix_bg, alpha;  /* screen 0 over 1: by `alpha` (mix_fixed) or its pixels' alpha;
                                               which alpha is kept; mixed with the background colour */
    unsigned int interlace, field_frames;   /* interlaced; each field a whole picture */
    unsigned int bgcolor;
    r_screen screen[2];
    /* the write-back of the mixed picture into a buffer (the feedback blur) */
    unsigned int wb_on, wb_base, wb_width, wb_from, wb_field, wb_alpha, wb_colour;
    unsigned int wb_x, wb_y, wb_smph, wb_smpv, wb_w, wb_h;
} r_display;
extern r_display r_display_state;           /* (the render thread reads it as it shows a frame) */
enum { R_DW_MODE = 1,                       /* the screens shown and how they mix */
       R_DW_INTERLACE,                      /* interlace and field mode */
       R_DW_BUFFER0, R_DW_RECT0,            /* screen 0: its buffer, its rectangle on the screen */
       R_DW_BUFFER1, R_DW_RECT1,            /* screen 1 */
       R_DW_BACKGROUND,
       R_DW_WB_BUFFER, R_DW_WB_RECT, R_DW_WB_ON };   /* the write-back */

void r_display_word(int what, unsigned long long value);
void r_display_put(const void *record);     /* mode, interlace, screen 1's buffer and rectangle, background (5 words) */
/* the feedback's mix and write-back (flags: 1 screen 0 mixed, 2 by the fixed alpha, 4 written back, the alpha in
   bits 8-15; the blocks screen 0 reads and the write-back writes) to the drawing, in order (display.c calls it) */
void r_display_feedback(unsigned int flags, unsigned int read_block, unsigned int write_block);
int r_display_field(void);                  /* the field the screen shows now (0 or 1; platform.c) */
int r_callback_field(unsigned int counter); /* the field ending at this frame callback */
int r_vsync(void);                          /* wait for the next vertical blank; the field then (platform.c) */
int r_sync(int mode);                       /* 0: wait until everything sent is drawn; 1: whether something is not
                                               yet (platform.c) */

/* The display's mode (the game's start-up: interlaced, NTSC or PAL, a frame per field), as the game's records of it
   are made from it (r_dbuff_init); mode 1 changes nothing. */
void r_display_reset(int mode, int interlace, int out_mode, int frame_mode);
extern short r_display_interlace, r_display_out_mode, r_display_frame_mode;

/* The game's double buffers: two display records and two drawing set-ups (the game's layout: its code reads and
   changes their words, port/src/display.c). r_dbuff_init fills one (with both of the drawing set-ups, the game's;
   r_dbuff1_init the opening's, with the first only); r_dbuff_swap shows record `id` and sends its drawing set-up.
   r_half_offset gives a drawing set-up record (the first or the second, r_half_offset2) its origin: the screen's
   centre, half a line lower for the second field. */
void r_dbuff_init(void *db, short psm, short w, short h, short ztest, short zpsm, short clear);
void r_dbuff1_init(void *db, short psm, short w, short h, short ztest, short zpsm, short clear);
int r_dbuff_swap(void *db, int id);
int r_dbuff1_swap(void *db, int id);
void r_half_offset(void *draw, short centre_x, short centre_y, short half);
void r_half_offset2(void *draw, short centre_x, short centre_y, short half);

/* A drawing set-up the game sends on its own (its double buffer's: r_dbuff_swap; the frame's dither: set_dimx; a
   register write: SetGsRegster): n drawing-state words as (value, address) pairs, read when the piece is played, and
   with has_prim the primitive it starts (`prim`: the PRIM register's value). Images: a load's set-up record
   (r_image_load_init: where in which buffer, w x h; 6 quadwords, the four transfer words in quadwords 1-4) and the load
   of `texels` with it; a store's record and the rectangle it names read back into `dst`, as the buffer stores it. */
int r_draw_state(const void *pairs, unsigned int n, int has_prim, unsigned int prim);
int r_image_load_init(void *record, short base, short width, short format, short x, short y, short w, short h);
int r_image_load(const void *record, const void *texels);
int r_image_store_init(void *record, short base, short width, short format, short x, short y, short w, short h);
int r_image_store(const void *record, void *dst);

#ifdef __cplusplus
}
#endif
#endif
