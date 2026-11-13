#ifndef DW2_373_EELOADFILE_H
#define DW2_373_EELOADFILE_H
/* eeloadfile.c (Sony EE libkernel, IOP module/ELF loader RPC client). Profile: -G0 (_bind_check is
   a .data int), cc 2.9-ee-990721, as 2.9-ee-991111a. */
typedef void (*sceSifEndFunc)(void *);
typedef struct { void *paddr; unsigned int pid; int tid; unsigned int mode; } sceSifRpcData;
typedef struct {
    sceSifRpcData rpcd; unsigned int command; void *buff; void *cbuff; sceSifEndFunc func; void *para; void *serve;
} sceSifClientData;
typedef struct { int epc; int gp; int sp; int dummy; } sceExecData;
typedef union { unsigned char c; unsigned short s; unsigned int i; } sceIopAddrValue;
typedef union {                 /* _senddata: the file's shared RPC send/receive buffer */
    struct {                    /* sceSifGetIopAddr / sceSifSetIopAddr */
        unsigned int addr;      /* 0x00 (the reply value lands here) */
        unsigned int type;      /* 0x04: 0 byte, 1 halfword, 2 word */
        sceIopAddrValue data;   /* 0x08 */
        int pad[5];
    } iop;
    struct {                    /* _sceSifLoadElfPart */
        int epc;                /* 0x00: reply (sceExecData) */
        int gp;                 /* 0x04 */
        char path[252];         /* 0x08 */
        char secname[252];      /* 0x104 */
    } elf;
    struct {                    /* _sceSifLoadModule */
        int argsize;            /* 0x00: argument length on send, module id reply */
        int pad;                /* 0x04 */
        char path[252];         /* 0x08 */
        char args[252];         /* 0x104 */
    } mod;
} sceLfSendData;
extern sceLfSendData _senddata;
extern int _bind_check;
extern sceSifClientData cd;
extern int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
extern int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, sceSifEndFunc, void *);
extern int _sceSifLoadModule(const char *, int, const char *, int);
extern int _sceSifLoadElfPart(const char *, const char *, sceExecData *, int);

#endif
