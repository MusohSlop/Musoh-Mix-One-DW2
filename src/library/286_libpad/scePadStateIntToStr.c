#include "286_libpad.h"

void scePadStateIntToStr(unsigned int state, char *str)
{
    if (state < 8)
        strcpy(str, PadStateStr[state]);
    else
        strcpy(str, "");
}
