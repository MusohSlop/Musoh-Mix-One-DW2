#include "248_eecdvd.h"

extern struct ThreadParam cb_tp;    /* static in the original file */
extern char _gp[];
extern int GetThreadId(void);
extern int CreateThread(struct ThreadParam *);
extern int StartThread(int, void *);
extern int ChangeThreadPriority(int, int);
extern void _Cdvd_cbLoop(void);

int sceCdInitEeCB(int priority, void *stack, int stackSize)
{
    int ret;

    ret = 1;
    if (cb_thid == 0) {
        my_thid = GetThreadId();
        ReferThreadStatus(my_thid, &my_th_info);
        cb_tp.stackSize = stackSize;
        cb_tp.gpReg = _gp;
        cb_tp.entry = _Cdvd_cbLoop;
        cb_tp.stack = stack;
        cb_tp.initPriority = priority;
        cb_thid = CreateThread(&cb_tp);
        StartThread(cb_thid, 0);
    } else {
        ChangeThreadPriority(cb_thid, priority);
        ret = 0;
    }
    return ret;
}
