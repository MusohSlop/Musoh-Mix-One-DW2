#include "248_eecdvd.h"

int sceCdStSeek(unsigned int lbn)
{
    return sceCdStream(lbn, 0, 0, 4, &dum_mode);
}
