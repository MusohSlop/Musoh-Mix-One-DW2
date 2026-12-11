#include "375_deci2.h"

int sceDeci2ExUnLock(int s)
{
    unsigned int args[1];
    args[0] = s;
    return Deci2Call(-9, args);
}
