/* port/src/display.c: the display (native plan Step 6; port/include/dw2_render.h, "the display").

   What the screen shows is named state here (r_display_state): which of the two screens are on and how they mix,
   interlace and field mode, each screen's buffer and its rectangle on the screen, the write-back of the feedback
   blur. The game says it through these calls under its PC guard (its double-buffer swap in the vertical-blank
   handlers, the opening's, the feedback's); the render thread reads it when it shows a frame (render_gpu.c). No
   register page is mapped for it any more (it was the PS2's at 0x12000000).

   The game keeps its display and drawing set-ups in records of its own (its double buffers: two display records
   and two or four drawing set-ups, include/194_graphdev.h's layout, which the game's code reads and changes word by
   word: SetGraphicMode, main_callback, the feedback, the opening). Those records hold the words of the PS2's display
   and drawing set-up, as the game's data holds them elsewhere (the documented exception, as for r_state_word): the
   port fills them as the SDK's library did (r_dbuff_init and the rest below, from its matched source in
   src/library/194-214_graphdev, so every word is what the library wrote), and reads them by name where they take
   effect: r_display_put for a display record, the drawing set-up through the renderer's state words (render.c,
   r_draw_state, with the number of words the record holds: the places of the library's GIF tags are left empty). */
#include "dw2_render.h"
#include "pc_mods.h"

typedef unsigned int u32;
typedef unsigned long long u64;
void dw2_log(const char *a, const char *b);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);

r_display r_display_state;

static u32 bits(u64 v, int lo, int n) { return (u32)((v >> lo) & ((1ull << n) - 1)); }

/* a word of the game's display records, by what it is */
void r_display_word(int what, unsigned long long v)
{
    r_display *d = &r_display_state;
    r_screen *s;
    switch (what) {
    case R_DW_MODE:
        d->on[0] = bits(v, 0, 1); d->on[1] = bits(v, 1, 1);
        d->mix_fixed = bits(v, 5, 1); d->alpha_out = bits(v, 6, 1); d->mix_bg = bits(v, 7, 1); d->alpha = bits(v, 8, 8);
        break;
    case R_DW_INTERLACE:
        d->interlace = bits(v, 0, 1); d->field_frames = bits(v, 1, 1);
        break;
    case R_DW_BUFFER0: case R_DW_BUFFER1:
        s = &d->screen[what == R_DW_BUFFER1];
        s->base = bits(v, 0, 9); s->width = bits(v, 9, 6); s->format = bits(v, 15, 5);
        s->x = bits(v, 32, 11); s->y = bits(v, 43, 11);
        break;
    case R_DW_RECT0: case R_DW_RECT1:
        s = &d->screen[what == R_DW_RECT1];
        s->dx = bits(v, 0, 12); s->dy = bits(v, 12, 11); s->magh = bits(v, 23, 4); s->magv = bits(v, 27, 2);
        s->w = bits(v, 32, 12); s->h = bits(v, 44, 11);
        break;
    case R_DW_BACKGROUND:
        d->bgcolor = bits(v, 0, 24);
        break;
    case R_DW_WB_BUFFER:
        d->wb_base = bits(v, 0, 14); d->wb_width = bits(v, 14, 6); d->wb_from = bits(v, 20, 2);
        d->wb_field = bits(v, 22, 1); d->wb_alpha = bits(v, 23, 2); d->wb_colour = bits(v, 25, 2);
        break;
    case R_DW_WB_RECT:
        d->wb_x = bits(v, 0, 12); d->wb_y = bits(v, 12, 11); d->wb_smph = bits(v, 23, 4); d->wb_smpv = bits(v, 27, 2);
        d->wb_w = bits(v, 32, 12); d->wb_h = bits(v, 44, 11);
        break;
    case R_DW_WB_ON:
        d->wb_on = bits(v, 0, 1);
        break;
    }
}

/* a display record of the game's (mode, interlace, buffer, rectangle, background): the screen the game shows */
void r_display_put(const void *record)
{
    const u64 *w = (const u64 *)record;
    r_display_word(R_DW_MODE, w[0]);
    r_display_word(R_DW_INTERLACE, w[1]);
    r_display_word(R_DW_BUFFER1, w[2]);
    r_display_word(R_DW_RECT1, w[3]);
    r_display_word(R_DW_BACKGROUND, w[4]);
}

