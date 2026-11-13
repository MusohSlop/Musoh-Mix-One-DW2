#include "248_eecdvd.h"

int sceCdStStart(unsigned int lbn, sceCdRMode *mode)
{
    return sceCdStream(lbn, 0, 0, 1, mode);
}
