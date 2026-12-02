#ifndef FADE_015_H
#define FADE_015_H
/* fade.c shared declarations. Layout from legacy slot-D D435 draft. */
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct FadeGif { u64 loops:15, eop:1, pad:44, nreg:4; u64 reg:4, unused:60; } FadeGif;
typedef struct FadeTile { u64 tag[2], prim, rgbaq; unsigned short x0, y0; unsigned int z0; unsigned short x1, y1; unsigned int z1; } FadeTile;
typedef struct FadePacket { unsigned int dma[4]; FadeGif tag; u64 prim, primReg; u64 alpha[10]; FadeTile tile; } FadePacket;
extern FadePacket fade_buff[2], fade_buff_NoPri[2];
/* [0] frames left, [1] total frames, [2] direction, [3] blend mode */
extern unsigned int fade_data[4];
extern int SetAlphaEnv(u64 *, int, unsigned char, unsigned char, int);
extern void init_tile_tag(void *, int);
extern void sceVif1PkRef(void *, void *, int, int, int, int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#define fade_record(pk, f) d2s_ref_fade(pk, f)   /* (PC: the fade as the renderer's draws) */
#endif
#endif
