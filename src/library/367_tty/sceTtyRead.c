#include "367_tty.h"

int sceTtyRead(char *buf, int len)
{
    Queue *q;
    int i;

    for (i = 0; i < len; i++) {
        q = tinfo.queue;
        while (q->count == 0)
            ;
        buf[i] = *tinfo.queue->rp;
        QueuePeekReadDone(tinfo.queue);
        if (buf[i] == '\n' || buf[i] == '\r')
            return i + 1;
    }
    return i;
}
