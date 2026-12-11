/* Profile note: cc 2.9-ee-990721 (the 991111 frontend pads the DI loop with its own short-loop NOPs), as 2.10-ee-001003-1 (ei in the jr delay slot). */
#include "370_sifrpc.h"
#include "ee_macros.h"

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd)
{
    sceSifServeData *sd;

    EE_DI();
    sd = qd->start;
    if (sd == 0)
        qd->active = 0;
    else {
        qd->active = 1;
        qd->start = sd->next;
    }
    EE_EI();
    return sd;
}
