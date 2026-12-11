#include "286_libpad.h"

int scePadExitPressMode(int port, int slot)
{
    return scePadSetButtonInfo(port, slot, 0);
}
