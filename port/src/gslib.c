/* port/src/gslib.c: GS library functions whose waits are counted in loop iterations (PC build only).

   sceGsPutDrawEnv and sceGsExecLoadImage (src/library/213_graphdev, 202_graphdev) wait for DMA channel 2 to end by
   polling its CHCR up to 0x1000000 times, then print "DMA Ch.2 does not terminate" and give up. On the PS2 that is
   about half a second. On a PC the same loop takes a few milliseconds, less than a long GIF transfer takes when the
   GS queue is full, so the draw environment was sometimes not sent: the game then drew a frame into the buffer on
   display, and the title's crystals, which copy the buffer being drawn into their faces, copied the wrong one and
   came out solid. These versions wait with dw2_dma_wait (dmac.c: real time, at least 5 s), take their place in the
   order of DMA starts (dw2_dma_order: the draw environment goes to the GS before the scene sent after it) and then
   do exactly what the library does. pc_link lets port/ definitions win over the library units it builds for the PC. */
int dw2_dma_wait(unsigned int base);
void dw2_dma_order(unsigned int base);
void dw2_log(const char *a, const char *b);

#define D2 0x1000a000u
#define D2_CHCR (*(volatile unsigned int *)(D2 + 0x00))
#define D2_MADR (*(volatile unsigned int *)(D2 + 0x10))
#define D2_QWC (*(volatile unsigned int *)(D2 + 0x20))

static unsigned int madr(const void *p)
{
    unsigned int a = (unsigned int)p;
    return (a & 0x70000000u) == 0x70000000u ? (a & 0x0fffffffu) | 0x80000000u : a & 0x0fffffffu;
}

static int wait_ch2(const char *who)
{
    if (dw2_dma_wait(D2)) {
        dw2_log(who, ": DMA Ch.2 does not terminate");
        return -1;
    }
    return 0;
}

/* DW2_NATIVE=2d: what goes to the GS is read into the renderer's draws now (port/src/render.c), and the channel
   carries a quadword that plays them in its place in the order of DMA starts */
int dw2_native_on(const char *family);
int dw2_render_gif(const void *data, unsigned int qwc);
void r_record_begin(void);
void r_record_cancel(void);
unsigned int dw2_render_piece(void);
unsigned int dw2_dma_place(unsigned int piece);
static int as_renderer(const void *data, unsigned int qwc)
{
    static int on = -1;
    if (on < 0)
        on = dw2_native_on("2d");
    if (!on)
        return 0;
    r_record_begin();
    if (!dw2_render_gif(data, qwc)) {
        r_record_cancel();
        return 0;
    }
    D2_QWC = 1;
    D2_MADR = dw2_dma_place(dw2_render_piece());
    dw2_dma_order(D2);
    D2_CHCR = 0x101;
    return 1;
}

/* giftag: a GIF tag followed by the register data; NLOOP + 1 quadwords */
int sceGsPutDrawEnv(const unsigned int *giftag)
{
    if (wait_ch2("sceGsPutDrawEnv"))
        return -1;
    if (as_renderer(giftag, (giftag[0] & 0x7fff) + 1))
        return 0;
    D2_QWC = (giftag[0] & 0x7fff) + 1;
    D2_MADR = madr(giftag);
    dw2_dma_order(D2);
    D2_CHCR = 0x101;
    return 0;
}

/* lp: sceGsLoadImage, 6 quadwords of set-up (a GIF tag and the four transfer registers), then the IMAGE GIF tag
   whose NLOOP is the image's quadword count (offset 0x50) */
int sceGsExecLoadImage(const unsigned int *lp, const void *src)
{
    if (wait_ch2("sceGsExecLoadImage"))
        return -1;
    if (dw2_native_on("2d")) {                 /* (the set-up as state words, then the pixels) */
        void r_state_pixels(const unsigned int *qw, unsigned int n);
        r_record_begin();
        int dw2_render_gif_now(const void *data, unsigned int qwc);
        if (dw2_render_gif_now(lp, 5)) {     /* (read now: the caller's set-up may be gone when the stream plays it) */
            r_state_pixels((const unsigned int *)src, lp[20] & 0x7fff);
            D2_QWC = 1;
            D2_MADR = dw2_dma_place(dw2_render_piece());
            dw2_dma_order(D2);
            D2_CHCR = 0x101;
            return 0;
        }
        r_record_cancel();
    }
    D2_QWC = 6;
    D2_MADR = madr(lp);
    dw2_dma_order(D2);
    D2_CHCR = 0x101;
    if (wait_ch2("sceGsExecLoadImage"))
        return -1;
    D2_QWC = lp[20] & 0x7fff;
    D2_MADR = madr(src);
    dw2_dma_order(D2);
    D2_CHCR = 0x101;
    return 0;
}

/* sp: sceGsStoreImage (7 quadwords): two VIF codes, a GIF tag, then BITBLTBUF (+32), TRXPOS (+48), TRXREG (+64),
   FINISH and TRXDIR. The library sends it and reads the pixels back through VIF1 (the GS-to-memory direction of
   DMA channel 1), which nothing here plays; the rectangle is taken from GS memory instead (gs.c). */
void dw2_gs_store_image(unsigned int sbp, unsigned int sbw, unsigned int spsm, unsigned int x0, unsigned int y0,
                        unsigned int w, unsigned int h, unsigned char *dst);
int sceGsExecStoreImage(const unsigned int *sp, void *dst)
{
    unsigned long long bitblt = sp[8] | (unsigned long long)sp[9] << 32;
    unsigned long long trxpos = sp[12] | (unsigned long long)sp[13] << 32;
    unsigned long long trxreg = sp[16] | (unsigned long long)sp[17] << 32;
    if (wait_ch2("sceGsExecStoreImage") | dw2_dma_wait(0x10009000u))
        return -1;
    dw2_gs_store_image((unsigned int)(bitblt & 0x3fff), (unsigned int)(bitblt >> 16 & 0x3f), (unsigned int)(bitblt >> 24 & 0x3f),
                       (unsigned int)(trxpos & 0x7ff), (unsigned int)(trxpos >> 16 & 0x7ff),
                       (unsigned int)(trxreg & 0xfff), (unsigned int)(trxreg >> 32 & 0xfff), (unsigned char *)dst);
    return 0;
}
