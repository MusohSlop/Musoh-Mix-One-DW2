#ifndef DW2_256_DISP_H
#define DW2_256_DISP_H
/* disp.c: display part of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed by Koei.
   Profile: -G8 (iPlayMov* .sbss), cc 2.9-ee-990721, as 2.9-ee-991111a.
   GS packet builders: one quadword is four 32-bit words; each 64-bit register value is stored as
   its low word (d & 0xffffffff) and high word (d >> 32), the address word pair as (a, 0). */
typedef struct { int d0, d1; int a0, a1; } QWORD;  /* 16 bytes: A+D data, address */
extern QWORD *setGIFad(QWORD *p, int a, long d);
extern QWORD *setXYZ2(QWORD *p, unsigned int x, unsigned int y, unsigned int z);
extern QWORD *setRGBAQ(QWORD *p, unsigned int r, unsigned int g, unsigned int b, unsigned int a, unsigned int q);
extern QWORD *setPRIM(QWORD *p, unsigned int prim, unsigned int iip, unsigned int tme, unsigned int fge,
                      unsigned int abe, unsigned int aa1, unsigned int fst, unsigned int ctxt, unsigned int fix);
/* iPlayMov*: written by the VBlank interrupt handler kpmVblankHandler, which re-reads them after its own stores. */
extern volatile int iPlayMovIsCountVblank;
extern volatile int iPlayMovVblankCount;
extern volatile int iPlayMovFrameDropCount;
extern volatile int iPlayMovDisplayPage;
extern volatile int iPlayMovIsSwitchWait;
extern int sceGsSyncV(int);
extern void sceGsSwapDBuffDc(void *db, int id);
#define D2_CHCR ((volatile unsigned int *)0x1000a000)
#define D2_QWC  ((volatile unsigned int *)0x1000a020)
#define D2_TADR ((volatile unsigned int *)0x1000a030)

#endif
