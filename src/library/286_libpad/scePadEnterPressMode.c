#include "286_libpad.h"

int scePadEnterPressMode(int port, int slot)
{
    return scePadSetButtonInfo(port, slot, 0xfff);
}
