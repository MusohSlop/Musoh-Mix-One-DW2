#ifndef DW2_286_LIBPAD_H
#define DW2_286_LIBPAD_H
/* libpad.c (Sony EE libpad, RPC client of the IOP padman). Profile: -G8 (isInit is .sdata),
   cc 2.9-ee-990721, as 2.9-ee-991111a (991111 / 991111-01 break scePadInit and the SetMode wrappers).
   String constants of the RPC error messages are bound per unit to the original .rodata. */
typedef void (*sceSifEndFunc)(void *);
typedef struct { void *paddr; unsigned int pid; int tid; unsigned int mode; } sceSifRpcData;
typedef struct {
    sceSifRpcData rpcd; unsigned int command; void *buff; void *cbuff; sceSifEndFunc func; void *para; void *serve;
} sceSifClientData;
struct PadArea {
    unsigned int frame;        /* 0x00 */
    unsigned char state;       /* 0x04 */
    unsigned char reqState;    /* 0x05 */
    unsigned short ok;         /* 0x06: cleared as a halfword by scePadPortOpen */
    unsigned char data[32];    /* 0x08 */
    int length;                /* 0x28 */
    unsigned char rest[0x80 - 0x2c];
};
struct PadInfo { int open; int port; int slot; struct PadArea *addr; };
extern int isInit;
extern sceSifClientData padsif[2];
extern struct PadInfo PadData[2][8];
extern unsigned int buffer[32];
extern char *PadStateStr[];
extern char *ReqStateStr[];
extern int printf(const char *, ...);
extern int kprintf(const char *, ...);
extern void sceSifInitRpc(unsigned int);
extern int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
extern int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, sceSifEndFunc, void *);
extern void sceSifWriteBackDCache(void *, int);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern int scePadInit2(int);
extern int scePadGetReqState(int, int);
extern int scePadSetReqState(int, int, int);
extern int scePadGetButtonMask(int, int);
extern int scePadSetButtonInfo(int, int, int);
#define PAD_AREA(port, slot) ((struct PadArea *)PadData[port][slot].addr)
#define PAD_FRAME(p, i) ((struct PadArea *)((unsigned char *)(p) + ((i) << 7)))
#define PAD_CUR(p) ((struct PadArea *)((unsigned char *)(p) + (((p)[0].frame < (p)[1].frame) << 7)))

#endif
