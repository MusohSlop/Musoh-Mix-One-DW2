#include "367_tty.h"

void QueuePeekWriteDone(Queue *q)
{
    q->count++;
    q->wp++;
    if (q->wp == q->buf + q->size)
        q->wp = q->buf;
}
