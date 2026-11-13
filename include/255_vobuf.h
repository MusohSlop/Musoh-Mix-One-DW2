#ifndef DW2_255_VOBUF_H
#define DW2_255_VOBUF_H
/* Profile: cc 2.9-ee-990721, as 2.9-ee-991111a (short-loop NOP block before the back branch in kpmVoBufCreate);
   kpmVoBufIncCount and kpmVoBufReset use as 2.10-ee-001003-1 (ei in the jr delay slot / sw moved into it).
   VoBuf.write/count are volatile (PROCESS.md 3, route B for struct fields: the player busy-waits on
   them; the original reloads write after the count store and keeps the count/write store order, and
   kpmVoBufIncCount updates them from the decoder side under DI). Declared identically in 254_videodec.h.
   vobuf.c: video output buffer of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed by Koei. */
#define VOBUF_STATUS_      0
#define VOBUF_STATUS_FULL  2
typedef struct { unsigned int v[640 * 480]; } VoData;            /* 0x12c000 */
typedef struct { int status; int dummy[0x34a40 / 4 - 1]; } VoTag; /* 0x34a40 */
typedef struct {
    VoData *data;   /* 0x00 */
    VoTag *tag;     /* 0x04 */
    volatile int write;      /* 0x08 */
    volatile int count;      /* 0x0c */
    int size;       /* 0x10 */
} VoBuf;
extern int kpmVoBufIsFull(VoBuf *f);
extern int kpmVoBufIsEmpty(VoBuf *f);

#endif
