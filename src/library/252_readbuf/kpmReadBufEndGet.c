#include "252_readbuf.h"

int kpmReadBufEndGet(ReadBuf *b, int size)
{
    int size_ok = b->count;
    if (size < size_ok)
        size_ok = size;
    b->count -= size_ok;
    return size_ok;
}