/* ---------------------------------------------------------------- the display's mode */

/* interlaced, the screen's standard (2 NTSC, 3 PAL), each field a whole picture: as the SDK starts them */
short r_display_interlace = 1, r_display_out_mode = 2, r_display_frame_mode = 1;

void r_display_reset(int mode, int interlace, int out_mode, int frame_mode)
{
    if (mode != 0)
        return;                               /* (a flush of the drawing: there is nothing to flush) */
    r_display_interlace = (short)interlace;
    r_display_out_mode = (short)out_mode;
    r_display_frame_mode = frame_mode != 0;
}

/* ---------------------------------------------------------------- the game's double buffers

   The records' words, as the library's sceGsSetDefDispEnv, sceGsSetDefDrawEnv(2), sceGsSetDefClear and
   sceGsSetDefDBuff(Dc) wrote them (a bit field of the library's left the rest of its word as it was: kept so). */

/* the depth buffer's place: after the two pictures, in 2048-pixel units (sceGszbufaddr) */
static short zbuf_base(int psm, short w, short h)
{
    int fbw = (w + 63) / 64, fbh = (psm & 2) ? (h + 63) / 64 : (h + 31) / 32;
    if (r_display_interlace == 1 && r_display_frame_mode == 0)
        return (short)(fbw * fbh);
    return (short)(fbw * fbh * 2);
}

static u64 sx(int v) { return (u64)(long long)v; }      /* (the library's u_long casts of ints: sign-extended) */

/* a display record: screen on, its buffer at 0, w x h of the game's pixels magnified to the screen (dx, dy) */
static void disp_init(u64 *d, short psm, short w, short h, short dx, short dy)
{
    int magh = (2560 + w - 1) / w;
    d[0] = 0x66;                             /* screen 1 on, mixed by the fixed alpha, its alpha kept */
    d[1] = r_display_interlace ? (r_display_frame_mode ? 3 : 1) : 2;
    d[2] = (u64)(psm & 0xf) << 15 | (u64)(((w + 63) >> 6) & 0x3f) << 9;
    if (r_display_out_mode == 2 || r_display_out_mode == 3) {
        int x0 = r_display_out_mode == 2 ? 636 : 676, y0 = r_display_out_mode == 2 ? 50 : 72, hh = h;
        if (r_display_interlace == 1)
            hh = r_display_frame_mode ? h * 2 : h;
        else
            y0 = r_display_out_mode == 2 ? 25 : 36;
        d[3] = sx(magh - 1) << 23 | sx(0) << 27 | sx(hh - 1) << 44 | sx((dx * magh + x0) & 0xfff) |
               sx((y0 + dy) & 0xfff) << 12 | sx(magh * w - 1) << 32;
    } else {
        char line[64];
        snprintf(line, sizeof line, "%d", r_display_out_mode);
        dw2_log("display: a screen standard the game's records do not know: ", line);
    }
    d[4] = 0;
}

/* a drawing set-up record (the first set-up's, or the second's): its target and depth buffer, origin, scissor, the
   prim attributes with the prim, colours clamped, dither for 16 bits, the depth test */
static void draw_init(u64 *d, int second, short psm, short w, short h, short ztest, short zpsm)
{
    d[1] = second ? 0x4d : 0x4c;
    d[0] = (u64)((second ? (w >> 6) : ((w + 63) >> 6)) & 0x3f) << 16 | (u64)(psm & 0xf) << 24;
    d[3] = second ? 0x4f : 0x4e;
    d[2] = sx(zbuf_base(psm, w, h)) | (u64)(zpsm & 0xf) << 24 | (u64)(ztest == 0) << 32;
    d[5] = second ? 0x19 : 0x18;
    d[4] = (2048 - sx(w >> 1)) << 4 | ((2048 - sx(h >> 1)) << 4) << 32;
    d[7] = second ? 0x41 : 0x40;
    d[6] = sx(w - 1) << 16 | sx(h - 1) << 48;
    d[9] = 0x1a;
    d[8] |= 1;
    d[11] = 0x46;
    d[10] |= 1;
    d[13] = 0x45;
    d[12] = (d[12] & ~1ull) | (u64)((psm & 2) != 0);
    d[15] = second ? 0x48 : 0x47;
    d[14] = ztest ? (1ull << 16 | (u64)(ztest & 3) << 17) : (1ull << 16 | 1ull << 17);
}

