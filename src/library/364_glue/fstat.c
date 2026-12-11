#include "364_glue.h"

int fstat(int fd, struct stat *st)
{
    st->st_blksize = 0;
    st->st_mode = 0x2000;
    return 0;
}
