#include "364_glue.h"

int open(const char *name, int flags, int mode)
{
    *__errno() = 5;
    return -1;
}
