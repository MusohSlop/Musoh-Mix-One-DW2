#ifndef DW2_249_LIBMC_H
#define DW2_249_LIBMC_H
/* libmc.c (Sony EE libmc, RPC client of the IOP mcserv). Profile: -G8 (mcRunCmdNo .sdata, typeAddr .sbss),
   cc 2.9-ee-990721, as 2.9-ee-991111a (short-loop NOP blocks in sceMcInit/sceMcSync). */
typedef void (*sceSifEndFunc)(void *);
typedef struct { void *paddr; unsigned int pid; int tid; unsigned int mode; } sceSifRpcData;
typedef struct {
    sceSifRpcData rpcd; unsigned int command; void *buff; void *cbuff; sceSifEndFunc func; void *para; void *serve;
} sceSifClientData;
typedef struct {          /* 48 bytes, request block of the order-type commands */
    int fd;               /* 0x00 */
    int port;             /* 0x04 */
    int slot;             /* 0x08 */
    int size;             /* 0x0c */
    int offset;           /* 0x10 */
    unsigned int origin;  /* 0x14 */
    void *buffer;         /* 0x18 */
    void *param;          /* 0x1c */
    unsigned char data[16]; /* 0x20 */
} McParamOrd;
typedef struct {          /* 1044 bytes, request block of the file-name commands */
    int port;             /* 0x00 */
    int slot;             /* 0x04 */
    int flags;            /* 0x08 */
    int maxent;           /* 0x0c */
    void *table;          /* 0x10 */
    char name[1024];      /* 0x14 */
} McParamFname;
typedef struct {          /* read end-function block (uncached) */
    int size1;            /* 0x00 */
    int size2;            /* 0x04 */
    unsigned char *dest1; /* 0x08 */
    unsigned char *dest2; /* 0x0c */
    unsigned char buf1[64]; /* 0x10 */
    unsigned char buf2[64]; /* 0x50 */
} McReadAlign;
typedef struct { int v[48]; } McParamNext;  /* 192 bytes */

extern int mcRunCmdNo;
extern sceSifClientData mcClientID;
extern McParamOrd sifParamOrd;
extern int retval[4];
extern McParamFname sifParamFname;
extern McParamNext sifParamNext;
extern int *typeAddr;
extern int *freeAddr;
extern int *formAddr;
extern char currentDir[1024];
typedef struct { unsigned char resv2, sec, min, hour; unsigned char day, month; unsigned short year; } sceMcStDateTime;
typedef struct {          /* 64 bytes */
    sceMcStDateTime _Create; sceMcStDateTime _Modify;
    unsigned int FileSizeByte; unsigned short AttrFile; unsigned short Reserve1;
    unsigned int Reserve2; unsigned int PdaAplNo; unsigned char EntryName[32];
} sceMcTblGetDir;
extern sceMcTblGetDir buffFileInfo;
#define MC_UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

extern int printf(const char *, ...);
extern void sceSifInitRpc(unsigned int);
extern int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
extern int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, sceSifEndFunc, void *);
extern int sceSifCheckStatRpc(sceSifClientData *);
extern void sceSifWriteBackDCache(void *, int);
extern int FlushCache(int);
extern char *strncpy(char *, const char *, unsigned int);
extern unsigned int strlen(const char *);
extern void *memcpy(void *, const void *, unsigned int);
extern int sceMcOpen(int, int, const char *, int);
extern void mceIntrReadFixAlign(void *);
extern void mceGetInfoApdx(void *);
extern void mceStorePwd(void *);

#endif
