#include "248_eecdvd.h"

int sceCdStStop(void)
{
    return sceCdStream(0, 0, 0, 3, &dum_mode);
}
