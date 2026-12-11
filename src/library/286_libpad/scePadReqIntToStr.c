#include "286_libpad.h"

void scePadReqIntToStr(unsigned int state, char *str)
{
    if (state < 4)
        strcpy(str, ReqStateStr[state]);
    else
        strcpy(str, "");
}
