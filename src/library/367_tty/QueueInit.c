#include "367_tty.h"

Queue *QueueInit(int size)
{
    static Queue q;

    q.size = size;
    q.rp = q.buf;
    q.count = 0;
    q.wp = q.buf;
    return &q;
}
