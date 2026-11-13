#include "248_eecdvd.h"

#define CD_ITOB(n) (((n) / 10) * 16 + (n) % 10)

sceCdlLOCCD *sceCdIntToPos(int i, sceCdlLOCCD *p)
{
    int s, m;

    i += 150;
    p->sector = CD_ITOB(i % 75);
    s = i / 75;
    p->second = CD_ITOB(s % 60);
    m = s / 60;
    p->minute = CD_ITOB(m);
    return p;
}
