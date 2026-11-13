#include "248_eecdvd.h"

int sceCdStStat(void)
{
    if (CD_debug > 0)
        printf("sceCdStStat call\n");
    return sceCdStream(0, 0, 0, 6, &dum_mode);
}
