#include "371_filestub.h"

_sceIob *get_iob(int fd)
{
    if ((unsigned int)fd >= 16)
        return 0;
    return &_iob[fd];
}
