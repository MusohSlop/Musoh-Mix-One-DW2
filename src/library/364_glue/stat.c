#include "364_glue.h"

int stat(const char *name, struct stat *st)
{
    *__errno() = 5;
    return -1;
}
