#ifndef DW2_370_SIFRPC_H
#define DW2_370_SIFRPC_H
/* sifrpc.c (Sony EE libkernel, SIF RPC layer). Struct shapes follow the public sifrpc.h.
   Build profile: -G0 (_sceSifInitCheck is a .data int). */
typedef struct {
    unsigned int psize:8;
    unsigned int dsize:24;
    unsigned int dest;
    int cid;
    unsigned int opt;
} sceSifCmdHdr;
typedef struct { unsigned int data; unsigned int addr; int size; int mode; } sceSifDmaData;

typedef struct _sif_rpc_data {
    void *paddr;
    unsigned int pid;
    int tid;
    unsigned int mode;
} sceSifRpcData;

typedef void (*sceSifEndFunc)(void *);
typedef void *(*sceSifRpcFunc)(unsigned int, void *, int);

struct _sif_serve_data;
typedef struct _sif_client_data {
    struct _sif_rpc_data rpcd;      /* 0x00 */
    unsigned int command;           /* 0x10 */
    void *buff;                     /* 0x14 */
    void *cbuff;                    /* 0x18 */
    sceSifEndFunc func;             /* 0x1c */
    void *para;                     /* 0x20 */
    void *serve;                    /* 0x24: sceSifServeData * (alias set: _request_end) */
} sceSifClientData;

typedef struct _sif_receive_data {
    struct _sif_rpc_data rpcd;
    void *src;
    void *dest;
    int size;
} sceSifReceiveData;

struct _sif_queue_data;
typedef struct _sif_serve_data {
    unsigned int command;           /* 0x00 */
    sceSifRpcFunc func;             /* 0x04 */
    void *buff;                     /* 0x08 */
    int size;                       /* 0x0c */
    sceSifRpcFunc cfunc;            /* 0x10 */
    void *cbuff;                    /* 0x14 */
    int csize;                      /* 0x18 */
    sceSifClientData *client;       /* 0x1c */
    void *paddr;                    /* 0x20 */
    unsigned int fno;               /* 0x24 */
    void *receive;                  /* 0x28 */
    int rsize;                      /* 0x2c */
    int rmode;                      /* 0x30 */
    unsigned int rid;               /* 0x34 */
    struct _sif_serve_data *link;   /* 0x38 */
    struct _sif_serve_data *next;   /* 0x3c */
    struct _sif_queue_data *base;   /* 0x40 */
} sceSifServeData;

typedef struct _sif_queue_data {
    int key;                        /* 0x00 */
    int active;                     /* 0x04 */
    struct _sif_serve_data *link;   /* 0x08 */
    struct _sif_serve_data *start;  /* 0x0c */
    struct _sif_serve_data *end;    /* 0x10 */
    struct _sif_queue_data *next;   /* 0x14 */
} sceSifQueueData;

/* RPC packets (64 bytes each) */
typedef struct {
    sceSifCmdHdr hdr;               /* 0x00 */
    unsigned int rec_id;            /* 0x10 */
    void *pkt_addr;                 /* 0x14 */
    unsigned int rpc_id;            /* 0x18 */
} RpcPktHeader;
typedef struct {                    /* one 64-byte slot of RpcDataTable.pkt_table */
    sceSifCmdHdr hdr;
    unsigned int rec_id;            /* 0x10: (index << 16) | 5 while allocated */
    void *pkt_addr;                 /* 0x14 */
    unsigned int rpc_id;            /* 0x18 */
    int body[9];                    /* 0x1c */
} RpcPacket;
typedef struct {                    /* packet words are plain u_int (alias sets: _request_rdata) */
    sceSifCmdHdr hdr;
    unsigned int rec_id;
    unsigned int pkt_addr;
    unsigned int rpc_id;
    unsigned int client;            /* 0x1c: sceSifClientData * */
    unsigned int cid;               /* 0x20 */
    void *server;                   /* 0x24: sceSifServeData * */
    void *buff;                     /* 0x28 */
    void *cbuff;                    /* 0x2c */
} RpcRendPkt;
typedef struct {
    sceSifCmdHdr hdr;
    unsigned int rec_id;
    void *pkt_addr;
    unsigned int rpc_id;
    sceSifReceiveData *receive;     /* 0x1c */
    unsigned int src;               /* 0x20 */
    unsigned int dest;              /* 0x24 */
    int size;                       /* 0x28 */
} RpcOtherDataPkt;
typedef struct {
    sceSifCmdHdr hdr;
    unsigned int rec_id;
    void *pkt_addr;
    unsigned int rpc_id;
    sceSifClientData *client;       /* 0x1c */
    unsigned int sid;               /* 0x20 */
} RpcBindPkt;
/* Call packets occupy the same 64-byte slots as RpcPacket and are sent as 64-byte
   command packets; retain both the typed payload and raw packet views. */
typedef union {
  struct {
    sceSifCmdHdr hdr;
    unsigned int rec_id;
    unsigned int pkt_addr;
    unsigned int rpc_id;
    unsigned int client;           /* 0x1c */
    unsigned int rpc_number;        /* 0x20 */
    unsigned int send_size;         /* 0x24 */
    unsigned int receive;          /* 0x28 */
    unsigned int recv_size;         /* 0x2c */
    unsigned int rmode;             /* 0x30 */
    unsigned int server;           /* 0x34 */
  } call;
  RpcPacket raw;
} RpcCallPkt; /* Addresses in the transferred packet are unsigned RPC words. */

typedef struct {
    int pid;                        /* 0x00 */
    void *pkt_table;                /* 0x04 */
    int pkt_table_len;              /* 0x08 */
    int unused1;                    /* 0x0c */
    int unused2;                    /* 0x10 */
    unsigned char *rdata_table;     /* 0x14 */
    int rdata_table_len;            /* 0x18 */
    unsigned char *client_table;    /* 0x1c */
    int client_table_len;           /* 0x20 */
    int rdata_table_idx;            /* 0x24 */
    sceSifQueueData *active_queue;  /* 0x28 */
} RpcDataTable;

struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };

extern int _sceSifInitCheck;
extern RpcDataTable _data_table;

extern void sceSifExitCmd(void);
extern unsigned int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern unsigned int isceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern void sceSifInitCmd(void);
extern void sceSifAddCmdHandler(unsigned int, void (*)(void *, void *), void *);
extern unsigned int sceSifGetReg(unsigned int);
extern unsigned int sceSifSetReg(unsigned int, unsigned int);
extern int sceSifGetSreg(int);
extern unsigned int sceSifSetDma(sceSifDmaData *, int);
extern void sceSifWriteBackDCache(void *, int);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int iSignalSema(int);
extern int iWakeupThread(int);
extern int SleepThread(void);
extern void *_sceRpcGetPacket(RpcDataTable *);
extern void _sceRpcFreePacket(void *);
extern void *_sceRpcGetFPacket(RpcDataTable *);
extern void *_sceRpcGetFPacket2(RpcDataTable *, int);
extern sceSifServeData *_search_svdata(unsigned int, RpcDataTable *);
extern sceSifServeData *sceSifGetNextRequest(sceSifQueueData *);
extern void sceSifExecRequest(sceSifServeData *);

#endif
