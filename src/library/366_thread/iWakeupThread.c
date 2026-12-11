#include "366_thread.h"
#include "ee_macros.h"

int iWakeupThread(int thid)
{
    struct ThreadParam info;
    int prio;

    if (iGetThreadId_inline() != thid)
        return _iWakeupThread(thid);
    iReferThreadStatus(thid, &info);
    prio = info.currentPriority;
    iSuspendThread(thid);
    _iWakeupThread(thid);
    iResumeThread(thid);
    /* GCC does not copy a loop exit test that contains an asm with operands
       (jump.c duplicate_loop_exit_test), so the test-at-top shape is written out. */
    if (iGetThreadId_inline() != thid) {
        do
            RotateThreadReadyQueue(prio);
        while (iGetThreadId_inline() != thid);
    }
    return thid;
}
