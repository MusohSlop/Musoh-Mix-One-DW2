#include "375_deci2.h"

int sceDeci2Close(int s)
{
    unsigned int args[1];
    args[0] = s;
    return Deci2Call(2, args);
}
