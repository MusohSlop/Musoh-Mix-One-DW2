#include "367_tty.h"

void QueuePeekReadDone(Queue *q)
{
    q->count--;
    q->rp++;
    if (q->rp == q->buf + q->size)
        q->rp = q->buf;
}
