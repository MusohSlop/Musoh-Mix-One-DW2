/* Profile note: cc 2.9-ee-990721 (EE_DI unit), as 2.10-ee-001003-1 (as sceSifGetNextRequest). */
#include "370_sifrpc.h"
#include "ee_macros.h"

sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd)
{
    sceSifQueueData *p;

    EE_DI();
    if ((p = _data_table.active_queue) == qd)
        _data_table.active_queue = p->next;
    else {
        for (; p != 0; p = p->next) {
            if (p->next == qd) {
                p->next = qd->next;
                break;
            }
        }
    }
    EE_EI();
    return p;
}
