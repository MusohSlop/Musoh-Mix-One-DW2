#include "370_sifrpc.h"

void sceSifRpcLoop(sceSifQueueData *qd)
{
    sceSifServeData *sd;

    while (1) {
        while ((sd = sceSifGetNextRequest(qd)) != 0)
            sceSifExecRequest(sd);
        SleepThread();
    }
}
