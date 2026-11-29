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

/* giftag: a GIF tag followed by the register data; NLOOP + 1 quadwords */
int sceGsPutDrawEnv(const unsigned int *giftag)
{
    if (wait_ch2("sceGsPutDrawEnv"))
        return -1;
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
