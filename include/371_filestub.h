#ifndef DW2_371_FILESTUB_H
#define DW2_371_FILESTUB_H
/* filestub.c (Sony EE libkernl file I/O stub, RPC client of the IOP fileio). Profile: -G0,
   cc 2.9-ee-990721, as 2.9-ee-991111a. */
typedef void (*sceSifEndFunc)(void *);
typedef struct { void *paddr; unsigned int pid; int tid; unsigned int mode; } sceSifRpcData;
typedef struct {
    sceSifRpcData rpcd; unsigned int command; void *buff; void *cbuff; sceSifEndFunc func; void *para; void *serve;
} sceSifClientData;
typedef struct { int fd; int flags; int pad[2]; } _sceIob;  /* 16 bytes */
typedef struct {
    int size1; int size2; unsigned char *dest1; unsigned char *dest2;
    unsigned char buf1[64]; unsigned char buf2[64];
} FsReadAlign;

extern int _fs_init;
extern _sceIob _iob[16];
extern sceSifClientData _cd;
extern int _send_data[];
extern int _rcv_data[];
extern unsigned char _intr_data[];
extern int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, sceSifEndFunc, void *);
extern _sceIob *get_iob(int);
extern _sceIob *new_iob(void);
extern int sceFsInit(void);
extern void fs_read_intr(void *);
typedef struct { int mode; char name[1024]; } FsOpenParam;
extern void sceSifInitRpc(unsigned int);
extern int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
extern int sceSifCheckStatRpc(sceSifClientData *);
extern void sceSifWriteBackDCache(void *, int);
#define _NFILE 16
#define _SCE_FS_IOB_ALLOC 0x10000000
#define FS_UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

#endif
