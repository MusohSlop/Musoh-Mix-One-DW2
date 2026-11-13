#include "252_readbuf.h"

int kpmReadBufBeginGet(ReadBuf *b, unsigned char **ptr)
{
    if (b->count)
        *ptr = b->data + (b->put - b->count + b->size) % b->size;
    return b->count;
}
