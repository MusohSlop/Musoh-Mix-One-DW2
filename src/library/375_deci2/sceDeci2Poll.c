#include "375_deci2.h"

void sceDeci2Poll(int s)
{
    unsigned int args[1];
    args[0] = s;
    Deci2Call(4, args);
}
