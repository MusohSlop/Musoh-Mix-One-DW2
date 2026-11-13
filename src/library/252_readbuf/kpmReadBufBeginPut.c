#include "252_readbuf.h"

int kpmReadBufBeginPut(ReadBuf *b, unsigned char **ptr)
{
    int size = b->size - b->count;
    if (size)
        *ptr = b->data + b->put;
    return size;
}
