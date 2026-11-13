#ifndef DW2_251_READ_H
#define DW2_251_READ_H
/* read.c: stream callbacks of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed by Koei.
   Profile: -G8 (pPlayMovWork), cc 2.9-ee-990721, as 2.9-ee-991111a. */
#include "254_videodec.h"
#include "252_readbuf.h"
typedef struct { int type; unsigned char *header; unsigned char *data; unsigned int len; long pts; long dts; } sceMpegCbDataStr;
extern int copy2area(unsigned char *pd0, int d0, unsigned char *pd1, int d1,
                     unsigned char *ps0, int s0, unsigned char *ps1, int s1);
extern void kpmVideoDecPutTs(VideoDec *, long, long, unsigned char *, int);
extern void kpmAudioDecBeginPut(AudioDec *, unsigned char **, int *, unsigned char **, int *);
extern void kpmAudioDecEndPut(AudioDec *, int);
#define READ_UNCACHED(p) ((unsigned char *)(((unsigned int)(p) & 0x0fffffff) | 0x20000000))

#endif