/* the clear at the start of a frame: a sprite over the picture, depth test always then the set-up's */
static void clear_init(u64 *c, short ztest, short x, short y, short w, short h)
{
    c[1] = 0x47;
    c[0] = 1ull << 16 | 1ull << 17;
    c[3] = 0x00;
    c[2] = 6;
    c[5] = 0x01;
    c[4] = (u64)0x3f800000 << 32;
    c[7] = 0x05;
    c[6] = sx(x << 4) | sx(y << 4) << 16;
    c[9] = 0x05;
    c[8] = sx((x + w) << 4) | sx((y + h) << 4) << 16;
    c[11] = 0x47;
    c[10] = ztest ? (1ull << 16 | (u64)(ztest & 3) << 17) : (1ull << 16 | 1ull << 17);
}

/* The number of drawing-state words a double buffer's record holds per picture (the set-ups' and, with the clear, the
   clear's: 16 or 22; the opening's 8 or 14), by record: what its tag counted in the library's layout, said here by
   name. The tag's place (a quadword before the words) is left empty. */
static struct { const void *db; u32 words; } dbs[8];
static void words_put(const void *db, u32 words, u64 *tag0, u64 *tag1)
{
    int k;
    for (k = 0; k < 8 && dbs[k].db && dbs[k].db != db; k++)
        ;
    if (k == 8) {
        dw2_log("display: ", "more than 8 double buffers: the oldest forgotten");
        k = 7;
    }
    dbs[k].db = db;
    dbs[k].words = words;
    tag0[0] = tag0[1] = tag1[0] = tag1[1] = 0;
}
static u32 words_of(const void *db, u32 most)
{
    int k;
    for (k = 0; k < 8 && dbs[k].db; k++)
        if (dbs[k].db == db)
            return dbs[k].words;
    dw2_log("display: ", "a double buffer swapped before it was set up: all its words sent");
    return most;
}

/* the records, in u64 words: display 0, 1 (5 each), then per picture a tag's place, the set-ups, the clear */
enum { DC_TAG0 = 10, DC_DRAW01 = 12, DC_DRAW02 = 28, DC_CLEAR0 = 44, DC_TAG1 = 56, DC_DRAW11 = 58, DC_DRAW12 = 74,
       DC_CLEAR1 = 90 };
enum { D1_TAG0 = 10, D1_DRAW0 = 12, D1_CLEAR0 = 28, D1_TAG1 = 40, D1_DRAW1 = 42, D1_CLEAR1 = 58 };

static void set_fbp(u64 *word, int lo, u32 fbp) { *word = (*word & ~(0x1ffull << lo)) | (u64)(fbp & 0x1ff) << lo; }

/* the game's double buffer, with both drawing set-ups per picture (sceGsSetDefDBuffDc) */
void r_dbuff_init(void *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    u64 *d = (u64 *)db;
    int fbp;
    disp_init(d, psm, w, h, 0, 0);
    disp_init(d + 5, psm, w, h, 0, 0);
    draw_init(d + DC_DRAW01, 0, psm, w, h, ztest, zpsm);
    draw_init(d + DC_DRAW02, 1, psm, w, h, ztest, zpsm);
    draw_init(d + DC_DRAW11, 0, psm, w, h, ztest, zpsm);
    draw_init(d + DC_DRAW12, 1, psm, w, h, ztest, zpsm);
    if (clear) {
        clear_init(d + DC_CLEAR0, ztest, (short)(2048 - (w >> 1)), (short)(2048 - (h >> 1)), w, h);
        clear_init(d + DC_CLEAR1, ztest, (short)(2048 - (w >> 1)), (short)(2048 - (h >> 1)), w, h);
    }
    words_put(db, clear ? 22 : 16, d + DC_TAG0, d + DC_TAG1);
    fbp = zbuf_base(psm, w, h);
    if ((r_display_interlace == 1 && r_display_frame_mode == 1) || r_display_interlace == 0) {
        set_fbp(d + 5 + 2, 0, (u32)(short)(fbp >> 1));   /* the second picture after the first */
        set_fbp(d + DC_DRAW01, 0, (u32)(fbp >> 1));
        set_fbp(d + DC_DRAW02, 0, (u32)(fbp >> 1));
    }
}

