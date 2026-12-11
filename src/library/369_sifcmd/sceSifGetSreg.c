#include "369_sifcmd.h"

unsigned int sceSifGetSreg(int reg)
{
    return soft_reg[reg];
}
