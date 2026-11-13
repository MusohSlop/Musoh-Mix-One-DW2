#include "252_readbuf.h"

int kpmReadBufEndPut(ReadBuf *b, int size)
{
    int size_ok = b->size - b->count;
    if (size < size_ok)
        size_ok = size;
    b->put = (b->put + size_ok) % b->size;
    b->count += size_ok;
    return size_ok;
}
