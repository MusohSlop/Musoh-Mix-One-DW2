#include "370_sifrpc.h"
#include "ee_macros.h"

void sceSifSetRpcQueue(sceSifQueueData *qd, int key)
{
    sceSifQueueData *q;

    EE_DI();
    qd->key = key;
    qd->active = 0;
    qd->link = 0;
    qd->start = 0;
    qd->end = 0;
    qd->next = 0;
    q = _data_table.active_queue;
    if (q == 0)
        _data_table.active_queue = qd;
    else {
        while (q->next != 0)
            q = q->next;
        q->next = qd;
    }
    EE_EI();
}
