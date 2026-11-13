#include "248_eecdvd.h"

int sceCdPosToInt(sceCdlLOCCD *p)
{
    return ((((p->minute >> 4) * 10 + (p->minute & 0xf)) * 60
             + ((p->second >> 4) * 10 + (p->second & 0xf))) * 75
            + ((p->sector >> 4) * 10 + (p->sector & 0xf))) - 150;
}