/* the opening's double buffer, with the first drawing set-up only (sceGsSetDefDBuff) */
void r_dbuff1_init(void *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    u64 *d = (u64 *)db;
    int fbp;
    disp_init(d, psm, w, h, 0, 0);
    disp_init(d + 5, psm, w, h, 0, 0);
    draw_init(d + D1_DRAW0, 0, psm, w, h, ztest, zpsm);
    draw_init(d + D1_DRAW1, 0, psm, w, h, ztest, zpsm);
    if (clear) {
        clear_init(d + D1_CLEAR0, ztest, (short)(2048 - (w >> 1)), (short)(2048 - (h >> 1)), w, h);
        clear_init(d + D1_CLEAR1, ztest, (short)(2048 - (w >> 1)), (short)(2048 - (h >> 1)), w, h);
    }
    words_put(db, clear ? 14 : 8, d + D1_TAG0, d + D1_TAG1);
    fbp = zbuf_base(psm, w, h);
    if ((r_display_interlace == 1 && r_display_frame_mode == 1) || r_display_interlace == 0) {
        set_fbp(d + 5 + 2, 0, (u32)(short)(fbp >> 1));
        set_fbp(d + D1_DRAW0, 0, (u32)(fbp >> 1));
    }
}

/* The feedback blur (docs/pc_port/native/effects/feedback_blur.md): screen 0 mixed over the picture by the fixed
   alpha, and the write-back of the mix into a buffer, as the game set them (its records' mode word, SetFeedBack's
   and g_FeedBackPCRTC's screen 0 and write-back). The drawing gets them in order, ahead of the drawing set-up that
   ends the frame they are shown with (render.c, r_display_feedback; render_gpu.c, g_feedback), when they change. */
void r_display_feedback(unsigned int flags, unsigned int read_block, unsigned int write_block);
static void feedback_send(void)
{
    static u32 last[3];
    static int sent;
    const r_display *d = &r_display_state;
    u32 now[3];
    now[0] = d->on[0] | d->mix_fixed << 1 | d->wb_on << 2 | (d->alpha & 255) << 8;
    now[1] = d->screen[0].base * 32;      /* (pages to blocks) */
    now[2] = d->wb_base;
    if (sent && now[0] == last[0] && now[1] == last[1] && now[2] == last[2])
        return;
    if (!sent && !(now[0] & 5))
        return;                               /* (as the drawing starts: nothing mixed, nothing written back) */
    sent = 1;
    last[0] = now[0]; last[1] = now[1]; last[2] = now[2];
    r_display_feedback(now[0], now[1], now[2]);
}

/* show picture `id` of a double buffer and send its drawing set-up (sceGsSwapDBuff(Dc)) */
int r_dbuff_swap(void *db, int id)
{
    u64 *d = (u64 *)db;
    r_display_put(d + (id & 1) * 5);
    feedback_send();
    return r_draw_state(d + ((id & 1) ? DC_TAG1 : DC_TAG0) + 2, words_of(db, 22), 0, 0);
}

int r_dbuff1_swap(void *db, int id)
{
    u64 *d = (u64 *)db;
    r_display_put(d + (id & 1) * 5);
    feedback_send();
    return r_draw_state(d + ((id & 1) ? D1_TAG1 : D1_TAG0) + 2, words_of(db, 14), 0, 0);
}

/* A drawing set-up record's origin: the screen's centre (centre_x, centre_y) at its scissor's middle, half a line
   lower when `half` (the second field; sceGsSetHalfOffset(2)). NO INTERLACING (a Modification) draws both fields
   alike. The record's origin is its word 4, the scissor its word 6. */
static void half_offset(u64 *d, short centre_x, short centre_y, short half)
{
    long long ofy = (long long)centre_y - ((int)(bits(d[6], 48, 11) + 1) >> 1);
    long long ofx = (long long)centre_x - ((int)(bits(d[6], 16, 11) + 1) >> 1);
    u64 y = (u64)ofy << 4, x = (u64)ofx << 4;
    if (dw2_mods[MOD_NO_INTERLACE])
        half = 0;
    if ((unsigned short)half)
        y = (y + 8) << 32;
    else
        y <<= 32;
    d[4] = x | y;
}

void r_half_offset(void *draw, short centre_x, short centre_y, short half) { half_offset((u64 *)draw, centre_x, centre_y, half); }
void r_half_offset2(void *draw, short centre_x, short centre_y, short half) { half_offset((u64 *)draw, centre_x, centre_y, half); }
