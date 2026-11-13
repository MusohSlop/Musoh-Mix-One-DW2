#include "248_eecdvd.h"

int sceCdStInit(unsigned int bufmax, unsigned int bankmax, void *buffer)
{
    return sceCdStream(bufmax, bankmax, buffer, 5, &dum_mode);
}
