#include "375_deci2.h"

int sceDeci2ExReqSend(int s, char dest)
{
    unsigned int args[2];
    args[0] = s;
    args[1] = dest;
    return Deci2Call(-7, args);
}
