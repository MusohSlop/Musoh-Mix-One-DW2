#ifndef DW2_255_VOBUF_H
#define DW2_255_VOBUF_H
/* Profile: cc 2.9-ee-990721, as 2.9-ee-991111a (short-loop NOP block before the back branch in kpmVoBufCreate).
   vobuf.c: video output buffer of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed by Koei. */
#define VOBUF_STATUS_      0
#define VOBUF_STATUS_FULL  2
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
/* Europe: the 640x512 PAL frame (PlayMovWork voData 0x140000, voTag 0x3c240: 254_videodec.h PMW_*) */
typedef struct { unsigned int v[640 * 512]; } VoData;            /* 0x140000 */
typedef struct { int status; int dummy[0x3c240 / 4 - 1]; } VoTag; /* 0x3c240 */
#else
typedef struct { unsigned int v[640 * 480]; } VoData;            /* 0x12c000 */
typedef struct { int status; int dummy[0x34a40 / 4 - 1]; } VoTag; /* 0x34a40 */
#endif
typedef struct {
    VoData *data;   /* 0x00 */
    VoTag *tag;     /* 0x04 */
    volatile int write; /* 0x08: busy-waited by kpmVideoDecMain (PROCESS.md VoBuf ruling) */
    volatile int count; /* 0x0c */
    int size;       /* 0x10 */
} VoBuf;
extern int kpmVoBufIsFull(VoBuf *f);
extern int kpmVoBufIsEmpty(VoBuf *f);

#endif
