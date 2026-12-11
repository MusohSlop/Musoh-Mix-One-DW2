#include "367_tty.h"

Queue *QueueInit(int size)
{
    static Queue q;

    q.size = size;
    q.count = 0;
    q.wp = q.buf;
    q.rp = q.buf;
    return &q;
}
