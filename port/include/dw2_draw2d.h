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

/* DW2_D2CHECK (a measurement while the builders are rewritten): main_callback, as it sends a frame */
void d2_check_sent(int again);


/* the frame's packets (gVif1Packet, gPacket: gif 0 or 1) begun and ended (port/src/draw2d.c) */
void d2_packet_init(void *pk, void *base, int gif);
void d2_packet_reset(void *pk, int gif);
void d2_packet_end(void *pk);

/* a DMA channel's handle for the opening's code: a control word nothing reads (port/src/draw2d.c); the sends are
   render.c's r_send(chan, list): 0 the VIF1 channel, 1 the GIF channel */
void *d2_channel(int id);
void r_send(int chan, const void *tag);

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

/* a 64-bit XYZ2 word from its parts */
#define D2_XYZ(x, y, z) ((d2_u64)(unsigned short)(x) | (d2_u64)(unsigned short)(y) << 16 | (d2_u64)(unsigned int)(z) << 32)

#ifdef __cplusplus
}
#endif
#endif
