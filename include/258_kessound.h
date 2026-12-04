#ifndef DW2_258_KESSOUND_H
#define DW2_258_KESSOUND_H
/* Shared declarations for Koei kessound.c (TU 258): EE side of the KesSound IOP RPC server. */

typedef unsigned char u_char;
typedef unsigned int u_int;

typedef struct {
    struct {
        void *pkt_addr;
        u_int id;
        int sema;
        u_int mode;
    } rpcd;
    u_int command;
    void *buff;
    void *cbuff;
    void (*end_function)(void *);
    void *end_param;
    void *serve;        /* 0x24 */
} sceSifClientData;

typedef struct { int v[6]; } KesSndEffectAttr;   /* 24 bytes */
typedef struct { int v[4]; } KesSndChStat;       /* 16 bytes */

extern int sceSifInitRpc(u_int mode);
extern int sceSifBindRpc(sceSifClientData *cd, u_int request, u_int mode);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize,
                         void *receive, int rsize, void (*end_func)(void *), void *end_para);
extern int sceSifCheckStatRpc(sceSifClientData *cd);
extern void FlushCache(int op);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *dst, const void *src, __SIZE_TYPE__ n);
#else
extern void *memcpy(void *dst, const void *src, u_int n);
#endif

extern int kssmWaitRpcReady(int wait);
extern int kssmRemote(int wait, int fno, int size);
extern int kesSndGetRemoteStatus(void);

#endif
