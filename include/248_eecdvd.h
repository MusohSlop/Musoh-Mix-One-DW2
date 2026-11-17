#ifndef DW2_248_EECDVD_H
#define DW2_248_EECDVD_H
/* eecdvd.c (Sony EE libcdvd, RPC client of the IOP cdvdfsv). Profile: -G0 (all data %hi/%lo),
   cc 2.9-ee-990721, as 2.10-ee-001003-1 (wave 5 LA2; see below). printf strings are bound per unit to the original .rodata.
   wave 5 (LA) notes: the "nopdelay" bind-retry wait (lui 0x10; li -1; addiu -1; 5 nops; bne; addiu) is NOT an asm macro:
   it is the empty C loop `i = 0x100000; while (i--);` whose noreorder 2-insn body as 991111a pads with 5 nops.
   wave 5 (LA2) semid delay-slot family solved: the semaphore ids are volatile and the assembler is 2.10-ee-001003-1.
   reorg never puts a volatile load into a delay slot, so cc1 emits `lw a0,semid; jal SignalSema` in .set reorder mode;
   gas 2.10 then swaps the lw into the jal slot unless the instruction before the lw was emitted in a .set noreorder
   region (gas tc-mips.c `prev_prev_insn_unreordered`), which is exactly the split the original shows (`lui; jal; lw a0`
   after a reorder insn, `lw a0; jal; nop` right after a filled branch/call slot). 991111a never swaps. With this,
   sceCdBreak/GetDiskType/GetError/Seek/Standby/Stop/Pause/TrayReq, cd_callback, _Cdvd_cbLoop and cmd_sem_init match and
   every earlier exact unit still matches. Remaining gap: ncmd_prechk/scmd_prechk also contain the noreorder short loop,
   which 2.10 rejects ("problematic short loop") and only the 991111 family pads -- same assembler-combination gap as
   370_sifrpc sceSifSetRpcQueue (and 368 kputchar). Units whose semid loads all follow a label or a filled slot
   (sceCdInit, sceCdDiskReady, sceCdSearchFile) build with 991111a, since there gas 2.10 would not move them either.
   Strings: each function's literals sit in its own run of the original .rodata; a literal shared with an earlier
   function ("cdread end\n", first emitted by sceCdRead) is a section-attributed array bound to that address.
   volatile evidence: ncmd_semid, cb_semid and sceCdCbfunc_number are read by cd_callback, the sceSifCallRpc end function
   (interrupt context, iSignalSema), cb_semid/sceCdCbfunc_number also by the _Cdvd_cbLoop thread (route A/A2).
   scmd_semid has no async access in .text; its evidence is route-B-like: the original leaves its loads out of the
   SignalSema/PollSema delay slots after noreorder regions (sceCdTrayReq 0x303870, sceCdBreak, sceCdGetError, ...),
   which reorg does only for volatile memory (the non-volatile build fills them, score 6..13); it is defined next to
   ncmd_semid (0x3a24f8/0x3a24fc, both initialised -1), consistent with one `volatile int ncmd_semid, scmd_semid`. */
typedef void (*sceSifEndFunc)(void *);
typedef struct { void *paddr; unsigned int pid; int tid; unsigned int mode; } sceSifRpcData;
typedef struct {
    sceSifRpcData rpcd; unsigned int command; void *buff; void *cbuff; sceSifEndFunc func; void *para; void *serve;
} sceSifClientData;
typedef struct { unsigned char trycount; unsigned char spindlctrl; unsigned char datapattern; unsigned char pad; } sceCdRMode;
typedef struct { unsigned char minute, second, sector, track; } sceCdlLOCCD;
struct ThreadParam {
    int status; void *entry; void *stack; int stackSize; void *gpReg; int initPriority; int currentPriority;
    unsigned int attr; unsigned int option; int waitType; int waitId; int wakeupCount;
};
struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };

#define CD_UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

extern int CD_debug;
extern volatile int sceCdCbfunc_num;  /* written by cd_callback (RPC end function) */
extern volatile int c_cb_sem;         /* cleared by cd_callback; busy-waited in sceCdSync */
extern void (*sceCdCbfunc)(int);
extern volatile int ncmd_semid;  /* read by cd_callback (RPC end function) */
extern volatile int scmd_semid;
extern volatile int cb_semid;    /* read by cd_callback and the _Cdvd_cbLoop thread */
extern int cb_thid;
extern int my_thid;
extern struct ThreadParam my_th_info;
extern int _rd_bind;
extern int _scmd_bind;
extern sceSifClientData cdrd;
extern sceSifClientData cdrc;
extern int ncmdrdata[];
extern int scmdrdata[];
extern int _lbn_prm[];
extern int _Read_cur_pos[];
extern sceCdRMode dum_mode;
typedef struct {               /* _rd_data: sceCdRead / sceCdReadIOPm RPC argument (24 bytes) */
    unsigned int lbn;          /* 0x00 */
    unsigned int sectors;      /* 0x04 */
    unsigned int buf;          /* 0x08: RPC address word */
    sceCdRMode mode;           /* 0x0c */
    unsigned int intr;         /* 0x10: RPC address of _rd_intr_data */
    unsigned int pos;          /* 0x14: RPC address of _Read_cur_pos */
} CdReadData;
extern CdReadData _rd_data;
extern unsigned char _rd_intr_data[144];
extern void cd_read_intr(void *);
typedef struct {               /* _rs_data: sceCdStream RPC argument (20 bytes) */
    unsigned int lbn;          /* 0x00 */
    unsigned int nsectors;     /* 0x04 */
    void *buf;                 /* 0x08 */
    int cmd;                   /* 0x0c */
    sceCdRMode mode;           /* 0x10 */
} CdStreamData;
extern CdStreamData _rs_data;

extern volatile int sceCdCbfunc_number; /* written by cd_callback (RPC end function), read by the _Cdvd_cbLoop thread */
extern int printf(const char *, ...);
extern int iSignalSema(int);
extern int WaitSema(int);
extern void ExitThread(void);
extern void sceSifInitRpc(unsigned int);
extern int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
extern int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, sceSifEndFunc, void *);
extern int sceSifCheckStatRpc(sceSifClientData *);
extern void sceSifWriteBackDCache(void *, int);
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int SignalSema(int);
extern int PollSema(int);
extern int ReferThreadStatus(int, struct ThreadParam *);
extern int iWakeupThread(int);
extern void cd_callback(void *);
extern void cmd_sem_init(void);
extern int ncmd_prechk(void);
extern int scmd_prechk(void);
extern int sceCdSync(int);
extern int sceCdSyncS(int);
extern int sceCdNcmdDiskReady(void);
extern int sceCdStream(unsigned int, unsigned int, void *, int, sceCdRMode *);

#endif
