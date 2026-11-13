#include "248_eecdvd.h"

#define CD_ITOB(n) (((n) / 10) * 16 + (n) % 10)

sceCdlLOCCD *sceCdIntToPos(int i, sceCdlLOCCD *p)
{
    int s;

    i += 150;
    s = i / 75;
    p->sector = CD_ITOB(i % 75);
    p->second = CD_ITOB(s % 60);
    p->minute = CD_ITOB(s / 60);
    return p;
}
