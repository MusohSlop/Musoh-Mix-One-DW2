#include "375_deci2.h"

int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int, int, void *))
{
    unsigned int args[3];
    args[0] = protocol;
    args[1] = (unsigned int)opt;
    args[2] = (unsigned int)handler;
    return Deci2Call(1, args);
}
