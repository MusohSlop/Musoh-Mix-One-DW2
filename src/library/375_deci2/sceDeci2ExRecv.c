#include "375_deci2.h"

int sceDeci2ExRecv(int s, void *buf, unsigned short len)
{
    unsigned int args[3];
    args[0] = s;
    args[1] = (unsigned int)buf;
    args[2] = len;
    return Deci2Call(-5, args);
}
