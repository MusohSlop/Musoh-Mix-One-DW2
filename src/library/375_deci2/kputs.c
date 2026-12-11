#include "375_deci2.h"

int kputs(char *s)
{
    unsigned int args[1];
    args[0] = (unsigned int)s;
    return Deci2Call(0x10, args);
}
