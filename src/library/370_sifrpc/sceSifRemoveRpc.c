/* Profile note: cc 2.9-ee-990721 (EE_DI unit), as 2.10-ee-001003-1 (as sceSifGetNextRequest). */
#include "370_sifrpc.h"
#include "ee_macros.h"

sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd)
{
    sceSifServeData *p;

    EE_DI();
    if ((p = qd->link) == sd)
        qd->link = p->link;
    else {
        for (; p != 0; p = p->link) {
            if (p->link == sd) {
                p->link = sd->link;
                break;
            }
        }
    }
    EE_EI();
    return p;
}
