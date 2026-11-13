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
extern int _bind_check;
extern sceSifClientData cd;
extern int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
extern int _sceSifLoadModule(const char *, int, const char *, int);
extern int _sceSifLoadElfPart(const char *, const char *, sceExecData *, int);

#endif
