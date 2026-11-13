#ifndef DW2_077_STGTITLE_H
#define DW2_077_STGTITLE_H
/* stgtitle.c: stage title screen. */
typedef unsigned long long u64;

typedef struct StgTexInfo {
    int x, y, u, v, width, height, palette, other;
} StgTexInfo;

/* Sprite packet (0xd0 bytes), same layout as gagedisp.c. */
typedef struct StgSprite {
    char pad[48];
    u64 alpha;          /* 0x30 */
    char pad38[0xd0 - 0x38];
} StgSprite;

/* Title packet (0x280 bytes). */
typedef struct StgTLPacket {
    char header[16];
    StgSprite bg;           /* 0x10 */
    StgSprite font[2];      /* 0xe0 */
} StgTLPacket;

extern StgTLPacket StgTL_Pkt[2];
extern void GSPRM_InitVif1Code(void *, int);
extern void GSPRM_InitSprtPacket(void *, u64, void *, int);
/* volatile: written asynchronously by main_callback (0x200c40), the VBlank handler (see include/081_title.h). */
extern volatile unsigned long long pad_tr;

#endif
