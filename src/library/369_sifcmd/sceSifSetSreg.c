#include "369_sifcmd.h"

unsigned int sceSifSetSreg(int reg, unsigned int val)
{
    soft_reg[reg] = val;
    return val;
}
