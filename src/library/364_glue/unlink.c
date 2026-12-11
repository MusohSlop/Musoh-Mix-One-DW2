#include "364_glue.h"

int unlink(const char *name)
{
    *__errno() = 5;
    return -1;
}
