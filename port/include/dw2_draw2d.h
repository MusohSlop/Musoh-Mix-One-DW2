/* dw2_draw2d.h: the game's 2D builders record their draws as renderer calls (PC build only; native plan Step 6,
   lane native-libs; docs/pc_port/native/layouts/index.md, "How a builder records under the PC guard").

   On the PS2 a 2D builder writes a packet for the drawing chip (a GIF tag, then register writes) and hands it to
   the frame by reference (sceVif1PkRef). Under the PC guard the builder says the same things as calls instead,
   in the order its packet held them, and the calls become the renderer's draws (dw2_render.h): a drawing-state
   word goes into the material or the drawing state (r_material_word, r_state_word), a vertex's colour,
   texture coordinate and position into a vertex (r_vertex), and a run of vertices with the material given since
   the last one into an r_draw. What is recorded plays where the reference would have been in the frame
   (r_record_begin, r_record_mark).

   The order of the calls decides where a draw ends, as the packet's layout did: d2_ad (a state word given on its
   own), d2_prim and d2_tag end the draw before them; d2_tag_end ends the draw a group of register writes made.
   Fields of the material not given stay as the draw before left them (dw2_render.h). */
#ifndef DW2_DRAW2D_H
#define DW2_DRAW2D_H

typedef unsigned long long d2_u64;
#ifdef __cplusplus
extern "C" {
#endif

/* a recording of draws of the game's buffer `object` (qwc: its size in quadwords, what the renderer names the
   draws by: the same buffer from frame to frame; the HUD's corners in widescreen are found by it) */
void d2_open(const void *object, unsigned int qwc);
/* the same for a packet of the GIF channel (a sceGifPacket: the frame's gPacket) */
void d2_close_gif(void *pk);
/* the same for drawing data the frame's packet held itself (a DIRECT block written into it): no object named */
void d2_open_inline(void);
/* the source the draws are of is none from here (what the list did after a reference the game wrote itself: the far
   scene's) */
void d2_source_none(void *pk);
/* the draws recorded since d2_open play where the frame's packet `pk` (a sceVif1Packet) is written up to */
void d2_close(void *pk);
/* a second block of drawing data in the same recording (the vertex state starts again: colour 0, Q 1) */
void d2_block(void);

/* The attract opening's display lists (port/src/draw2d.c): a recording begins (d2_list_begin), each block of drawing
   data the list held is said as a block referenced where the game keeps it (d2_ref: named by its address, `qwc` its
   size) or one in the list itself (d2_direct), an image's texels as d2_image (read when played; qwc: quadwords), and
   d2_list_end puts the recording where the list is written up to (`at`). */
void d2_list_begin(void);
void d2_ref(const void *data, unsigned int qwc);
void d2_direct(void);
void d2_image(const void *texels, unsigned int qwc);
void d2_list_end(const void *at);
/* a referenced block whose data the game may still change before the list is played (the DMA read it then): fn(arg)
   says its contents with the calls below when the list is played, on the render thread (after d2_ref) */
void d2_late(void (*fn)(const void *), const void *arg);

/* a group of register writes begins (its primitive given with it when pre is 1) and ends */
void d2_tag(int pre, d2_u64 prim);
void d2_tag_end(void);

/* a drawing-state word given as an address and a value (the game's "A+D" pairs, register numbers as the game's
   data holds them) */
void d2_ad(int reg, d2_u64 value);
/* a list of such pairs as the game keeps them: value, address, value, address ... (n pairs) */
void d2_ads(const d2_u64 *pairs, int n);

/* a vertex's parts, as a group of register writes gives them. `packed`: 1 when the game wrote them a quadword
   each (32-bit fields), 0 as 64-bit words */
void d2_prim(d2_u64 prim);
void d2_rgbaq(unsigned int rgba, float q, int with_q);      /* with_q: a 64-bit RGBAQ word carries Q */
void d2_rgba_packed(const unsigned int c[4]);                /* a packed RGBAQ quadword: R, G, B, A a word each */
void d2_st(float s, float t, float q, int with_q);          /* with_q: a packed ST quadword carries Q */
void d2_uv(d2_u64 uv);                                       /* UV as the register holds it (sixteenths) */
void d2_xyz(int reg, d2_u64 xyz);                           /* XYZF2 (4), XYZ2 (5), XYZF3 (0xc), XYZ3 (0xd) */
void d2_xyz_packed(int reg, const unsigned int c[4]);       /* a packed XYZ(F)2 quadword: x, y, z, f (ADC bit 15 of w) */
void d2_word(int reg, d2_u64 value);                        /* any other register of a group (TEX0, CLAMP, FOG ...) */


/* the frame's packets (gVif1Packet, gPacket: gif 0 or 1) begun and ended (port/src/draw2d.c) */
void d2_packet_init(void *pk, void *base, int gif);
void d2_packet_reset(void *pk, int gif);
void d2_packet_end(void *pk);

/* a DMA channel's handle for the opening's code: a control word nothing reads (port/src/draw2d.c); the sends are
   render.c's r_send(chan, list): 0 the VIF1 channel, 1 the GIF channel */
void *d2_channel(int id);
void r_send(int chan, const void *tag);
/* the entries of the frame's command list kept for the packet that begins at `base` (render.c): 0, nothing to send */
int r_list_entries(const void *base);

/* Room in the frame's packet (a sceVif1Packet: its first member is where it is written up to) for data the port's native
   programs read when the frame is played (port/src/native_stage.c: a stage job's set-up, a cells batch): `words`
   32-bit words, as the stage builders reserved them. The packet is the natives' job storage until they keep their
   data another way (lane native-libs' hand-back). */
static __inline__ void *d2_reserve(void *pk, int words)
{
    unsigned int **cur = (unsigned int **)pk, *p = *cur;
    *cur = p + words;
    return p;
}

/* a block of n drawing-state words (value, address pairs) in the opening's list itself, at `at` */
static __inline__ void d2_list_ads(const void *at, const d2_u64 *pairs, int n)
{
    d2_list_begin();
    d2_direct();
    d2_tag(0, 0);
    d2_ads(pairs, n);
    d2_tag_end();
    d2_list_end(at);
}

/* a vertex's parts as the game writes them into packed quadwords, a word each: RGBAQ (R, G, B, A), UV (U, V in
   sixteenths of a texel), XYZF2 (X, Y, Z, F: x and y in sixteenths of a pixel; z and the fog four bits up; bit 15 of
   the fourth word, no triangle ends here), XYZ2 (X, Y, Z) */
static __inline__ void d2_p_rgba(unsigned int r, unsigned int g, unsigned int b, unsigned int a)
{
    unsigned int c[4];
    c[0] = r; c[1] = g; c[2] = b; c[3] = a;
    d2_rgba_packed(c);
}
static __inline__ void d2_p_uv(unsigned int u, unsigned int v)
{
    d2_uv((u & 0x3fff) | (d2_u64)(v & 0x3fff) << 16);
}
static __inline__ void d2_p_xyzf(unsigned int x, unsigned int y, unsigned int z, unsigned int f)
{
    unsigned int c[4];
    c[0] = x; c[1] = y; c[2] = z; c[3] = f;
    d2_xyz_packed(4, c);
}
static __inline__ void d2_p_xyz(unsigned int x, unsigned int y, unsigned int z, unsigned int w)
{
    unsigned int c[4];
    c[0] = x; c[1] = y; c[2] = z; c[3] = w;
    d2_xyz_packed(5, c);
}

/* a 64-bit XYZ2 word from its parts */
#define D2_XYZ(x, y, z) ((d2_u64)(unsigned short)(x) | (d2_u64)(unsigned short)(y) << 16 | (d2_u64)(unsigned int)(z) << 32)

#ifdef __cplusplus
}
#endif
#endif
