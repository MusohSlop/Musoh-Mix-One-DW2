#ifndef DW2_369_SIFCMD_H
#define DW2_369_SIFCMD_H
/* sifcmd.c (Sony EE libkernel, SIF command layer).
   Profile: cc 2.9-ee-990721 (only build that reproduces _sceSifSendCmd scheduling: score 5 vs 93), as 991111.
   wave 5 (LA2): every exact unit also matches with as 991111a, which sceSifInitCmd needs (noreorder short-loop padding).
   Build profile: -G0 (sif0_handleid lives in .bss among the file's other statics). */
typedef void (*sceSifCmdHandler)(void *, void *);
typedef struct { sceSifCmdHandler func; void *data; } sceSifCmdData;
typedef struct {
    unsigned int psize:8;
    unsigned int dsize:24;
    unsigned int dest;
    int cid;
    unsigned int opt;
} sceSifCmdHdr;
typedef struct { unsigned int data; unsigned int addr; int size; int mode; } sceSifDmaData;
typedef struct {
    void *pbuf;                     /* 0x00 */
    void *sbuf;                     /* 0x04 */
    void *iopbuf;                   /* 0x08 */
    sceSifCmdData *sys_cmd_buffer;  /* 0x0c */
    int sys_size;                   /* 0x10 */
    sceSifCmdData *cmd_buffer;      /* 0x14 */
    int size;                       /* 0x18 */
    int *sreg;                      /* 0x1c */
    int dummy[2];
} CmdDataTable;

extern unsigned int soft_reg[32];
extern CmdDataTable _data_table;
extern int sif0_handleid;

typedef unsigned int sceSifQword __attribute__((mode(TI)));   /* u_long128 */
extern void isceSifSetDChain(void);
extern int DisableDmac(int);
extern int RemoveDmacHandler(int, int);
extern void sceSifWriteBackDCache(void *, int);
extern unsigned int sceSifSetDma(sceSifDmaData *, int);
extern unsigned int isceSifSetDma(sceSifDmaData *, int);
extern unsigned int _sceSifSendCmd(int cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size);

#endif
