#include "252_readbuf.h"

void kpmReadBufCreate(ReadBuf *b)
{
    b->put = b->count = 0;
    b->size = BFF_SIZE;
}
