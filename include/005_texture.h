#ifndef DW2_005_TEXTURE_H
#define DW2_005_TEXTURE_H
/* Shared declarations for /home/asuzuki/act3/sc/texture.c (TU 005). */

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* GIFtag as a 128-bit word with PACKED-mode bit fields. */
typedef union {
    u128 q;
    struct {
        u64 nloop:15, eop:1, pad:30, pre:1, prim:11, flg:2, nreg:4;
        u64 reg0:4, regs:60;
    } b;
} GifTag;

/* libgifpk (sceGifPacket is passed opaquely; its first word is pCurrent). */
extern void sceGifPkCnt(void *packet, int, int, int);
extern void sceGifPkOpenGifTag(void *packet, u128 tag);
extern void sceGifPkReserve(void *packet, int words);
extern void sceGifPkCloseGifTag(void *packet);
extern void sceGifPkTerminate(void *packet);


extern u64 LoadClut0(void *data, int is8, int, int n);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern u64 LoadClut0ToAdr(void *data, unsigned int is8, short, u64 n, long long, u64 *adr);   /* as defined */
#else
extern u64 LoadClut0ToAdr(void *data, int is8, int, int n, int, int adr);
#endif

#endif
