#ifndef DW2_248_EECDVD_H
#define DW2_248_EECDVD_H
/* eecdvd.c (Sony EE libcdvd, RPC client of the IOP cdvdfsv). Profile: -G0 (all data %hi/%lo),
   cc 2.9-ee-990721, as 2.9-ee-991111a (short-loop NOP blocks in the bind-retry delay loops).
   printf strings are bound per unit to the original .rodata.
   wave 5 (LA) notes: (1) the "nopdelay" bind-retry wait (lui 0x10; li -1; addiu -1; 5 nops; bne;
   addiu) is NOT an asm macro: it is the empty C loop `i = 0x100000; while (i--);` whose 3-insn
   noreorder body as 991111a pads to 7 insns (same padding as sceSifSetRpcQueue's lw loop); no
   EE_NOPDELAY primitive exists for that reason. (2) semid delay-slot family (sceCdBreak, ...
   sceCdTrayReq, cd_callback, ncmd/scmd_prechk): whenever the semid load directly follows a branch
   whose slot took its `lui` (or follows a call), the original leaves it out of the SignalSema /
   PollSema jal slot; elsewhere (`lui; jal; lw a0`) it is moved in. A volatile semid reproduces the
   first case only, so the cause is still open. */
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
extern int ncmd_semid;
extern int scmd_semid;
extern int cb_semid;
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

extern int sceCdCbfunc_number;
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
