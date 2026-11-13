#ifndef DW2_366_THREAD_H
#define DW2_366_THREAD_H
/* thread.c (Sony EE libkernel): thread helpers layered over the kernel calls.
   iGetThreadId is an inline kernel call here (EE_SYSCALL(-47)), not the kernl stub.
   Profile: cc 2.9-ee-990721, as 2.9-ee-991111a, -G0. */
struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
extern int _iWakeupThread(int);
extern int iReferThreadStatus(int, struct ThreadParam *);
extern int iSuspendThread(int);
extern int iResumeThread(int);
extern int RotateThreadReadyQueue(int);
#define iGetThreadId_inline() EE_SYSCALL(-47)

#endif
