/* port/src/gslib.c: the GS library's sends of drawing state and images (PC build only).

   sceGsPutDrawEnv and sceGsExecLoadImage (src/library/213_graphdev, 202_graphdev) send GIF data on the GIF
   channel. Here what they send is read into the renderer's draws and state words now (port/src/render.c, the 2D
   reader) and the piece it became goes to the render thread in its place among the game's sends (r_send_piece):
   the draw environment reaches the drawing before the scene sent after it. Each first waits until what was sent on
   the GIF channel before has been played, as the library waited for the channel. pc_link lets port/ definitions
   win over the library units it builds for the PC. */
void dw2_log(const char *a, const char *b);
int dw2_render_gif(const void *data, unsigned int qwc);
int dw2_render_gif_now(const void *data, unsigned int qwc);
void r_state_pixels(const unsigned int *qw, unsigned int n);
void r_record_begin(void);
void r_record_cancel(void);
unsigned int dw2_render_piece(void);
void r_send_wait(int chan);
void r_send_piece(unsigned int k);

static void not_drawn(const char *who)
{
    static unsigned int told;
    if (told++ < 10)
        dw2_log(who, ": GIF data the 2D reader does not take, not drawn");
}

/* giftag: a GIF tag followed by the register data; NLOOP + 1 quadwords. Read when the piece is played (the game
   writes the draw environment again after sending it, as the DMA read it late). */
int sceGsPutDrawEnv(const unsigned int *giftag)
{
    r_send_wait(1);
    r_record_begin();
    if (!dw2_render_gif(giftag, (giftag[0] & 0x7fff) + 1)) {
        r_record_cancel();
        not_drawn("sceGsPutDrawEnv");
        return 0;
    }
    r_send_piece(dw2_render_piece());
    return 0;
}

/* lp: sceGsLoadImage, 6 quadwords of set-up (a GIF tag and the four transfer registers), then the IMAGE GIF tag
   whose NLOOP is the image's quadword count (offset 0x50). The set-up is read now (the caller's may be on its
   stack: the Japanese release's PutKanji), the pixels when the piece is played. */
int sceGsExecLoadImage(const unsigned int *lp, const void *src)
{
    r_send_wait(1);
    r_record_begin();
    if (!dw2_render_gif_now(lp, 5)) {
        r_record_cancel();
        not_drawn("sceGsExecLoadImage");
        return 0;
    }
    r_state_pixels((const unsigned int *)src, lp[20] & 0x7fff);
    r_send_piece(dw2_render_piece());
    return 0;
}

/* sp: sceGsStoreImage (7 quadwords): two VIF codes, a GIF tag, then BITBLTBUF (+32), TRXPOS (+48), TRXREG (+64),
   FINISH and TRXDIR. The rectangle is taken from the GS once everything sent before has been drawn (gs.c). */
void dw2_draw_store_image(unsigned int sbp, unsigned int sbw, unsigned int spsm, unsigned int x0, unsigned int y0,
                        unsigned int w, unsigned int h, unsigned char *dst);
int sceGsExecStoreImage(const unsigned int *sp, void *dst)
{
    unsigned long long bitblt = sp[8] | (unsigned long long)sp[9] << 32;
    unsigned long long trxpos = sp[12] | (unsigned long long)sp[13] << 32;
    unsigned long long trxreg = sp[16] | (unsigned long long)sp[17] << 32;
    r_send_wait(1);
    r_send_wait(0);
    dw2_draw_store_image((unsigned int)(bitblt & 0x3fff), (unsigned int)(bitblt >> 16 & 0x3f), (unsigned int)(bitblt >> 24 & 0x3f),
                       (unsigned int)(trxpos & 0x7ff), (unsigned int)(trxpos >> 16 & 0x7ff),
                       (unsigned int)(trxreg & 0xfff), (unsigned int)(trxreg >> 32 & 0xfff), (unsigned char *)dst);
    return 0;
}
