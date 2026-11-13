#ifndef DW2_372_IOPHEAP_H
#define DW2_372_IOPHEAP_H
/* iopheap.c (Sony EE libkernel, IOP heap RPC client). Profile: -G0 (_bind is a .data int),
   cc 2.9-ee-990721, as 2.9-ee-991111a (short-loop padding of the bind retry loop). */
typedef void (*sceSifEndFunc)(void *);
typedef struct { void *paddr; unsigned int pid; int tid; unsigned int mode; } sceSifRpcData;
typedef struct {
    sceSifRpcData rpcd; unsigned int command; void *buff; void *cbuff; sceSifEndFunc func; void *para; void *serve;
} sceSifClientData;
extern int _bind;
extern sceSifClientData cd;
extern unsigned int rdata;
extern unsigned int _aih_data;
extern unsigned int _fih_data;
extern struct { unsigned int addr; char name[252]; } _lih_data;
extern int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
extern int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, sceSifEndFunc, void *);

#endif
