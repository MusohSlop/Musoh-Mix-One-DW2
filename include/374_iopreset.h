#ifndef DW2_374_IOPRESET_H
#define DW2_374_IOPRESET_H
/* iopreset.c (Sony EE libkernel, IOP reset/sync). Profile: -G0, cc 2.9-ee-990721, as 2.9-ee-991111a. */
typedef struct {
    unsigned int psize:8;
    unsigned int dsize:24;
    unsigned int dest;
    int cid;
    unsigned int opt;
} sceSifCmdHdr;
typedef struct { unsigned int data; unsigned int addr; int size; int mode; } sceSifDmaData;
typedef struct {                /* rdata: the IOP reset command packet (104 bytes) */
    sceSifCmdHdr hdr;           /* 0x00 */
    int arglen;                 /* 0x10 */
    int mode;                   /* 0x14 */
    char arg[80];               /* 0x18 */
} sceSifCmdResetData;
extern sceSifCmdResetData rdata __attribute__((aligned(64)));  /* DMA source */
extern void sceSifStopDma(void);
extern unsigned int sceSifSetDma(sceSifDmaData *, int);
extern void sceSifWriteBackDCache(void *, int);
extern unsigned int sceSifGetReg(unsigned int);
extern unsigned int sceSifSetReg(unsigned int, unsigned int);
extern int sceTtyInit(void);
extern int printf(const char *, ...);
extern void sceSifInitRpc(unsigned int);
extern void sceSifExitRpc(void);
extern int sceSifResetIop(const char *, int);

#endif
